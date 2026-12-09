/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file animated_tile_map.h Maps accessors for animated tiles. */

#ifndef ANIMATED_TILE_MAP_H
#define ANIMATED_TILE_MAP_H

#include "core/bitmath_func.hpp"
#include "map_func.h"

/* [ESTUDO - EMPACOTAMENTO DE BITS EM TILES (GB/SB) E TO_UNDERLYING]
 * O mapa do OpenTTD pode conter milhoes de tiles; por isso, cada tile guarda
 * seus dados compactados em poucos bytes (m1..m8) usando campos de bits.
 * Aqui, apenas 2 bits de t.m6() (posicoes 0 e 1) bastam para armazenar o estado
 * de animacao de qualquer tile do mapa:
 *
 * - GB(t.m6(), 0, 2) extrai ("Get Bits") 2 bits a partir do bit 0 e converte
 *   para o enum fortemente tipado AnimatedTileState via static_cast.
 * - SB(t.m6(), 0, 2, to_underlying(state)) grava ("Set Bits") o valor inteiro
 *   subjacente do enum class de volta nesses mesmos 2 bits sem afetar os
 *   outros 6 bits de m6.
 * - O estado intermediario Deleted (1) permite marcar remocoes adiadas com
 *   seguranca enquanto o loop de tiles animados percorre a lista.
 */
/**
 * Animation state of a possibly-animated tile.
 */
enum class AnimatedTileState : uint8_t {
	None = 0, ///< Tile is not animated.
	Deleted = 1, ///< Tile was animated but should be removed.
	Animated = 3, ///< Tile is animated.
};

/**
 * Get the animated state of a tile.
 * @param t The tile.
 * @returns true iff the tile is animated.
 */
inline AnimatedTileState GetAnimatedTileState(Tile t)
{
	return static_cast<AnimatedTileState>(GB(t.m6(), 0, 2));
}

/**
 * Set the animated state of a tile.
 * @param t The tile.
 * @param state The new state.
 */
inline void SetAnimatedTileState(Tile t, AnimatedTileState state)
{
	SB(t.m6(), 0, 2, to_underlying(state));
}

#endif /* ANIMATED_TILE_MAP_H */
