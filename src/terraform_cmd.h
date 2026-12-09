/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file terraform_cmd.h Command definitions related to terraforming. */

#ifndef TERRAFORM_CMD_H
#define TERRAFORM_CMD_H

#include "command_type.h"
#include "map_type.h"
#include "slope_type.h"

/* [ESTUDO - COMANDOS DE TERRAFORMACAO COM RETORNO EM TUPLA]
 * CmdTerraformLand e CmdLevelLand usam std::tuple<CommandCost, Money, TileIndex>
 * para devolver multiplos resultados tipados ao sistema de comandos: o custo ou
 * erro da operacao, o valor monetario envolvido e o tile relevante (por exemplo,
 * onde exibir o marcador de erro ou tocar o som). A macro DEF_CMD_TRAIT registra
 * as flags de cada comando: CommandFlag::AllTiles permite execucao em qualquer
 * tile, CommandFlag::Auto limpa objetos removiveis, e CommandFlag::NoTest em
 * LevelLand evita dupla limpeza na fase de simulacao. Callbacks como CcTerraform
 * recebem automaticamente os elementos desempacotados dessa tupla apos a execucao.
 */
std::tuple<CommandCost, Money, TileIndex> CmdTerraformLand(DoCommandFlags flags, TileIndex tile, Slope slope, bool dir_up);
std::tuple<CommandCost, Money, TileIndex> CmdLevelLand(DoCommandFlags flags, TileIndex tile, TileIndex start_tile, bool diagonal, LevelMode lm);

DEF_CMD_TRAIT(Commands::TerraformLand, CmdTerraformLand, CommandFlags({CommandFlag::AllTiles, CommandFlag::Auto}),                      CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::LevelLand, CmdLevelLand, CommandFlags({CommandFlag::AllTiles, CommandFlag::Auto, CommandFlag::NoTest}), CommandType::LandscapeConstruction) // test run might clear tiles multiple times, in execution that only happens once

CommandCallback CcPlaySound_EXPLOSION;
void CcTerraform(Commands cmd, const CommandCost &result, Money, TileIndex tile);

#endif /* TERRAFORM_CMD_H */
