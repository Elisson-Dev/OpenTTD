/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot_cmd.h Command definitions related to depots. */

#ifndef DEPOT_CMD_H
#define DEPOT_CMD_H

#include "command_type.h"
#include "depot_type.h"
#include "vehicle_type.h"

/* [ESTUDO - PADRAO COMMAND E TRAITS EM TEMPO DE COMPILACAO]
 * No OpenTTD, toda alteração de estado do mundo passa pelo sistema de Comandos para
 * garantir determinismo em rede (lockstep multiplayer), validação de custos e logs.
 * Este cabeçalho `*_cmd.h` declara a interface do comando de renomear depósitos:
 * - `CmdRenameDepot(...)`: recebe `DoCommandFlags` (teste vs. execução real) e retorna
 *   `CommandCost` (custo ou erro tipado).
 * - `DEF_CMD_TRAIT(...)`: gera uma especialização de *type trait* em tempo de compilação
 *   que associa o identificador `Commands::RenameDepot` à função executora, suas flags e
 *   categoria (`CommandType::OtherManagement`), permitindo serialização e despacho tipados.
 * - `CcCloneVehicle(...)`: callback assíncrono (`CommandCallback`) disparado na GUI após
 *   o servidor confirmar o comando de clonagem de veículo.
 */

CommandCost CmdRenameDepot(DoCommandFlags flags, DepotID depot_id, const std::string &text);

DEF_CMD_TRAIT(Commands::RenameDepot, CmdRenameDepot, {}, CommandType::OtherManagement)

void CcCloneVehicle(Commands, const CommandCost &result, VehicleID veh_id);

#endif /* DEPOT_CMD_H */
