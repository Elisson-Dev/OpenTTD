/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_ship_regions.h Implementation of YAPF for water regions, which are used for finding intermediate ship destinations. */

#ifndef YAPF_SHIP_REGIONS_H
#define YAPF_SHIP_REGIONS_H

#include "../../tile_type.h"
#include "../water_regions.h"

/*
 * [ESTUDO - INTERFACE MINIMA E FORWARD DECLARATION NO PATHFINDING NAVAL]
 * Este cabecalho expoe apenas o ponto de entrada publico da busca de caminhos
 * por regioes aquaticas: YapfShipFindWaterRegionPath, que retorna uma sequencia
 * de patches (std::vector<WaterRegionPatchDesc>) a partir de um tile inicial.
 * Repare no uso de declaracao antecipada (forward declaration) com "struct Ship;"
 * em vez de incluir ship.h inteiro: como a funcao recebe apenas um ponteiro
 * const Ship *, o compilador nao precisa conhecer o layout completo de Ship
 * neste header, reduzindo acoplamento e tempo de compilacao entre modulos.
 */
struct Ship;

std::vector<WaterRegionPatchDesc> YapfShipFindWaterRegionPath(const Ship *v, TileIndex start_tile, int max_returned_path_length);

#endif /* YAPF_SHIP_REGIONS_H */
