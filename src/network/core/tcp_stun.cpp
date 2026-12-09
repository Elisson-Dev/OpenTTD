/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tcp_stun.cpp Basic functions to receive and send STUN packets. */

#include "../../stdafx.h"
#include "../../debug.h"
#include "tcp_stun.h"

#include "../../safeguards.h"

/* [ESTUDO - IMPLEMENTACAO MINIMALISTA DO PROTOCOLO STUN (FAIL-CLOSED)]
 * Arquitetura: O protocolo STUN no OpenTTD e usado na travessia de NAT (TCP hole
 * punching): cliente e servidor abrem um socket TCP para o servidor STUN apenas
 * para expor seu IP:porta publicos ao Game Coordinator, sem trafegar respostas
 * de volta por este canal.
 * Padroes e C++:
 * - Por isso o arquivo e intencionalmente enxuto: implementa apenas o gancho
 *   padrao fail-closed ReceiveClientStun(Packet &) -> ReceiveInvalidPacket(),
 *   garantindo que o lado cliente rejeite pacotes STUN inesperados.
 * - Omitir o nome do parametro (Packet &) e idiomatico em C++ para evitar avisos
 *   de parametro nao utilizado (-Wunused-parameter) sem recorrer a casts manuais.
 */

/**
 * Helper for logging receiving invalid packets.
 * @param type The received packet type.
 * @return Always false, as it's an error.
 */
bool NetworkStunSocketHandler::ReceiveInvalidPacket(PacketStunType type)
{
	Debug(Facility::Net, Severity::Critical, "[tcp/stun] Received illegal packet type {}", type);
	return false;
}

bool NetworkStunSocketHandler::ReceiveClientStun(Packet &) { return this->ReceiveInvalidPacket(PacketStunType::ClientStun); }
