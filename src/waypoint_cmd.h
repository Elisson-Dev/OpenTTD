/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file waypoint_cmd.h Command definitions related to waypoints. */

#ifndef WAYPOINT_CMD_H
#define WAYPOINT_CMD_H

#include "command_type.h"
#include "station_type.h"
#include "newgrf_roadstop.h"
#include "newgrf_station.h"

/* [ESTUDO - COMANDOS DE WAYPOINT, STD::TUPLE E CALLBACKS DE REDE]
 * Declara os comandos deterministicos de criacao, remocao, renomeacao e reposicionamento de
 * waypoints ferroviarios, rodoviarios e boias maritimas, alem do callback CcMoveWaypointName.
 * - Retorno multiplo com std::tuple: CmdMoveWaypointName devolve std::tuple<CommandCost, StationID>;
 *   a infraestrutura de comandos desempacota os valores extras e os entrega ao callback
 *   CcMoveWaypointName assim que o servidor confirma a execucao em partidas multiplayer.
 * - Metadados em compilacao (DEF_CMD_TRAIT): usa lista vazia '{}' quando nao ha flags extras,
 *   distingue construcao no terreno (LandscapeConstruction) de gerenciamento (OtherManagement) e
 *   marca CmdBuildBuoy com CommandFlag::Auto para limpeza automatica quando necessario.
 */

CommandCost CmdBuildRailWaypoint(DoCommandFlags flags, TileIndex start_tile, Axis axis, uint8_t width, uint8_t height, StationClassID spec_class, uint16_t spec_index, StationID station_to_join, bool adjacent);
CommandCost CmdRemoveFromRailWaypoint(DoCommandFlags flags, TileIndex start, TileIndex end, bool keep_rail);
CommandCost CmdBuildRoadWaypoint(DoCommandFlags flags, TileIndex start_tile, Axis axis, uint8_t width, uint8_t height, RoadStopClassID spec_class, uint16_t spec_index, StationID station_to_join, bool adjacent);
CommandCost CmdRemoveFromRoadWaypoint(DoCommandFlags flags, TileIndex start, TileIndex end);
CommandCost CmdBuildBuoy(DoCommandFlags flags, TileIndex tile);
CommandCost CmdRenameWaypoint(DoCommandFlags flags, StationID waypoint_id, const std::string &text);
std::tuple<CommandCost, StationID> CmdMoveWaypointName(DoCommandFlags flags, StationID waypoint_id, TileIndex tile);

DEF_CMD_TRAIT(Commands::BuildRailWaypoint, CmdBuildRailWaypoint, {}, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::RemoveFromRailWaypoint, CmdRemoveFromRailWaypoint, {}, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::BuildRoadWaypoint, CmdBuildRoadWaypoint, {}, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::RemoveFromRoadWaypoint, CmdRemoveFromRoadWaypoint, {}, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::BuildBuoy, CmdBuildBuoy, CommandFlag::Auto, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::RenameWaypoint, CmdRenameWaypoint, {}, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::MoveWaypointNAme, CmdMoveWaypointName, {}, CommandType::OtherManagement)

void CcMoveWaypointName(Commands, const CommandCost &result, StationID waypoint_id);

#endif /* WAYPOINT_CMD_H */
