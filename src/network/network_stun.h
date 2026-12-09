/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_stun.h Part of the network protocol handling STUN requests. */

#ifndef NETWORK_STUN_H
#define NETWORK_STUN_H

#include "core/tcp_stun.h"

/* [ESTUDO - CLIENTE STUN, HERANÇA POLIMÓRFICA E FÁBRICA ESTÁTICA]
 * Declara `ClientNetworkStunSocketHandler`, especialização do protocolo STUN de baixo nível
 * (`NetworkStunSocketHandler`) para o lado cliente durante a travessia de NAT.
 * - Inicializadores padrão de membro: `family = AF_UNSPEC`, `sent_result = false` e
 *   `connecter{}` asseguram estado válido desde a construção sem repetir código nos construtores.
 * - Posse compartilhada vs. exclusiva: usa `std::shared_ptr<TCPConnecter>` para coordenar
 *   o ciclo de vida da tentativa assíncrona de conexão com o gerenciador de sockets, enquanto
 *   o método fábrica estático `Stun()` devolve `std::unique_ptr` ao chamador (posse única).
 * - Polimorfismo seguro: `CloseConnection()` e o destrutor usam `override`, garantindo que o
 *   compilador verifique a assinatura virtual e que a limpeza polimórfica ocorra corretamente.
 */

/** Class for handling the client side of the STUN connection. */
class ClientNetworkStunSocketHandler : public NetworkStunSocketHandler {
private:
	std::string token;        ///< Token of this STUN handler.
	uint8_t family = AF_UNSPEC; ///< Family of this STUN handler.
	bool sent_result = false; ///< Did we sent the result of the STUN connection?

public:
	std::shared_ptr<TCPConnecter> connecter{}; ///< Connecter instance.
	NetworkAddress local_addr;         ///< Local addresses of the socket.

	NetworkRecvStatus CloseConnection(bool error = true) override;
	~ClientNetworkStunSocketHandler() override;
	void SendReceive();

	void Connect(std::string_view token, uint8_t family);

	static std::unique_ptr<ClientNetworkStunSocketHandler> Stun(std::string_view token, uint8_t family);
};

#endif /* NETWORK_STUN_H */
