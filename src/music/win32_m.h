/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file win32_m.h Base for Windows music playback. */

#ifndef MUSIC_WIN32_H
#define MUSIC_WIN32_H

#include "music_driver.hpp"

/*
 * [ESTUDO - CONTRATO POLIMORFICO DE DRIVER DE MUSICA E FABRICA COM PRIORIDADE]
 * MusicDriver_Win32 implementa a interface abstrata MusicDriver para Windows,
 * usando override em todos os metodos virtuais (Start, Stop, PlaySong,
 * SetVolume). Destaque para o retorno de Start(): std::optional<std::string_view>
 * comunica erro de inicializacao apenas quando presente (std::nullopt indica
 * sucesso), sem recorrer a codigos numericos ambiguos nem excecoes. Logo abaixo,
 * FMusicDriver_Win32 herda de DriverFactoryBase registrando tipo, prioridade (5)
 * e nome ("win32"), e instancia o driver via std::make_unique<MusicDriver_Win32>().
 */
/** The Windows music player. */
class MusicDriver_Win32 : public MusicDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;

	void PlaySong(const MusicSongInfo &song) override;

	void StopSong() override;

	bool IsSongPlaying() override;

	void SetVolume(uint8_t vol) override;
	std::string_view GetName() const override { return "win32"; }
};

/** Factory for Windows' music player. */
class FMusicDriver_Win32 : public DriverFactoryBase {
public:
	FMusicDriver_Win32() : DriverFactoryBase(Driver::Type::Music, 5, "win32", "Win32 Music Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<MusicDriver_Win32>(); }
};

#endif /* MUSIC_WIN32_H */
