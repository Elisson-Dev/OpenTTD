/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file airport_cmd.h Command definitions related to airports. */

#ifndef AIRPORT_CMD_H
#define AIRPORT_CMD_H

#include "command_type.h"

/* [ESTUDO - DECLARACAO DE CALLBACK DE COMANDO ASSINCRONO]
 * No OpenTTD, comandos enviados pela GUI (inclusive em partidas multiplayer) nao
 * executam necessariamente no mesmo instante em que o jogador clica: eles sao
 * enfileirados e sincronizados pela camada de rede/simulacao.
 * `CommandCallback` e um typedef de tipo de funcao definido em `command_type.h`.
 * Declarar `CommandCallback CcBuildAirport;` equivale a declarar uma funcao com
 * assinatura padronizada de callback sem repetir todos os parametros, mantendo o
 * cabecalho enxuto e desacoplando quem dispara o comando de quem executa o
 * feedback visual/sonoro (`airport_gui.cpp`) apos a construcao do aeroporto.
 */
CommandCallback CcBuildAirport;

#endif /* AIRPORT_CMD_H */
