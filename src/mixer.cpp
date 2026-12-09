/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mixer.cpp Mixing of sound samples. */

#include "stdafx.h"
#include <mutex>
#include <atomic>
#include "core/math_func.hpp"
#include "framerate_type.h"
#include "mixer.h"

#include "safeguards.h"

/*
 * [ESTUDO - ÁUDIO EM TEMPO REAL & CONCORRÊNCIA LOCK-FREE (`mixer.cpp`)]
 * A função `MxMixSamples()` é chamada pela **thread de áudio do SO** (SDL2,
 * ALSA, CoreAudio, Win32) dezenas de vezes por segundo sob prazo estrito
 * (*real-time deadline*): se ela travar esperando um mutex, o som engasga!
 *
 * Por isso, este arquivo demonstra duas estratégias distintas de concorrência:
 * - Para os 8 canais de efeitos sonoros: sincronização **lock-free** usando
 *   máscaras de bits atômicas (`std::atomic<MixerChannelMask>` com `acquire`
 *   e `release`), sem nenhum `std::mutex` no caminho crítico!
 * - Para o ponteiro do stream de música (`_music_stream`): um `std::mutex`
 *   curto (`_music_stream_mutex`), pois trocar a fonte de música é muito raro.
 *
 * Além disso, `std::shared_ptr<std::vector<std::byte>> memory` garante que o
 * buffer de áudio nunca seja liberado enquanto o mixer ainda está lendo dele!
 */
struct MixerChannel {
	/** Pointer to allocated buffer memory. */
	std::shared_ptr<std::vector<std::byte>> memory;

	/** Current position in memory. */
	uint32_t pos;
	uint32_t frac_pos;
	uint32_t frac_speed;
	uint32_t samples_left;

	/** @{
	 * Mixing volume. */
	int volume_left;
	int volume_right;
	/** @} */

	bool is16bit;
};

using MixerChannelMask = uint8_t; ///< Type representing a bitmask of mixer channels.

static std::atomic<MixerChannelMask> _active_channels;
static std::atomic<MixerChannelMask> _stop_channels;
static MixerChannel _channels[8];
static uint32_t _play_rate = 11025;
static uint32_t _max_size = UINT_MAX;
static MxStreamCallback _music_stream = nullptr;
static std::mutex _music_stream_mutex;
static std::atomic<uint8_t> _effect_vol;

/**
 * The theoretical maximum volume for a single sound sample. Multiple sound
 * samples should not exceed this limit as it will sound too loud. It also
 * stops overflowing when too many sounds are played at the same time, which
 * causes an even worse sound quality.
 */
static const int MAX_VOLUME = 32767;

/*
 * [ESTUDO - DSP (PROCESSAMENTO DE SINAIS): Reamostragem em Ponto Fixo 16.16]
 * Muitos sons clássicos do OpenTTD foram gravados a 11.025 Hz, mas a placa de
 * som toca a 44.100 Hz (4x mais amostras por segundo!).
 * Para não tocar o som 4x mais rápido (efeito "esquilo"), o mixer avança a
 * posição usando ponto fixo 16.16 (`frac_speed = (rate << 16) / _play_rate`):
 * - Os 16 bits altos são a parte inteira (índice da amostra `b`);
 * - Os 16 bits baixos (`frac_pos`, `0..65535`) são a fração entre `b[0]` e `b[1]`.
 *
 * `RateConversion<T>` faz **interpolação linear** inteira entre `b[0]` e `b[1]`
 * usando apenas multiplicações e shift (`>> 16`) — ultrarrápido sem `float`!
 */
/**
 * Perform the rate conversion between the input and output.
 * @param b the buffer to read the data from
 * @param frac_pos the position from the begin of the buffer till the next element
 * @tparam T the size of the buffer (8 or 16 bits)
 * @return the converted value.
 */
template <typename T>
static int RateConversion(T *b, int frac_pos)
{
	return ((b[0] * ((1 << 16) - frac_pos)) + (b[1] * frac_pos)) >> 16;
}

/*
 * [ESTUDO - C++ TEMPLATES & PREVENÇÃO DE CLIPPING (`mix_int16<T>`)]
 * Um único template atende tanto áudio PCM de 8 bits (`T = int8_t`) quanto de
 * 16 bits (`T = int16_t`), calculando o deslocamento via `sizeof(T) * CHAR_BIT`.
 *
 * Destaques importantes de C++ e DSP dentro desta função:
 * 1. `reinterpret_cast<const T *>(sc->memory->data())`: reinterpreta o buffer
 *    bruto de `std::byte` como um ponteiro tipado para amostras `int8_t`/`int16_t`;
 * 2. **Caminho Rápido (`frac_speed == 0x10000`)**: se a taxa de entrada já é
 *    igual à de saída (1.0 em ponto fixo 16.16), pula `RateConversion`!
 * 3. **Mixagem Aditiva + Clamping**: misturar sons é simplesmente SOMAR ondas!
 *    `Clamp(..., -MAX_VOLUME, MAX_VOLUME)` evita *overflow* (estouro de `int16_t`
 *    que invertia o sinal e gerava estalos horríveis no alto-falante).
 */
