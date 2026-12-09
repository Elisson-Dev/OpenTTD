/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file music_driver.hpp Base for all music playback. */

/*
 * [ESTUDO - ARQUITETURA: Polimorfismo Puro para Backends de Música (`MusicDriver`)]
 * Enquanto efeitos sonoros sempre passam pelo mixer PCM (`mixer.cpp`), a música
 * de fundo do OpenTTD é historicamente em formato **MIDI** (partituras digitais),
 * que pode ser tocada de formas muito diferentes dependendo do sistema:
 * - Sintetizador por software (ex: FluidSynth) -> renderiza PCM e injeta direto
 *   no mixer via `MxSetMusicSource(...)`;
 * - Sintetizador MIDI nativo do SO (ALSA/Timidity no Linux, Win32, CoreAudio);
 * - Driver nulo (`null`) para servidores dedicados.
 *
 * `MusicDriver` define um contrato enxuto de apenas 4 funções virtuais puras
 * (`= 0`): `PlaySong`, `StopSong`, `IsSongPlaying` e `SetVolume`. Qualquer
 * backend novo só precisa implementar essas 4 operações!
 */

#ifndef MUSIC_MUSIC_DRIVER_HPP
#define MUSIC_MUSIC_DRIVER_HPP

#include "../driver.h"

struct MusicSongInfo;

/** Driver for all music playback. */
class MusicDriver : public Driver {
public:
	/**
	 * Play a particular song.
	 * @param song The information for the song to play.
	 */
	virtual void PlaySong(const MusicSongInfo &song) = 0;

	/**
	 * Stop playing the current song.
	 */
	virtual void StopSong() = 0;

	/**
	 * Are we currently playing a song?
	 * @return True if a song is being played.
	 */
	virtual bool IsSongPlaying() = 0;

	/**
	 * Set the volume, if possible.
	 * @param vol The new volume.
	 */
	virtual void SetVolume(uint8_t vol) = 0;

	/**
	 * Get the currently active instance of the music driver.
	 * @return The instance.
	 */
	static MusicDriver *GetInstance()
	{
		return static_cast<MusicDriver *>(DriverFactoryBase::GetActiveDriver(Driver::Type::Music).get());
	}
};

extern std::string _ini_musicdriver;

#endif /* MUSIC_MUSIC_DRIVER_HPP */
