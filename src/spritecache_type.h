/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file spritecache_type.h Types related to the sprite cache. */

#ifndef SPRITECACHE_TYPE_H
#define SPRITECACHE_TYPE_H

#include "core/enum_type.hpp"

/* [ESTUDO - FLEXIBLE ARRAY MEMBER EM SPRITE E ENUMBITSET TIPADO]
 * Este cabecalho define os tipos fundamentais compartilhados entre o cache de
 * sprites, os carregadores de GRF e os blitters de renderizacao.
 *
 * Destaques de C++ e Arquitetura:
 * - `std::byte data[]` (Flexible Array Member): coloca o cabecalho geometrico
 *   (`height`, `width`, `x_offs`, `y_offs`) e os bytes de pixels em uma unica
 *   alocacao contigua de memoria, evitando uma indirecao de ponteiro por sprite
 *   e melhorando a localidade de cache da CPU durante o desenho.
 * - `EnumBitSet<SpriteCacheCtrlFlag, uint8_t>`: encapsula uma mascara de bits
 *   de 1 byte fortemente tipada sobre `enum class`, substituindo manipulacoes
 *   manuais de `1 << n` propensas a erro por operacoes seguras em C++.
 */

/** Data structure describing a sprite. */
struct Sprite {
	uint16_t height; ///< Height of the sprite.
	uint16_t width;  ///< Width of the sprite.
	int16_t x_offs;  ///< Number of pixels to shift the sprite to the right.
	int16_t y_offs;  ///< Number of pixels to shift the sprite downwards.
	std::byte data[]; ///< Sprite data.
};

/** Flags to control the sprite caching behaviour of large sprites. */
enum class SpriteCacheCtrlFlag : uint8_t {
	AllowZoomMin1xPal, ///< Allow use of sprite min zoom setting at 1x in palette mode.
	AllowZoomMin1x32bpp, ///< Allow use of sprite min zoom setting at 1x in 32bpp mode.
	AllowZoomMin2xPal, ///< Allow use of sprite min zoom setting at 2x in palette mode.
	AllowZoomMin2x32bpp, ///< Allow use of sprite min zoom setting at 2x in 32bpp mode.
};

/** Bitset of \c SpriteCacheCtrlFlag elements. */
using SpriteCacheCtrlFlags = EnumBitSet<SpriteCacheCtrlFlag, uint8_t>;

#endif /* SPRITECACHE_TYPE_H */