template <typename T>
static void mix_int16(MixerChannel *sc, int16_t *buffer, uint samples, uint8_t effect_vol)
{
	/* Shift required to get sample value into range for the data type. */
	const uint SHIFT = sizeof(T) * CHAR_BIT;

	if (samples > sc->samples_left) samples = sc->samples_left;
	sc->samples_left -= samples;
	assert(samples > 0);

	const T *b = reinterpret_cast<const T *>(sc->memory->data()) + sc->pos;
	uint32_t frac_pos = sc->frac_pos;
	uint32_t frac_speed = sc->frac_speed;
	int volume_left = sc->volume_left * effect_vol / 255;
	int volume_right = sc->volume_right * effect_vol / 255;

	if (frac_speed == 0x10000) {
		/* Special case when frac_speed is 0x10000 */
		do {
			buffer[0] = Clamp(buffer[0] + (*b * volume_left  >> SHIFT), -MAX_VOLUME, MAX_VOLUME);
			buffer[1] = Clamp(buffer[1] + (*b * volume_right >> SHIFT), -MAX_VOLUME, MAX_VOLUME);
			b++;
			buffer += 2;
		} while (--samples > 0);
	} else {
		do {
			int data = RateConversion(b, frac_pos);
			buffer[0] = Clamp(buffer[0] + (data * volume_left  >> SHIFT), -MAX_VOLUME, MAX_VOLUME);
			buffer[1] = Clamp(buffer[1] + (data * volume_right >> SHIFT), -MAX_VOLUME, MAX_VOLUME);
			buffer += 2;
			frac_pos += frac_speed;
			b += frac_pos >> 16;
			frac_pos &= 0xffff;
		} while (--samples > 0);
	}

	sc->frac_pos = frac_pos;
	sc->pos = b - reinterpret_cast<const T *>(sc->memory->data());
}

/*
 * [ESTUDO - CONCORRÊNCIA LOCK-FREE: `fetch_and` / `fetch_or` Atômicos]
 * Cada bit de `_active_channels` (8 bits = 8 canais) indica se aquele canal
 * está tocando. `fetch_and(~(1U << idx))` desliga 1 bit atomicamente;
 * `fetch_or(~0)` em `MxCloseAllChannels()` liga todos os bits de `_stop_channels`
 * para sinalizar com segurança da thread principal para a thread de áudio parar
 * todos os canais na próxima passagem de `MxMixSamples()`!
 */
static void MxCloseChannel(uint8_t channel_index)
{
	_active_channels.fetch_and(~(1U << channel_index), std::memory_order_release);
}

/**
 * Close all mixer channels.
 * This signals to the mixer that each channel should be closed even if it has not played all remaining samples.
 * This is safe (and designed) to be called from the main thread.
 */
void MxCloseAllChannels()
{
	_stop_channels.fetch_or(~0, std::memory_order_release);
}

void MxMixSamples(void *buffer, uint samples)
{
	PerformanceMeasurer framerate(PerformanceElement::Sound);
	static uint last_samples = 0;
	if (samples != last_samples) {
		framerate.SetExpectedRate((double)_play_rate / samples);
		last_samples = samples;
	}

	/* Clear the buffer */
	std::fill_n(static_cast<int16_t *>(buffer), 2 * samples, 0);

	{
		std::lock_guard<std::mutex> lock{ _music_stream_mutex };
		/* Fetch music if a sampled stream is available */
		if (_music_stream) _music_stream((int16_t*)buffer, samples);
	}

	/* Check if any channels should be stopped. */
	MixerChannelMask stop = _stop_channels.load(std::memory_order_acquire);
	for (uint8_t idx : SetBitIterator(stop)) {
		MxCloseChannel(idx);
	}

	/*
	 * [ESTUDO - PSICOACÚSTICA: Curva de Volume Cúbica (`x^3`)]
	 * O ouvido humano percebe volume em escala logarítmica (decibéis), não linear:
	 * reduzir a amplitude pela metade quase não parece "metade do volume".
	 * Elevar o controle do usuário ao cubo (`v * v * v / 127^2`) transforma o
	 * controle deslizante linear em uma curva de volume natural ao ouvido!
	 */
	/* Apply simple x^3 scaling to master effect volume. This increases the
	 * perceived difference in loudness to better match expectations. effect_vol
	 * is expected to be in the range 0-127 hence the division by 127 * 127 to
	 * get back into range. */
	uint8_t effect_vol_setting = _effect_vol.load(std::memory_order_relaxed);
	uint8_t effect_vol = (effect_vol_setting *
	                    effect_vol_setting *
	                    effect_vol_setting) / (127 * 127);

	/* Mix each channel */
	MixerChannelMask active = _active_channels.load(std::memory_order_acquire);
	for (uint8_t idx : SetBitIterator(active)) {
		MixerChannel *mc = &_channels[idx];
		if (mc->is16bit) {
			mix_int16<int16_t>(mc, (int16_t*)buffer, samples, effect_vol);
		} else {
			mix_int16<int8_t>(mc, (int16_t*)buffer, samples, effect_vol);
		}
		if (mc->samples_left == 0) MxCloseChannel(idx);
	}
}

