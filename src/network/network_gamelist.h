/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_gamelist.h Handling of the list of games. */

#ifndef NETWORK_GAMELIST_H
#define NETWORK_GAMELIST_H

#include "core/network_game_info.h"

/* [ESTUDO - MODELO DE DADOS DA LISTA DE SERVIDORES E INICIALIZACAO DE MEMBROS]
 * Este cabecalho define o modelo de dados que alimenta a janela "Multiplayer"
 * do OpenTTD: cada servidor exibido na tabela corresponde a um objeto
 * `NetworkGame` guardado em `_network_game_list`.
 *
 * Conceitos de C++ em destaque:
 * - `enum class NetworkGameStatus : uint8_t` (C++11): enum com escopo forte e
 *   tipo subjacente de 1 byte. Obriga escrever `NetworkGameStatus::Offline`,
 *   evitando colisao de nomes e economizando memoria na struct.
 * - Inicializadores padrao de membros (Default Member Initializers, C++11):
 *   campos como `info{}`, `status = NetworkGameStatus::Offline`, `manually = false`
 *   e `version = 0` ja recebem valores seguros diretamente na declaracao da
 *   struct, garantindo que nenhum construtor deixe campos com lixo de memoria.
 * - `std::vector<std::unique_ptr<NetworkGame>>`: guardar ponteiros inteligentes
 *   em vez de `std::vector<NetworkGame>` garante "estabilidade de ponteiro" —
 *   mesmo que o vetor realoque ao crescer, ponteiros `NetworkGame *` mantidos
 *   pela interface grafica ou por queries continuam validos ate a remocao explicita.
 * - `extern`: declara variaveis globais definidas em `network_gamelist.cpp`,
 *   evitando multiplas definicoes durante a etapa de linkagem.
 */

/** The status a server can be in. */
enum class NetworkGameStatus : uint8_t {
	Offline, ///< Server is offline (or cannot be queried).
	Online, ///< Server is online.
	Full, ///< Server is full and cannot be queried.
	Banned, ///< You are banned from this server.
	TooOld, ///< Server is too old to query.
};

/** Structure with information shown in the game list (GUI) */
struct NetworkGame {
	/**
	 * Create the game.
	 * @param connection_string The address of the server.
	 */
	NetworkGame(std::string_view connection_string) : connection_string(connection_string) {}

	NetworkGameInfo info{};                  ///< The game information of this server.
	std::string connection_string;           ///< Address of the server.
	NetworkGameStatus status = NetworkGameStatus::Offline; ///< Stats of the server.
	bool manually = false;                   ///< True if the server was added manually.
	bool refreshing = false;                 ///< Whether this server is being queried.
	int version = 0;                         ///< Used to see which servers are no longer available on the Game Coordinator and can be removed.
};

extern std::vector<std::unique_ptr<NetworkGame>> _network_game_list;
extern int _network_game_list_version;

NetworkGame *NetworkGameListAddItem(std::string_view connection_string);
void NetworkGameListRemoveItem(NetworkGame *remove);
void NetworkGameListRemoveExpired();

#endif /* NETWORK_GAMELIST_H */
