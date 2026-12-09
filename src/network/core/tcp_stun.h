/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tcp_stun.h Basic functions to receive and send TCP packets to/from the STUN server. */

#ifndef NETWORK_CORE_TCP_STUN_H
#define NETWORK_CORE_TCP_STUN_H

#include "os_abstraction.h"
#include "tcp.h"
#include "packet.h"

/* [ESTUDO - DESCOBERTA DE NAT VIA STUN E HERANCA DE SOCKET HANDLER]
 * Arquitetura: Define o protocolo binario PacketStunType e a classe base
 * NetworkStunSocketHandler (derivada de NetworkTCPSocketHandler), usada para
 * anunciar ao servidor STUN o token de pareamento e o indice de interface
 * (IPv4/IPv6), permitindo ao Game Coordinator orquestrar o TCP hole punching.
 * Recursos de C++ moderno:
 * - enum class PacketStunType : uint8_t combinado a especializacao de template
 *   IsEnumPacketType<PacketStunType> integra o protocolo ao construtor tipado de Packet.
 * - Construtor com parametro padrao (SOCKET s = INVALID_SOCKET) e lista de
 *   inicializacao delegam a gestao do socket nao-bloqueante a classe base TCP.
 * - O metodo virtual ReceiveClientStun(Packet &) mantem consistencia arquitetural
 *   com os demais handlers de rede caso o lado servidor o sobrescreva.
 */

/**
 * Enum with all types of TCP STUN packets.
 * @important The order MUST not be changed.
 */
enum class PacketStunType : uint8_t {
	ClientStun, ///< Send a STUN request to the STUN server.
};
/** Mark PacketStunType as PacketType. */
template <> struct IsEnumPacketType<PacketStunType> {
	static constexpr bool value = true; ///< This is an enumeration of a PacketType.
};

/** Base socket handler for all STUN TCP sockets. */
class NetworkStunSocketHandler : public NetworkTCPSocketHandler {
protected:
	bool ReceiveInvalidPacket(PacketStunType type);

	/**
	 * Send a STUN request to the STUN server letting the Game Coordinator know
	 * what our actually public IP:port is.
	 *
	 *  uint8_t   Game Coordinator protocol version.
	 *  string  Token to track the current STUN request.
	 *  uint8_t   Which interface number this is (for example, IPv4 or IPv6).
	 *          The Game Coordinator relays this number back in later packets.
	 *
	 * @param p The packet that was just received.
	 * @return True upon success, otherwise false.
	 */
	virtual bool ReceiveClientStun(Packet &p);

public:
	/**
	 * Create a new cs socket handler for a given cs.
	 * @param s The socket we are connected with.
	 */
	NetworkStunSocketHandler(SOCKET s = INVALID_SOCKET) : NetworkTCPSocketHandler(s) {}
};

#endif /* NETWORK_CORE_TCP_STUN_H */
