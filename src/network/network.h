/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network.h Basic functions/variables used all over the place. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: ARQUITETURA MULTIPLAYER "LOCKSTEP"]
 * Em jogos de estratégia/simulação com milhares de entidades (trens, cidades, cargas), enviar a
 * posição de tudo 30 vezes por segundo pela rede seria inviável!
 * O OpenTTD usa a arquitetura **Deterministic Lockstep** (passo travado determinístico):
 * 1. Ao entrar na partida, o cliente baixa o savegame atual do servidor (via `SaveFilter`/`LoadFilter`).
 * 2. A partir daí, TODOS os computadores simulam o mundo inteiro localmente, passo a passo!
 * 3. Pela rede trafegam apenas os **Comandos** dos jogadores (ex.: "construir trilho no tile X no frame 4500")
 *    e pulsos de sincronia (`frame` + semente `_random` para detectar dessincronização / desync).
 *
 * Flags globais abaixo:
 * - `_network_available`: a pilha de rede do SO (sockets) inicializou com sucesso.
 * - `_networking`: estamos conectados em uma partida multiplayer agora (cliente OU servidor).
 * - `_network_server`: estamos hospedando ativamente o servidor agora.
 * - `_network_dedicated`: servidor dedicado sem interface gráfica (`-D`).
 * - `_is_network_server`: intenção de iniciar um servidor ao carregar/criar o próximo jogo.
 */
#ifndef NETWORK_H
#define NETWORK_H

void NetworkStartUp();
void NetworkShutDown();
void NetworkDrawChatMessage();
bool HasClients();

extern bool _networking;         ///< are we in networking mode?
extern bool _network_server;     ///< network-server is active
extern bool _network_available;  ///< is network mode available?
extern bool _network_dedicated;  ///< are we a dedicated server?
extern bool _is_network_server;  ///< Does this client wants to be a network-server?

#endif /* NETWORK_H */
