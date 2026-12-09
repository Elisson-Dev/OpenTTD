/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tunnelbridge.h Header file for things common for tunnels and bridges. */

#ifndef TUNNELBRIDGE_H
#define TUNNELBRIDGE_H

#include "map_func.h"
#include "tile_map.h"

/* [ESTUDO - UTILITARIOS COMPARTILHADOS DE PONTES E TUNEIS E SOBRECARGA]
 * Reune funcoes comuns a tuneis e pontes que compartilham a mesma representacao de
 * dois extremos (begin/end) alinhados sobre um unico eixo do mapa:
 * - Sobrecarga de funcao (function overloading) em MarkBridgeDirty: uma versao recebe
 *   os parametros geometricos explicitos (util antes mesmo da ponte existir ou durante
 *   remocao) e a outra deriva tudo automaticamente a partir do tile da rampa.
 * - GetTunnelBridgeLength usa aritmetica de Manhattan simplificada (abs(x2+y2-x1-y1)-1)
 *   aproveitando a invariante de que begin e end sempre tem o mesmo X ou o mesmo Y.
 * - A declaracao extern TileIndex _build_tunnel_endtile expoe uma variavel global
 *   definida em tunnelbridge_cmd.cpp usada como retorno auxiliar para a GUI destacar
 *   o portal final encontrado ao construir um tunel.
 */

void MarkBridgeDirty(TileIndex begin, TileIndex end, DiagDirection direction, uint bridge_height);
void MarkBridgeDirty(TileIndex tile);

/**
 * Calculates the length of a tunnel or a bridge (without end tiles)
 * @param begin The begin of the tunnel or bridge.
 * @param end   The end of the tunnel or bridge.
 * @return length of bridge/tunnel middle
 */
inline uint GetTunnelBridgeLength(TileIndex begin, TileIndex end)
{
	int x1 = TileX(begin);
	int y1 = TileY(begin);
	int x2 = TileX(end);
	int y2 = TileY(end);

	return abs(x2 + y2 - x1 - y1) - 1;
}

/**
 * Sets the ownership of the bridge/tunnel ramps
 * @param begin The begin of the tunnel or bridge.
 * @param end   The end of the tunnel or bridge.
 * @param owner The new owner to set
 */
inline void SetTunnelBridgeOwner(TileIndex begin, TileIndex end, Owner owner)
{
	SetTileOwner(begin, owner);
	SetTileOwner(end, owner);
}

extern TileIndex _build_tunnel_endtile;

#endif /* TUNNELBRIDGE_H */
