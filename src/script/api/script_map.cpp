/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_map.cpp Implementation of ScriptMap. */

#include "../../stdafx.h"
#include "script_map.hpp"
#include "../../tile_map.h"

#include "../../safeguards.h"

/* [ESTUDO - ADAPTADOR FINO PARA GEOMETRIA DE GRADE E VALIDACAO DEFENSIVA]
 * Implementa ScriptMap como um adaptador (Adapter) fino que delega consultas
 * de dimensoes, coordenadas e metricas de distancia as funcoes globais do
 * motor de mapa (::Map::Size, ::TileX, ::TileXY, ::DistanceManhattan, etc.).
 * - Desambiguacao com escopo global (::): como os metodos de ScriptMap tem
 *   exatamente o mesmo nome das funcoes livres do OpenTTD, o prefixo :: e
 *   obrigatorio para evitar recursao infinita ao chamar a implementacao real.
 * - Fronteira segura de script: antes de repassar qualquer TileIndex ao motor
 *   interno, ::IsValidTile() protege contra indices fora dos limites do mapa,
 *   retornando -1 em vez de disparar assercoes internas (crash) no jogo.
 * - Excecao intencional em GetTileIndex(): nao valida limites para permitir
 *   que scripts calculem deslocamentos relativos (ex.: TileXY(-1, -1)).
 */

/* static */ bool ScriptMap::IsValidTile(TileIndex t)
{
	return ::IsValidTile(t);
}

/* static */ SQInteger ScriptMap::GetMapSize()
{
	return ::Map::Size();
}

/* static */ SQInteger ScriptMap::GetMapSizeX()
{
	return ::Map::SizeX();
}

/* static */ SQInteger ScriptMap::GetMapSizeY()
{
	return ::Map::SizeY();
}

/* static */ SQInteger ScriptMap::GetTileX(TileIndex t)
{
	if (!::IsValidTile(t)) return -1;
	return ::TileX(t);
}

/* static */ SQInteger ScriptMap::GetTileY(TileIndex t)
{
	if (!::IsValidTile(t)) return -1;
	return ::TileY(t);
}

/* static */ TileIndex ScriptMap::GetTileIndex(SQInteger x, SQInteger y)
{
	return ::TileXY(x, y);
}

/* static */ SQInteger ScriptMap::DistanceManhattan(TileIndex t1, TileIndex t2)
{
	if (!::IsValidTile(t1) || !::IsValidTile(t2)) return -1;
	return ::DistanceManhattan(t1, t2);
}

/* static */ SQInteger ScriptMap::DistanceMax(TileIndex t1, TileIndex t2)
{
	if (!::IsValidTile(t1) || !::IsValidTile(t2)) return -1;
	return ::DistanceMax(t1, t2);
}

/* static */ SQInteger ScriptMap::DistanceSquare(TileIndex t1, TileIndex t2)
{
	if (!::IsValidTile(t1) || !::IsValidTile(t2)) return -1;
	return ::DistanceSquare(t1, t2);
}

/* static */ SQInteger ScriptMap::DistanceFromEdge(TileIndex t)
{
	if (!::IsValidTile(t)) return -1;
	return ::DistanceFromEdge(t);
}
