/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file null_m.h Base for the silent music playback. */

#ifndef MUSIC_NULL_H
#define MUSIC_NULL_H

#include "music_driver.hpp"

/* [ESTUDO - NULL OBJECT PARA MUSICA E DETALHE DE ESTADO]
 * Assim como `SoundDriver_Null` faz para efeitos sonoros, `MusicDriver_Null`
 * aplica o padrao Null Object ao subsistema de musica MIDI/trilha sonora do
 * OpenTTD. Ele permite que a playlist e a interface de controle musical
 * funcionem normalmente mesmo sem sintetizador disponivel ou em modo silencioso.
 *
 * Pontos interessantes de C++ e design:
 * - Note `IsSongPlaying()` retornando `true` em vez de `false`: na arquitetura
 *   do OpenTTD, se o driver dissesse que nenhuma musica esta tocando, o gerenciador
 *   de playlist tentaria avancar imediatamente para a proxima faixa a cada ciclo.
 *   Retornar `true` mantem a faixa atual "estavel" sem entrar em loop de trocas.
 * - Uso de `uint8_t` (inteiro sem sinal de 8 bits, 0 a 255) em `SetVolume`
 *   para representar o nivel de volume com tamanho fixo e portavel entre arquiteturas.
 * - Parametros sem nome (`const MusicSongInfo &`, `uint8_t`) documentam que a
 *   assinatura cumpre o contrato virtual da base `MusicDriver`, ignorando os dados.
 * - `FMusicDriver_Null` registra a fabrica com `Driver::Type::Music` e prioridade `1`,
 *   servindo como opcao segura de ultimo recurso quando nenhum driver real esta ativo.
 */

/** The music player that does nothing. */
class MusicDriver_Null : public MusicDriver {
public:
	std::optional<std::string_view> Start(const StringList &) override { return std::nullopt; }

	void Stop() override { }

	void PlaySong(const MusicSongInfo &) override { }

	void StopSong() override { }

	bool IsSongPlaying() override { return true; }

	void SetVolume(uint8_t) override { }
	std::string_view GetName() const override { return "null"; }
};

/** Factory for the null music player. */
class FMusicDriver_Null : public DriverFactoryBase {
public:
	FMusicDriver_Null() : DriverFactoryBase(Driver::Type::Music, 1, "null", "Null Music Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<MusicDriver_Null>(); }
};

#endif /* MUSIC_NULL_H */
