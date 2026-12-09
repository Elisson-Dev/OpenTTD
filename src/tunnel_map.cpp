/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tunnel_map.cpp Map accessors for tunnels. */

#include "stdafx.h"
#include "tunnelbridge_map.h"

#include "safeguards.h"

/* [ESTUDO - BUSCA ESPACIAL EM TUNEIS SEM ARMAZENAMENTO DE TILES INTERMEDIARIOS]
 * No OpenTTD, um tunel NAO ocupa dados proprios nos tiles intermediarios abaixo da
 * montanha: apenas os dois portais (entradas) existem como TileType::TunnelBridge no
 * mapa. Este arquivo implementa os algoritmos de varredura linear que derivam toda a
 * geometria subterranea sob demanda:
 * - GetOtherTunnelEnd: parte de um portal, avanca passo a passo somando o deslocamento
 *   direcional (TileOffsByDiagDir) ate encontrar o portal oposto na mesma altitude z
 *   com direcao invertida (ReverseDiagDir).
 * - IsTunnelInWayDir e IsTunnelInWay: verificam se escavar ou terraformar um tile na
 *   altura z interceptaria um tunel existente, escolhendo a direcao mais curta ate a
 *   borda do mapa (Map::MaxX() / 2 e Map::MaxY() / 2) para reduzir iteracoes.
 * Arquiteturalmente, e um tradeoff classico entre memoria (economia no array de tiles)
 * e CPU (busca linear limitada ao comprimento da montanha).
 */


/**
 * Gets the other end of the tunnel. Where a vehicle would reappear when it
 * enters at the given tile.
 * @param tile the tile to search from.
 * @return the tile of the other end of the tunnel.
 */
TileIndex GetOtherTunnelEnd(TileIndex tile)
{
	DiagDirection dir = GetTunnelBridgeDirection(tile);
	TileIndexDiff delta = TileOffsByDiagDir(dir);
	int z = GetTileZ(tile);

	dir = ReverseDiagDir(dir);
	do {
		tile += delta;
	} while (
		!IsTunnelTile(tile) ||
		GetTunnelBridgeDirection(tile) != dir ||
		GetTileZ(tile) != z
	);

	return tile;
}


/**
 * Is there a tunnel in the way in the given direction?
 * @param tile the tile to search from.
 * @param z    the 'z' to search on.
 * @param dir  the direction to start searching to.
 * @return true if and only if there is a tunnel.
 */
bool IsTunnelInWayDir(TileIndex tile, int z, DiagDirection dir)
{
	TileIndexDiff delta = TileOffsByDiagDir(dir);
	int height;

	do {
		tile -= delta;
		if (!IsValidTile(tile)) return false;
		height = GetTileZ(tile);
	} while (z < height);

	return z == height && IsTunnelTile(tile) && GetTunnelBridgeDirection(tile) == dir;
}

/**
 * Is there a tunnel in the way in any direction?
 * @param tile the tile to search from.
 * @param z the 'z' to search on.
 * @return true if and only if there is a tunnel.
 */
bool IsTunnelInWay(TileIndex tile, int z)
{
	return IsTunnelInWayDir(tile, z, (TileX(tile) > (Map::MaxX() / 2)) ? DiagDirection::NE : DiagDirection::SW) ||
			IsTunnelInWayDir(tile, z, (TileY(tile) > (Map::MaxY() / 2)) ? DiagDirection::NW : DiagDirection::SE);
}
