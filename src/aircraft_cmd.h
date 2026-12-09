/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file aircraft_cmd.h Command definitions related to aircraft. */

#ifndef AIRCRAFT_CMD_H
#define AIRCRAFT_CMD_H

#include "command_type.h"
#include "engine_type.h"
#include "vehicle_type.h"

/* [ESTUDO - COMANDO DE CONSTRUCAO DE AERONAVE E BAIXO ACOPLAMENTO]
 * Este cabecalho segue o padrao do OpenTTD de incluir apenas headers `*_type.h`,
 * fornecendo declaracoes minimas de tipos para acelerar a compilacao e evitar
 * dependencias circulares entre modulos de simulacao e interface.
 * A funcao `CmdBuildAircraft` integra a arquitetura de comandos deterministicos
 * (padrao Command): `DoCommandFlags` distingue execucao de teste (calculo de
 * custo/validacao) de execucao real, enquanto `CommandCost` encapsula o valor
 * monetario ou eventual erro da operacao.
 * O parametro `Vehicle **v` e um ponteiro para ponteiro usado como parametro de
 * saida (out-parameter), permitindo retornar o endereco da aeronave recem-criada
 * no pool de veiculos ao chamador (como `CmdBuildVehicle`).
 */
CommandCost CmdBuildAircraft(DoCommandFlags flags, TileIndex tile, const Engine *e, Vehicle **v);

#endif /* AIRCRAFT_CMD_H */
