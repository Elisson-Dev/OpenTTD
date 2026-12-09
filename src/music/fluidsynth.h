/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file fluidsynth.h Base for FluidSynth music playback. */

#ifndef MUSIC_FLUIDSYNTH_H
#define MUSIC_FLUIDSYNTH_H

#include "music_driver.hpp"

/* [ESTUDO - SINTETIZADOR FLUIDSYNTH E POLIMORFISMO DE DRIVERS]
 * `MusicDriver_FluidSynth` conecta o subsistema de musica do OpenTTD a
 * biblioteca FluidSynth, um sintetizador MIDI por software baseado em
 * SoundFonts (`.sf2`), muito comum em sistemas Linux onde nao ha sintetizador
 * MIDI por hardware configurado por padrao.
 *
 * Conceitos de C++ e arquitetura aqui demonstrados:
 * - Polimorfismo via classe base abstrata (`MusicDriver`): o restante do jogo
 *   chama `PlaySong`, `StopSong`, `IsSongPlaying` e `SetVolume` sem saber se
 *   por tras existe FluidSynth, Win32 MIDI, CoreAudio ou `MusicDriver_Null`.
 * - Passagem por referencia constante (`const StringList &param`,
 *   `const MusicSongInfo &song`): evita copias caras de listas e structs,
 *   garantindo que o driver apenas leia os dados de configuracao e da faixa.
 * - Registro automatico pela Fabrica (`FMusicDriver_FluidSynth`): herda de
 *   `DriverFactoryBase` com tipo `Driver::Type::Music` e prioridade `5`. Ao
 *   receber `CreateInstance()`, fabrica o driver na heap encapsulado em
 *   `std::unique_ptr<Driver>`, mantendo o ciclo de vida seguro via RAII.
 */

/** Music driver making use of FluidSynth. */
class MusicDriver_FluidSynth : public MusicDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;

	void PlaySong(const MusicSongInfo &song) override;

	void StopSong() override;

	bool IsSongPlaying() override;

	void SetVolume(uint8_t vol) override;
	std::string_view GetName() const override { return "fluidsynth"; }
};

/** Factory for the fluidsynth driver. */
class FMusicDriver_FluidSynth : public DriverFactoryBase {
public:
	FMusicDriver_FluidSynth() : DriverFactoryBase(Driver::Type::Music, 5, "fluidsynth", "FluidSynth MIDI Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<MusicDriver_FluidSynth>(); }
};

#endif /* MUSIC_FLUIDSYNTH_H */
