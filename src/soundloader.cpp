/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file soundloader.cpp Handling of loading sounds. */

#include "stdafx.h"
#include "debug.h"
#include "sound_type.h"
#include "soundloader_type.h"
#include "soundloader_func.h"
#include "soundresampler_type.h"
#include "string_func.h"
#include "mixer.h"
#include "newgrf_sound.h"
#include "random_access_file_type.h"

#include "safeguards.h"

/* [ESTUDO - CHAIN OF RESPONSIBILITY, PROVIDER MANAGER E STD::BYTE]
 * Este arquivo orquestra o pipeline de carregamento de audio: descobre qual
 * decodificador (Opus, WAV, Raw) reconhece os bytes do arquivo e, se necessario,
 * delega a reamostragem para adequar a taxa (Hz) a do mixer do jogo.
 *
 * Destaques de C++ e Arquitetura:
 * - Instanciacao explicita de templates (`template class ProviderManager<...>`):
 *   centraliza a geracao de codigo dos registros de provedores de audio em uma
 *   unica unidade de traducao, reduzindo tempo de compilacao e duplicacao.
 * - Chain of Responsibility: percorre `GetProviders()` por prioridade, repondo
 *   o cursor do arquivo (`SeekTo`) a cada tentativa ate o primeiro loader aceitar.
 * - `std::shared_ptr<std::vector<std::byte>>` (C++17): `std::byte` modela dados
 *   binarios brutos sem aritmetica acidental de caracteres, e o `shared_ptr`
 *   permite compartilhar o buffer com o mixer com seguranca de memoria.
 */

template class ProviderManager<SoundLoader>;
template class ProviderManager<SoundResampler>;

bool LoadSoundData(SoundEntry &sound, bool new_format, SoundID sound_id, const std::string &name)
{
	/* Check for valid sound size. */
	if (sound.file_size == 0 || sound.file_size > SIZE_MAX - 2) return false;

	size_t pos = sound.file->GetPos();
	sound.data = std::make_shared<std::vector<std::byte>>();
	for (auto &loader : ProviderManager<SoundLoader>::GetProviders()) {
		sound.file->SeekTo(pos, SEEK_SET);
		if (loader->Load(sound, new_format, *sound.data)) break;
	}

	if (sound.data->empty()) {
		Debug(Facility::Grf, Severity::Critical, "LoadSound [{}]: Failed to load sound '{}' for slot {}", sound.file->GetSimplifiedFilename(), name, sound_id);
		return false;
	}

	assert(sound.bits_per_sample == 8 || sound.bits_per_sample == 16);
	assert(sound.channels == 1);
	assert(sound.rate != 0);

	Debug(Facility::Grf, Severity::Warning, "LoadSound [{}]: channels {}, sample rate {}, bits per sample {}, length {}", sound.file->GetSimplifiedFilename(), sound.channels, sound.rate, sound.bits_per_sample, sound.file_size);

	/* Convert sample rate if needed. */
	const uint32_t play_rate = MxGetRate();
	if (play_rate != sound.rate) {
		for (auto &resampler : ProviderManager<SoundResampler>::GetProviders()) {
			if (resampler->Resample(sound, play_rate)) break;
		}
	}

	/* Mixer always requires an extra sample at the end for the built-in linear resampler. */
	sound.data->resize(sound.data->size() + sound.channels * sound.bits_per_sample / 8);
	sound.data->shrink_to_fit();

	return true;
}

static bool LoadBasesetSound(SoundEntry &sound, bool new_format, SoundID sound_id)
{
	sound.file->SeekTo(sound.file_offset, SEEK_SET);

	/* Read name of sound for diagnostics. */
	size_t name_len = sound.file->ReadByte();
	std::string name(name_len, '\0');
	sound.file->ReadBlock(name.data(), name_len);

	return LoadSoundData(sound, new_format, sound_id, StrMakeValid(name));
}

bool LoadSound(SoundEntry &sound, SoundID sound_id)
{
	switch (sound.source) {
		case SoundSource::BasesetOldFormat: return LoadBasesetSound(sound, false, sound_id);
		case SoundSource::BasesetNewFormat: return LoadBasesetSound(sound, true, sound_id);
		case SoundSource::NewGRF: return LoadNewGRFSound(sound, sound_id);
		default: NOT_REACHED();
	}
}
