/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_river_builder.h Pathfinder for river building. */

#ifndef YAPF_RIVER_BUILDER_H
#define YAPF_RIVER_BUILDER_H

#include "../../tile_type.h"

/* [ESTUDO - ENCAPSULAMENTO POR BARREIRA DE CABECALHO (COMPILATION FIREWALL)]
 * Este cabecalho expoe apenas a funcao livre `YapfBuildRiver()` ao gerador de
 * mundos (`genworld`), ocultando completamente em `yapf_river_builder.cpp` os
 * templates pesados do YAPF, listas de nos e tipos auxiliares.
 * - Beneficio arquitetural: clientes dependem apenas de `TileIndex` e da
 *   assinatura da operacao, evitando recompilacoes em cascata quando a
 *   implementacao interna da busca A* de rios e alterada.
 */

void YapfBuildRiver(TileIndex start_tile, TileIndex end_tile, TileIndex spring_tile, bool main_river);

#endif /* YAPF_RIVER_BUILDER_H */
