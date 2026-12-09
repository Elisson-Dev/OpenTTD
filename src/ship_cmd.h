/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ship_cmd.h Command definitions related to ships. */

#ifndef SHIP_CMD_H
#define SHIP_CMD_H

#include "command_type.h"
#include "engine_type.h"
#include "vehicle_type.h"

/* [ESTUDO - CONSTRUCAO DE NAVIOS E PARAMETRO DE SAIDA POR PONTEIRO DUPLO]
 * Este cabecalho declara `CmdBuildShip`, a sub-rotina interna responsavel por validar
 * custos, criar e inicializar um objeto `Ship` quando o comando generico `CmdBuildVehicle`
 * despacha a compra de uma embarcacao em um estaleiro (deposito naval).
 *
 * Padroes de C++ e arquitetura observados:
 * - Retorno `CommandCost`: segue o padrao de resultado do OpenTTD, retornando o custo
 *   da operacao ou uma mensagem de erro localizada sem lancar excecoes.
 * - `Vehicle **v` (ponteiro para ponteiro): parametro de saida que permite gravar o
 *   endereco do novo navio recem-alocado na variavel do chamador (ou passar `nullptr`
 *   quando apenas se estima o custo sem `DoCommandFlag::Execute`).
 * - `const Engine *e`: ponteiro para dados imutaveis do modelo de embarcacao escolhido.
 */

CommandCost CmdBuildShip(DoCommandFlags flags, TileIndex tile, const Engine *e, Vehicle **v);

#endif /* SHIP_CMD_H */
