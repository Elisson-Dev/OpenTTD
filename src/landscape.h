/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file landscape.h Functions related to OTTD's landscape. */

/*
 * [ESTUDO - MATEMÁTICA DE JOGOS ISOMÉTRICOS: Projeção 3D <-> 2D e Relevo]
 * Este header reúne duas peças essenciais do terreno do OpenTTD:
 * 1. **Altitudes, inclinações (`Slope`) e fundações**: `GetSlopePixelZ(x, y)`
 *    calcula a altura exata em pixels de qualquer ponto `(x, y)` sobre uma
 *    ladeira (interpolando entre os 4 cantos do tile) — usado para desenhar
 *    veículos subindo morros suavemente;
 * 2. **Projeção Isométrica (`RemapCoords` e `InverseRemapCoords`)**: as duas
 *    fórmulas algébricas clássicas que transformam o mundo 3D `(x, y, z)` nos
 *    losangos 2:1 da tela 2D e convertem cliques do mouse de volta para tiles!
 */

#ifndef LANDSCAPE_H
#define LANDSCAPE_H

#include "core/geometry_type.hpp"
#include "tile_cmd.h"

static const uint SNOW_LINE_MONTHS = 12; ///< Number of months in the snow line table.
static const uint SNOW_LINE_DAYS   = 32; ///< Number of days in each month in the snow line table.

/**
 * Structure describing the height of the snow line each day of the year
 * @ingroup SnowLineGroup
 */
struct SnowLine {
	uint8_t table[SNOW_LINE_MONTHS][SNOW_LINE_DAYS]; ///< Height of the snow line each day of the year
	uint8_t highest_value = 0; ///< Highest snow line of the year
	uint8_t lowest_value = UINT8_MAX; ///< Lowest snow line of the year
};

bool IsSnowLineSet();
void SetSnowLine(std::unique_ptr<SnowLine> &&snow_line);
uint8_t GetSnowLine();
uint8_t HighestSnowLine();
uint8_t LowestSnowLine();
void ClearSnowLine();

bool IsMapSurroundedByWater();

int GetSlopeZInCorner(Slope tileh, Corner corner);
std::tuple<Slope, int> GetFoundationSlope(TileIndex tile);

uint GetPartialPixelZ(int x, int y, Slope corners);
int GetSlopePixelZ(int x, int y, bool ground_vehicle = false);
int GetSlopePixelZOutsideMap(int x, int y);
std::tuple<int, int> GetSlopePixelZOnEdge(Slope tileh, DiagDirection edge, int z);

/**
 * Determine the Z height of a corner relative to TileZ.
 *
 * @pre The slope must not be a halftile slope.
 *
 * @param tileh The slope.
 * @param corner The corner.
 * @return Z position of corner relative to TileZ.
 */
inline int GetSlopePixelZInCorner(Slope tileh, Corner corner)
{
	return GetSlopeZInCorner(tileh, corner) * TILE_HEIGHT;
}

/**
 * Get slope of a tile on top of a (possible) foundation
 * If a tile does not have a foundation, the function returns the same as GetTilePixelSlope.
 *
 * @param tile The tile of interest.
 * @return The slope on top of the foundation and the z of the foundation.
 */
inline std::tuple<Slope, int> GetFoundationPixelSlope(TileIndex tile)
{
	auto [s, z] = GetFoundationSlope(tile);
	return {s, z * TILE_HEIGHT};
}

