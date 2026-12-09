/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file viewport_sprite_sorter.h Types related to sprite sorting. */

#ifndef VIEWPORT_SPRITE_SORTER_H
#define VIEWPORT_SPRITE_SORTER_H

#include "gfx_type.h"

/* [ESTUDO - LAYOUT ORIENTADO A SIMD E DESPACHO DE ORDENADOR DE SPRITES]
 * Define o tipo ParentSpriteToDraw e os ponteiros de funcao que selecionam em tempo de execucao
 * qual algoritmo ordenara a profundidade (painter's algorithm) dos sprites no viewport.
 * - Layout amigo de registradores XMM (128 bits): os campos xmin/ymin/zmin/x e xmax/ymax/zmax/y
 *   sao agrupados em dois blocos contiguos de 16 bytes (4 x int32_t cada), permitindo carregar e
 *   comparar as tres dimensoes da caixa delimitadora de uma vez via instrucoes SIMD.
 * - Padrao Strategy com ponteiros de funcao: VpSorterChecker e VpSpriteSorter desacoplam a
 *   deteccao de suporte de CPU (InitializeSpriteSorter) da implementacao concreta (SSE4.1 ou
 *   versao escalar portavel), protegendo o codigo especifico de arquitetura com #ifdef WITH_SSE.
 * - Lista encadeada por indice: 'first_child' referencia sprites filhos armazenados em outro vetor.
 */

/** Parent sprite that should be drawn */
struct ParentSpriteToDraw {
	/* Block of 16B loadable in xmm register */
	int32_t xmin;                     ///< minimal world X coordinate of bounding box
	int32_t ymin;                     ///< minimal world Y coordinate of bounding box
	int32_t zmin;                     ///< minimal world Z coordinate of bounding box
	int32_t x;                        ///< screen X coordinate of sprite

	/* Second block of 16B loadable in xmm register */
	int32_t xmax;                     ///< maximal world X coordinate of bounding box
	int32_t ymax;                     ///< maximal world Y coordinate of bounding box
	int32_t zmax;                     ///< maximal world Z coordinate of bounding box
	int32_t y;                        ///< screen Y coordinate of sprite

	SpriteID image;                 ///< sprite to draw
	PaletteID pal;                  ///< palette to use
	const SubSprite *sub;           ///< only draw a rectangular part of the sprite

	int32_t left;                     ///< minimal screen X coordinate of sprite (= x + sprite->x_offs), reference point for child sprites
	int32_t top;                      ///< minimal screen Y coordinate of sprite (= y + sprite->y_offs), reference point for child sprites

	int32_t first_child;              ///< the first child to draw.
	uint32_t order;                   ///< Used during sprite sorting
};

typedef std::vector<ParentSpriteToDraw*> ParentSpriteToSortVector;

/** Type for method for checking whether a viewport sprite sorter exists. */
typedef bool (*VpSorterChecker)();
/** Type for the actual viewport sprite sorter. */
typedef void (*VpSpriteSorter)(ParentSpriteToSortVector *psd);

#ifdef WITH_SSE
bool ViewportSortParentSpritesSSE41Checker();
void ViewportSortParentSpritesSSE41(ParentSpriteToSortVector *psdv);
#endif

void InitializeSpriteSorter();

#endif /* VIEWPORT_SPRITE_SORTER_H */
