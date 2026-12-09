/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mixer.h Functions to mix sound samples. */

/*
 * [ESTUDO - ARQUITETURA DE ÁUDIO: O Mixer PCM em Tempo Real]
 * A placa de som do sistema operacional pede continuamente um único fluxo de
 * áudio digital (**PCM — Pulse Code Modulation**: amostras estéreo de 16 bits
 * intercaladas `[Esq, Dir, Esq, Dir, ...]`, tipicamente a 44.100 Hz).
 *
 * O papel do **Mixer** (`mixer.h` / `mixer.cpp`) é misturar em tempo real:
 * 1. A trilha musical opcional (fornecida pelo callback `MxStreamCallback`);
 * 2. Até 8 efeitos sonoros simultâneos (apitos de trem, cliques, explosões),
 *    cada um em seu próprio `MixerChannel`, com volume, posição estéreo (pan)
 *    e conversão de taxa de amostragem (*resampling*)!
 *
 * Conceitos de C++ neste header:
 * - Tipo opaco (*Forward Declaration* `struct MixerChannel;`): quem chama o
 *   mixer recebe apenas `MixerChannel *` sem enxergar os campos internos;
 * - Ponteiro de função callback (`typedef void(*MxStreamCallback)(...)`);
 * - `std::shared_ptr<std::vector<std::byte>>` (C++17 `std::byte`): compartilha
 *   os bytes brutos do áudio de forma segura entre a thread principal e a thread
 *   de áudio.
 */

#ifndef MIXER_H
#define MIXER_H

struct MixerChannel;

/**
 * Type of callback functions for supplying PCM music.
 * A music decoder/renderer implements this function and installs it with MxSetMusicSource, which also returns the sample rate used.
 * @param buffer Pointer to interleaved 2-channel signed 16 bit PCM data buffer, guaranteed to be 0-initialized.
 * @param samples number of samples that must be filled into \c buffer.
 */
typedef void(*MxStreamCallback)(int16_t *buffer, size_t samples);

void MxInitialize(uint rate);
uint32_t MxGetRate();
void MxMixSamples(void *buffer, uint samples);

MixerChannel *MxAllocateChannel();
void MxSetChannelRawSrc(MixerChannel *mc, const std::shared_ptr<std::vector<std::byte>> &mem, uint rate, bool is16bit);
void MxSetChannelVolume(MixerChannel *mc, uint volume, float pan);
void MxActivateChannel(MixerChannel*);
void MxCloseAllChannels();

uint32_t MxSetMusicSource(MxStreamCallback music_callback);

void SetEffectVolume(uint8_t volume);

#endif /* MIXER_H */
