/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file host.h Resolving of hostnames/IPs. */

#ifndef NETWORK_CORE_HOST_H
#define NETWORK_CORE_HOST_H

#include "address.h"

/* [ESTUDO - CABEÇALHO DE DESCOBERTA DE HOST E ISOLAMENTO DE PLATAFORMA]
 * Declara a interface mínima `NetworkFindBroadcastIPs(NetworkAddressList *broadcast)` para
 * consultar os endereços de broadcast IPv4 do host local.
 * - Isolamento arquitetural: inclui apenas `address.h` e oculta em `host.cpp` todas as APIs
 *   nativas dependentes de sistema operacional (`WSAIoctl`/`INTERFACE_INFO` no Windows e
 *   `getifaddrs()` em sistemas POSIX), mantendo baixo acoplamento nos módulos chamadores.
 */

void NetworkFindBroadcastIPs(NetworkAddressList *broadcast);

#endif /* NETWORK_CORE_HOST_H */
