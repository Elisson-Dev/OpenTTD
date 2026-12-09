/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_node_road.hpp Node tailored for road pathfinding. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: COMPRESSÃO DE SEGMENTOS NO GRAFO]
 * Em vez de criar um nó do A* para cada tile de uma estrada longa sem saídas, o YAPF agrupa
 * toda a reta entre dois cruzamentos em UM único nó (`CYapfRoadNode`):
 * - `key` (herdado de `CYapfNodeT`): guarda o tile ONDE o segmento começa.
 * - `segment_last_tile` e `segment_last_td`: guardam o tile ONDE o segmento termina (próximo cruzamento).
 * Isso reduz drasticamente o número de nós na Open/Closed List!
 *
 * `NodeList<CYapfRoadNode, 8, 10>`: usa 2^8 = 256 buckets na tabela hash da Open List
 * e 2^10 = 1024 buckets na tabela hash da Closed List.
 */
#ifndef YAPF_NODE_ROAD_HPP
#define YAPF_NODE_ROAD_HPP

#include "../../tile_type.h"
#include "../../track_type.h"
#include "nodelist.hpp"
#include "yapf_node.hpp"

/** Yapf Node for road YAPF */
struct CYapfRoadNode : CYapfNodeT<CYapfNodeKeyExitDir, CYapfRoadNode> {
	typedef CYapfNodeT<CYapfNodeKeyExitDir, CYapfRoadNode> base;

	TileIndex segment_last_tile;
	Trackdir segment_last_td;

	void Set(CYapfRoadNode *parent, TileIndex tile, Trackdir td, bool is_choice)
	{
		this->base::Set(parent, tile, td, is_choice);
		this->segment_last_tile = tile;
		this->segment_last_td = td;
	}
};

typedef NodeList<CYapfRoadNode, 8, 10> CRoadNodeList;

#endif /* YAPF_NODE_ROAD_HPP */
