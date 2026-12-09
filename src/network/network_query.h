/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_query.h Query part of the network protocol. */

#ifndef NETWORK_QUERY_H
#define NETWORK_QUERY_H

#include "network_internal.h"

/* [ESTUDO - CONSULTA ASSINCRONA DE SERVIDORES (QUERY) E POSSE VIA UNIQUE_PTR]
 * Antes de entrar em uma partida multiplayer, a tela de lista de servidores do
 * OpenTTD precisa consultar cada servidor para descobrir nome, mapa, jogadores
 * conectados, NewGRFs e se a sala esta cheia ou banida. `QueryNetworkGameSocketHandler`
 * abre uma conexao TCP curta dedicada apenas a essa consulta (query).
 *
 * Conceitos de C++ e arquitetura demonstrados aqui:
 * - Lista estatica de consultas ativas (`static std::vector<std::unique_ptr<...>> queries`):
 *   varias consultas podem ocorrer em paralelo sem travar a interface grafica;
 *   a cada frame, `SendReceive()` percorre esse vetor de forma nao-bloqueante.
 * - Idioma de fabrica estatica + transferencia de posse em `QueryServer(...)`:
 *   cria o handler na heap com `std::make_unique`, envia a requisicao inicial
 *   (`SendGameInfo()`) e transfere a posse exclusiva para o vetor com
 *   `std::move(query)` — pois `std::unique_ptr` nao pode ser copiado, apenas movido.
 * - `std::string_view` no parametro do construtor inicializando o membro
 *   `std::string connection_string`: aceita literais C, `std::string` ou fatias
 *   de texto sem copias extras na chamada, armazenando sua propria copia interna.
 */

/** Class for handling the client side of querying a game server. */
class QueryNetworkGameSocketHandler : public NetworkGameSocketHandler {
private:
	static std::vector<std::unique_ptr<QueryNetworkGameSocketHandler>> queries; ///< Pending queries.
	std::string connection_string; ///< Address we are connected to.

protected:
	NetworkRecvStatus ReceiveServerFull(Packet &p) override;
	NetworkRecvStatus ReceiveServerBanned(Packet &p) override;
	NetworkRecvStatus ReceiveServerError(Packet &p) override;
	NetworkRecvStatus ReceiveServerGameInfo(Packet &p) override;

	NetworkRecvStatus SendGameInfo();

	bool CheckConnection();
	void Send();
	bool Receive();

public:
	/**
	 * Create a new socket for the client side of querying game server.
	 * @param s The socket to connect with.
	 * @param connection_string The connection string of the server.
	 */
	QueryNetworkGameSocketHandler(SOCKET s, std::string_view connection_string) : NetworkGameSocketHandler(s), connection_string(connection_string) {}

	/**
	 * Start to query a server based on an open socket.
	 * @param s The socket to connect with.
	 * @param connection_string The connection string of the server.
	 */
	static void QueryServer(SOCKET s, std::string_view connection_string)
	{
		auto query = std::make_unique<QueryNetworkGameSocketHandler>(s, connection_string);
		query->SendGameInfo();

		QueryNetworkGameSocketHandler::queries.push_back(std::move(query));
	}

	static void SendReceive();

	NetworkRecvStatus CloseConnection(NetworkRecvStatus status) override;
};

#endif /* NETWORK_QUERY_H */
