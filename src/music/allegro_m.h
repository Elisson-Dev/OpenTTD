/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file allegro_m.h Base support for playing music via allegro. */

#ifndef MUSIC_ALLEGRO_H
#define MUSIC_ALLEGRO_H

#include "music_driver.hpp"

/* [ESTUDO - INTERFACE MUSICDRIVER E PRIORIDADE CONDICIONAL DE COMPILACAO]
 * Papel arquitetural: define o contrato do reprodutor MIDI Allegro
 * (`MusicDriver_Allegro`) e sua fabrica (`FMusicDriver_Allegro`) no sistema de
 * drivers polimorficos de musica do OpenTTD.
 * - Especializacao de interface: alem de `Start`/`Stop`/`GetName`, implementa
 *   os metodos proprios de `MusicDriver` (`PlaySong`, `StopSong`, `IsSongPlaying`
 *   e `SetVolume`), todos validados em tempo de compilacao com `override`.
 * - Configuracao condicional de prioridade: a constante estatica de classe
 *   `PRIORITY` muda entre 9 e 2 conforme `#if !defined(WITH_SDL3) &&
 *   defined(WITH_ALLEGRO)`, ajustando a ordem de escolha do driver de musica
 *   de acordo com os backends habilitados no build.
 * - Padrao Factory + RAII: `CreateInstance()` devolve `std::unique_ptr<Driver>`.
 */

/** Allegro's music player. */
class MusicDriver_Allegro : public MusicDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;

	void PlaySong(const MusicSongInfo &song) override;

	void StopSong() override;

	bool IsSongPlaying() override;

	void SetVolume(uint8_t vol) override;
	std::string_view GetName() const override { return "allegro"; }
};

/** Factory for allegro's music player. */
class FMusicDriver_Allegro : public DriverFactoryBase {
public:
#if !defined(WITH_SDL3) && defined(WITH_ALLEGRO)
	/* If SDL is not compiled in but Allegro is, chances are quite big
	 * that Allegro is going to be used. Then favour this sound driver
	 * over extmidi because with extmidi we get crashes. */
	static const int PRIORITY = 9;
#else
	static const int PRIORITY = 2;
#endif
	FMusicDriver_Allegro() : DriverFactoryBase(Driver::Type::Music, PRIORITY, "allegro", "Allegro MIDI Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<MusicDriver_Allegro>(); }
};

#endif /* MUSIC_ALLEGRO_H */
