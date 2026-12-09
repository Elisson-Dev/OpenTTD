/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file object_cmd.h Command definitions related to objects. */

#ifndef OBJECT_CMD_H
#define OBJECT_CMD_H

#include "command_type.h"
#include "object_type.h"

/* [ESTUDO - COMANDOS DE CONSTRUCAO DE OBJETOS E FLAGS DE EXECUCAO]
 * Declara os comandos sincronizáveis em rede para erguer um único objeto ou preencher
 * uma área (retangular ou diagonal) com objetos, registrando seus traits via DEF_CMD_TRAIT.
 * Do ponto de vista arquitetural, observe o papel das CommandFlags fortemente tipadas:
 * - CommandFlag::Deity permite execução por Game Scripts; NoWater e Auto governam
 *   restrições de terreno e limpeza automática de obstáculos simples.
 * - CommandFlag::NoTest aparece apenas em BuildObjectArea porque comandos compostos
 *   em área executam suas próprias passadas internas de teste/execução por tile,
 *   dispensando o estágio genérico de pré-teste do despachante de comandos.
 */
CommandCost CmdBuildObject(DoCommandFlags flags, TileIndex tile, ObjectType type, uint8_t view);
CommandCost CmdBuildObjectArea(DoCommandFlags flags, TileIndex tile, TileIndex start_tile, ObjectType type, uint8_t view, bool diagonal);

DEF_CMD_TRAIT(Commands::BuildObject, CmdBuildObject, CommandFlags({CommandFlag::Deity, CommandFlag::NoWater, CommandFlag::Auto}), CommandType::LandscapeConstruction)
DEF_CMD_TRAIT(Commands::BuildObjectArea, CmdBuildObjectArea, CommandFlags({CommandFlag::Deity, CommandFlag::NoWater, CommandFlag::NoTest, CommandFlag::Auto}), CommandType::LandscapeConstruction)

#endif /* OBJECT_CMD_H */
