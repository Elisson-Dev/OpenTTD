/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file industry_cmd.h Command definitions related to industries. */

#ifndef INDUSTRY_CMD_H
#define INDUSTRY_CMD_H

#include "command_type.h"
#include "company_type.h"
#include "industry_type.h"
#include "industry.h"

/* [ESTUDO - PADRAO COMMAND E METADADOS COM DEF_CMD_TRAIT]
 * Este cabecalho declara os comandos que alteram o estado das industrias (construir, mudar
 * flags, exclusividade de transporte, texto extra e nivel de producao).
 * Conceitos de C++ e arquitetura em destaque:
 * 1) Padrao Command deterministico: toda acao que modifica o mundo recebe `DoCommandFlags`
 *    (permitindo modo teste/estimativa de custo vs execucao real) e retorna `CommandCost`,
 *    sendo replicada de forma identica entre servidor e clientes no multiplayer.
 * 2) Traits em tempo de compilacao (`DEF_CMD_TRAIT`): associa cada enumerador `Commands::*`
 *    a sua funcao `Cmd*`, categoria (`CommandType`) e permissoes (`CommandFlag::Deity` para
 *    GameScripts/editor, `CommandFlag::StrCtrl` para controle de strings), permitindo que o
 *    dispatcher generico `Command<Cmd>::Post(...)` valide tipos e serialize argumentos.
 */
CommandCost CmdBuildIndustry(DoCommandFlags flags, TileIndex tile, IndustryType it, uint32_t first_layout, bool fund, uint32_t seed);
CommandCost CmdIndustrySetFlags(DoCommandFlags flags, IndustryID ind_id, IndustryControlFlags ctlflags);
CommandCost CmdIndustrySetExclusivity(DoCommandFlags flags, IndustryID ind_id, Owner company_id, bool consumer);
CommandCost CmdIndustrySetText(DoCommandFlags flags, IndustryID ind_id, const EncodedString &text);
CommandCost CmdIndustrySetProduction(DoCommandFlags flags, IndustryID ind_id, uint8_t prod_level, bool show_news, const EncodedString &text);

DEF_CMD_TRAIT(Commands::BuildIndustry, CmdBuildIndustry, CommandFlag::Deity, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::IndustrySetFlags, CmdIndustrySetFlags, CommandFlag::Deity, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::IndustrySetExclusivity, CmdIndustrySetExclusivity, CommandFlag::Deity, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::IndustrySetText, CmdIndustrySetText, CommandFlags({CommandFlag::Deity, CommandFlag::StrCtrl}), CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::IndustrySetProduction, CmdIndustrySetProduction, CommandFlag::Deity, CommandType::OtherManagement)

#endif /* INDUSTRY_CMD_H */
