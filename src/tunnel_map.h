/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tunnel_map.h Map accessors for tunnels. */

#ifndef TUNNEL_MAP_H
#define TUNNEL_MAP_H

#include "rail_map.h"
#include "road_map.h"

/* [ESTUDO - ACESSORES INLINE DE MAPA E CODIFICACAO BITWISE DE TUNEIS]
 * Este cabecalho define os acessores e construtores inline de baixo nivel para tiles
 * de entrada de tunel (MakeRoadTunnel, MakeRailTunnel, IsTunnel, IsTunnelTile).
 * Observe como o OpenTTD compacta informacoes na matriz de tiles (m1..m8):
 * - O bit 7 de t.m5() diferencia ponte (1) de tunel (0) dentro de TileType::TunnelBridge,
 *   testado em O(1) por !HasBit(t.m5(), 7).
 * - Os demais bits de t.m5() empacotam TransportType (bits 2..3 via deslocamento << 2)
 *   e DiagDirection (bits 0..1) usando operador bitwise OR (|) e to_underlying(...).
 * - Funcoes pequenas sao declaradas inline no cabecalho para eliminar overhead de
 *   chamada nos loops criticos do pathfinder e da renderizacao, enquanto buscas
 *   mais longas (GetOtherTunnelEnd, IsTunnelInWay) ficam em tunnel_map.cpp.
 */


/**
 * Is this a tunnel (entrance)?
 * @param t the tile that might be a tunnel
 * @pre IsTileType(t, TileType::TunnelBridge)
 * @return true if and only if this tile is a tunnel (entrance)
 */
inline bool IsTunnel(Tile t)
{
	assert(IsTileType(t, TileType::TunnelBridge));
	return !HasBit(t.m5(), 7);
}

/**
 * Is this a tunnel (entrance)?
 * @param t the tile that might be a tunnel
 * @return true if and only if this tile is a tunnel (entrance)
 */
inline bool IsTunnelTile(Tile t)
{
	return IsTileType(t, TileType::TunnelBridge) && IsTunnel(t);
}

TileIndex GetOtherTunnelEnd(TileIndex);
bool IsTunnelInWay(TileIndex, int z);
bool IsTunnelInWayDir(TileIndex tile, int z, DiagDirection dir);

/**
 * Makes a road tunnel entrance
 * @param t the entrance of the tunnel
 * @param o the owner of the entrance
 * @param d the direction facing out of the tunnel
 * @param road_rt The road type used in the tunnel.
 * @param tram_rt The tram type used in the tunnel.
 */
inline void MakeRoadTunnel(Tile t, Owner o, DiagDirection d, RoadType road_rt, RoadType tram_rt)
{
	SetTileType(t, TileType::TunnelBridge);
	SetTileOwner(t, o);
	t.m2() = 0;
	t.m3() = 0;
	t.m4() = 0;
	t.m5() = to_underlying(TransportType::Road) << 2 | to_underlying(d);
	SB(t.m6(), 2, 6, 0);
	t.m7() = 0;
	t.m8() = 0;
	SetRoadOwner(t, RoadTramType::Road, o);
	if (o != OWNER_TOWN) SetRoadOwner(t, RoadTramType::Tram, o);
	SetRoadTypes(t, road_rt, tram_rt);
}

/**
 * Makes a rail tunnel entrance
 * @param t the entrance of the tunnel
 * @param o the owner of the entrance
 * @param d the direction facing out of the tunnel
 * @param r the rail type used in the tunnel
 */
inline void MakeRailTunnel(Tile t, Owner o, DiagDirection d, RailType r)
{
	SetTileType(t, TileType::TunnelBridge);
	SetTileOwner(t, o);
	t.m2() = 0;
	t.m3() = 0;
	t.m4() = 0;
	t.m5() = to_underlying(TransportType::Rail) << 2 | to_underlying(d);
	SB(t.m6(), 2, 6, 0);
	t.m7() = 0;
	t.m8() = 0;
	SetRailType(t, r);
}

#endif /* TUNNEL_MAP_H */
