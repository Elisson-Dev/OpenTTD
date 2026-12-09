/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file engine_cmd.h Command definitions related to engines. */

#ifndef ENGINE_CMD_H
#define ENGINE_CMD_H

#include "command_type.h"
#include "engine_type.h"

/* [ESTUDO - PADRÃO COMMAND E TRAITS EM TEMPO DE COMPILAÇÃO]
 * No OpenTTD, toda alteração de estado do jogo precisa ser determinística para
 * funcionar em multiplayer sincronizado: em vez de mutar dados diretamente na
 * UI, ações sobre modelos de veículos (`EngineID`) passam por funções `Cmd*`.
 *
 * - Assinatura uniforme: cada `Cmd*` recebe `DoCommandFlags` (como teste vs.
 *   execução) e parâmetros fortemente tipados (`EngineID`, `CompanyID`,
 *   `const std::string &`), retornando `CommandCost` (custo ou erro).
 * - `DEF_CMD_TRAIT`: macro de metaprogramação que especializa templates de
 *   traits ligando cada enum `Commands::*` à sua função, flags de autorização
 *   (`CommandFlag::Deity` para scripts de jogo, `CommandFlag::Server` restrito
 *   ao servidor) e categoria (`CommandType`), garantindo despacho e serialização
 *   de rede verificados pelo compilador (type-safe).
 */

CommandCost CmdWantEnginePreview(DoCommandFlags flags, EngineID engine_id);
CommandCost CmdEngineCtrl(DoCommandFlags flags, EngineID engine_id, CompanyID company_id, bool allow);
CommandCost CmdRenameEngine(DoCommandFlags flags, EngineID engine_id, const std::string &text);
CommandCost CmdSetVehicleVisibility(DoCommandFlags flags, EngineID engine_id, bool hide);

DEF_CMD_TRAIT(Commands::WantEnginePreview, CmdWantEnginePreview, {}, CommandType::VehicleManagement)
DEF_CMD_TRAIT(Commands::EngineControl, CmdEngineCtrl, CommandFlag::Deity, CommandType::VehicleManagement)
DEF_CMD_TRAIT(Commands::RenameEngine, CmdRenameEngine, CommandFlag::Server, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::SetVehicleVisibility, CmdSetVehicleVisibility, {}, CommandType::CompanySetting)

#endif /* ENGINE_CMD_H */
