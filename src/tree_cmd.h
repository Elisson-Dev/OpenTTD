/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tree_cmd.h Command definitions related to tree tiles. */

#ifndef TREE_CMD_H
#define TREE_CMD_H

#include "command_type.h"

/* [ESTUDO - DECLARACAO DE COMANDO E TRAITS DE REDE (DEF_CMD_TRAIT)]
 * Cabecalho da camada de comandos de arvores. Expoe a funcao utilitaria PlaceTree
 * (com argumento padrao keep_density = false) e o comando de simulacao CmdPlantTree,
 * responsavel por plantar uma arvore ou uma area retangular/diagonal de arvores.
 * Em C++ moderno e na arquitetura de comandos do OpenTTD:
 * - A macro DEF_CMD_TRAIT vincula o identificador do enum Commands::PlantTree a sua
 *   funcao executora CmdPlantTree, definindo metadados em tempo de compilacao via
 *   especializacao de template (CommandTraits): flags (CommandFlag::Auto) e categoria
 *   (CommandType::LandscapeConstruction).
 * - Isso permite que Command<Commands::PlantTree>::Post(...) verifique os tipos dos
 *   argumentos em tempo de compilacao e serialize o comando automaticamente na rede.
 */

void PlaceTree(TileIndex tile, uint32_t r, bool keep_density = false);

CommandCost CmdPlantTree(DoCommandFlags flags, TileIndex tile, TileIndex start_tile, uint8_t tree_to_plant, bool diagonal);

DEF_CMD_TRAIT(Commands::PlantTree, CmdPlantTree, CommandFlag::Auto, CommandType::LandscapeConstruction)

#endif /* TREE_CMD_H */
