/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file roadveh_cmd.h Command definitions related to road vehicles. */

#ifndef ROADVEH_CMD_H
#define ROADVEH_CMD_H

#include "command_type.h"
#include "engine_type.h"
#include "vehicle_type.h"

/* [ESTUDO - PADRAO COMMAND E METADADOS COM DEF_CMD_TRAIT]
 * Este cabecalho declara as operacoes de controle e os comandos de simulacao
 * para veiculos rodoviarios, conectando a interface do jogo ao motor de rede
 * deterministico do OpenTTD.
 * Conceitos de C++ e arquitetura:
 * - Padrao Command + Traits ("DEF_CMD_TRAIT"): a macro especializa uma struct
 *   de metadados em tempo de compilacao associando o identificador do comando
 *   (Commands::TurnRoadVehicle) a funcao executavel (CmdTurnRoadVeh), suas
 *   flags (CommandFlag::Location) e categoria (CommandType::VehicleManagement).
 * - Parametro de saida por ponteiro duplo ("Vehicle **v") em CmdBuildRoadVehicle:
 *   permite devolver o ponteiro do veiculo recem-criado enquanto o valor de
 *   retorno principal permanece reservado ao CommandCost (custo ou erro).
 */

bool RoadVehLeaveDepot(RoadVehicle *v, bool first);
bool IndividualRoadVehicleController(RoadVehicle *v, const RoadVehicle *prev);
bool RoadVehiclesAreBuilt();

CommandCost CmdBuildRoadVehicle(DoCommandFlags flags, TileIndex tile, const Engine *e, Vehicle **v);

CommandCost CmdTurnRoadVeh(DoCommandFlags flags, VehicleID veh_id);

DEF_CMD_TRAIT(Commands::TurnRoadVehicle, CmdTurnRoadVeh, CommandFlag::Location, CommandType::VehicleManagement)

#endif /* ROADVEH_CMD_H */