/*
 * [ESTUDO - ÁLGEBRA LINEAR EM 2 LINHAS: Projeção Isométrica 2:1 (`RemapCoords`)]
 * Como o mapa quadriculado `(x, y)` com altura `z` vira o clássico losango
 * isométrico (2 pixels de largura para cada 1 pixel de altura)?
 *   - Eixo `X` do mundo cresce para o Sudoeste (esquerda e baixo -> `-sx, +sy`);
 *   - Eixo `Y` do mundo cresce para o Sudeste  (direita e baixo  -> `+sx, +sy`);
 *   - Eixo `Z` (altitude) sobe direto para o Norte (`-sy`).
 *
 * Daí nascem as duas linhas famosas:
 *   `pt.x = (y - x) * 2 * ZOOM_BASE;`  (fator 2 cria o losango 2:1!)
 *   `pt.y = (y + x - z) * ZOOM_BASE;`
 *
 * Logo abaixo, `InverseRemapCoords` resolve o sistema linear inverso (para `z = 0`):
 *   `2 * sy - sx = 4 * x * ZOOM_BASE`  ->  `>> (2 + ZOOM_BASE_SHIFT)` devolve `x`!
 *   `2 * sy + sx = 4 * y * ZOOM_BASE`  ->  `>> (2 + ZOOM_BASE_SHIFT)` devolve `y`!
 * E para terrenos montanhosos (`z != 0`), `InverseRemapCoords2` corrige
 * iterativamente pela altura real do relevo para acertar o tile clicado pelo mouse!
 */
/**
 * Map 3D world or tile coordinate to equivalent 2D coordinate as used in the viewports and smallmap.
 * @param x X world or tile coordinate (runs in SW direction in the 2D view).
 * @param y Y world or tile coordinate (runs in SE direction in the 2D view).
 * @param z Z world or tile coordinate (runs in N direction in the 2D view).
 * @return Equivalent coordinate in the 2D view.
 * @see RemapCoords2
 */
inline Point RemapCoords(int x, int y, int z)
{
	Point pt;
	pt.x = (y - x) * 2 * ZOOM_BASE;
	pt.y = (y + x - z) * ZOOM_BASE;
	return pt;
}

/**
 * Map 3D world or tile coordinate to equivalent 2D coordinate as used in the viewports and smallmap.
 * Same as #RemapCoords, except the Z coordinate is read from the map.
 * @param x X world or tile coordinate (runs in SW direction in the 2D view).
 * @param y Y world or tile coordinate (runs in SE direction in the 2D view).
 * @return Equivalent coordinate in the 2D view.
 * @see RemapCoords
 */
inline Point RemapCoords2(int x, int y)
{
	return RemapCoords(x, y, GetSlopePixelZ(x, y, false));
}

/**
 * Map 2D viewport or smallmap coordinate to 3D world or tile coordinate.
 * Function assumes <tt>z == 0</tt>. For other values of \p z, add \p z to \a y before the call.
 * @param x X coordinate of the 2D coordinate.
 * @param y Y coordinate of the 2D coordinate.
 * @return X and Y components of equivalent world or tile coordinate.
 * @note Inverse of #RemapCoords function. Smaller values may get rounded.
 * @see InverseRemapCoords2
 */
inline Point InverseRemapCoords(int x, int y)
{
	Point pt = {(y * 2 - x) >> (2 + ZOOM_BASE_SHIFT), (y * 2 + x) >> (2 + ZOOM_BASE_SHIFT)};
	return pt;
}

Point InverseRemapCoords2(int x, int y, bool clamp_to_map = false, bool *clamped = nullptr);

uint ApplyFoundationToSlope(Foundation f, Slope &s);
/**
 * Applies a foundation to a slope.
 *
 * @pre      Foundation and slope must be valid combined.
 * @param f  The #Foundation.
 * @param s  The #Slope to modify.
 * @return   Increment to the tile Z coordinate.
 */
inline uint ApplyPixelFoundationToSlope(Foundation f, Slope &s)
{
	return ApplyFoundationToSlope(f, s) * TILE_HEIGHT;
}

uint GetFoundationSpriteBlock (TileIndex tile);
void DrawFoundation(TileInfo *ti, Foundation f);

void DoClearSquare(TileIndex tile);
void RunTileLoop();

void InitializeLandscape();
bool GenerateLandscape(uint8_t mode);

#endif /* LANDSCAPE_H */