MixerChannel *MxAllocateChannel()
{
	MixerChannelMask currently_active = _active_channels.load(std::memory_order_acquire);
	MixerChannelMask available = ~currently_active;
	if (available == 0) return nullptr;

	uint8_t channel_index = FindFirstBit(available);

	MixerChannel *mc = &_channels[channel_index];
	mc->memory = nullptr;
	return mc;
}

void MxSetChannelRawSrc(MixerChannel *mc, const std::shared_ptr<std::vector<std::byte>> &mem, uint rate, bool is16bit)
{
	mc->memory = mem;
	mc->frac_pos = 0;
	mc->pos = 0;

	mc->frac_speed = (rate << 16U) / _play_rate;

	size_t size = mc->memory->size();
	if (is16bit) size /= 2;
	/* Less 1 to allow for padding sample for the resampler. */
	size -= 1;

	/* adjust the magnitude to prevent overflow */
	while (size >= _max_size) {
		size >>= 1;
		rate = (rate >> 1) + 1;
	}

	/* Scale number of samples by play rate. */
	mc->samples_left = (uint)size * _play_rate / rate;
	mc->is16bit = is16bit;
}

/*
 * [ESTUDO - PSICOACÚSTICA & ARITMÉTICA DE PONTEIROS: Pan Senoidal e `mc - _channels`]
 * 1. **Pan Estéreo de Potência Constante (`MxSetChannelVolume`)**: quando um
 *    trem passa da esquerda (`pan = 0`) para o centro (`pan = 0.5`) e direita
 *    (`pan = 1`), usar `sin((1 - pan) * pi/2)` e `sin(pan * pi/2)` garante que
 *    `esq^2 + dir^2 = 1` — evitando que o som pareça ficar mais baixo no centro!
 * 2. **Subtração de Ponteiros (`mc - _channels` em `MxActivateChannel`)**: em
 *    C++, subtrair dois ponteiros que apontam para o mesmo array devolve
 *    exatamente o índice inteiro (`0..7`) do elemento naquele array!
 */
/**
 * Set volume and pan parameters for a sound.
 * @param mc     MixerChannel to set
 * @param volume Volume level for sound, range is 0..16384
 * @param pan    Pan position for sound, range is 0..1
 */
void MxSetChannelVolume(MixerChannel *mc, uint volume, float pan)
{
	/* Use sinusoidal pan to maintain overall sound power level regardless
	 * of position. */
	mc->volume_left = (uint)(sin((1.0 - pan) * M_PI / 2.0) * volume);
	mc->volume_right = (uint)(sin(pan * M_PI / 2.0) * volume);
}


void MxActivateChannel(MixerChannel *mc)
{
	uint8_t channel_index = mc - _channels;
	_stop_channels.fetch_and(~(1U << channel_index), std::memory_order_release);
	_active_channels.fetch_or((1U << channel_index), std::memory_order_release);
}

/**
 * Set source of PCM music
 * @param music_callback Function that will be called to fill sample buffers with music data.
 * @return Sample rate of mixer, which the buffers supplied to the callback must be rendered at.
 */
uint32_t MxSetMusicSource(MxStreamCallback music_callback)
{
	std::lock_guard<std::mutex> lock{ _music_stream_mutex };
	_music_stream = music_callback;
	return _play_rate;
}


void MxInitialize(uint rate)
{
	std::lock_guard<std::mutex> lock{ _music_stream_mutex };
	_play_rate = rate;
	_max_size  = UINT_MAX / _play_rate;
	_music_stream = nullptr; /* rate may have changed, any music source is now invalid */
}

/**
 * Get the current mixer sampling rate.
 * @return Current sampling rate.
 */
uint32_t MxGetRate()
{
	return _play_rate;
}

void SetEffectVolume(uint8_t volume)
{
	_effect_vol.store(volume, std::memory_order_relaxed);
}
