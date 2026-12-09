/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_udp.h Sending and receiving UDP messages. */

#ifndef NETWORK_UDP_H
#define NETWORK_UDP_H

/* [ESTUDO - FACHADA DE MÓDULO E OCULTAMENTO DE INFORMAÇÃO (INFORMATION HIDING)]
 * Cabeçalho propositalmente minimalista que expõe apenas a fachada procedural do subsistema
 * UDP (inicialização, busca em LAN, escuta do servidor, loop de fundo e encerramento).
 * - Zero `#include` adicionais: nenhum tipo de socket do sistema operacional nem classe
 *   `NetworkUDPSocketHandler` vaza para quem inclui este arquivo.
 * - Benefício arquitetural: reduz fortemente o tempo de recompilação (baixo acoplamento de
 *   cabeçalhos) e permite alterar toda a implementação interna em `network_udp.cpp` sem
 *   afetar os módulos chamadores.
 */

void NetworkUDPInitialize();
void NetworkUDPSearchGame();
void NetworkUDPClose();
void NetworkUDPServerListen();
void NetworkBackgroundUDPLoop();

#endif /* NETWORK_UDP_H */
