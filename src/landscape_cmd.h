/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file landscape_cmd.h Command definitions related to landscape (slopes etc.). */

#ifndef LANDSCAPE_CMD_H
#define LANDSCAPE_CMD_H

#include "command_type.h"

/* [ESTUDO - RETORNO MULTIPLO COM STD::TUPLE E FLAG NOTEST EM COMANDOS]
 * Declara os comandos de limpeza de terreno individual (`CmdLandscapeClear`) e em area
 * (`CmdClearArea`) dentro do sistema deterministico de comandos do OpenTTD.
 * Conceitos de C++17 e arquitetura em destaque:
 * 1) Retorno multiplo tipado: `CmdClearArea` retorna `std::tuple<CommandCost, Money>`,
 *    permitindo devolver tanto o resultado/erro da operacao quanto o custo acumulado separado
 *    sem recorrer a parametros de saida por ponteiro (`Money *out`). O chamador pode receber
 *    os valores com structured bindings (`auto [res, cost] = ...`).
 * 2) Contrato `CommandFlag::NoTest`: normalmente o OpenTTD executa um comando em modo teste
 *    antes da execucao real; `CmdClearArea` desabilita essa pre-checagem porque demolir casas
 *    multi-tile altera a reputacao na cidade passo a passo, divergindo entre teste e execucao.
 */
CommandCost CmdLandscapeClear(DoCommandFlags flags, TileIndex tile);
std::tuple<CommandCost, Money> CmdClearArea(DoCommandFlags flags, TileIndex tile, TileIndex start_tile, bool diagonal);

DEF_CMD_TRAIT(Commands::LandscapeClear, CmdLandscapeClear, CommandFlag::Deity, CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::ClearArea, CmdClearArea, CommandFlag::NoTest, CommandType::LandscapeConstruction) // destroying multi-tile houses makes town rating differ between test and execution

#endif /* LANDSCAPE_CMD_H */
