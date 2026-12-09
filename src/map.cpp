/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file map.cpp Base functions related to the map and distances on them. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Implementação do gerenciamento de memória do mapa e das funções geométricas sobre tiles:
 * - Alocação dos arrays do mapa (`Map::Allocate`)
 * - Validação de bordas (`TileAdd`, `TileAddWrap`)
 * - Tabelas de consulta rápida (lookup tables) de direções para deslocamentos `(dx, dy)`
 * - Cálculos de distância (Manhattan, Euclidiana ao quadrado, Máxima/Chebyshev) e busca em espiral.
 */

#include "stdafx.h"
#include "debug.h"
#include "water_map.h"
#include "error_func.h"
#include "pathfinder/water_regions.h"

#include "safeguards.h"

/*
 * [ESTUDO - DEFINIÇÃO DOS ATRIBUTOS ESTÁTICOS DE Map E Tile]
 * O comentário com `static` antes de cada variável abaixo é uma convenção do OpenTTD para lembrar
 * o leitor de que essas variáveis foram declaradas como `static` dentro da classe/struct no `.h`
 * (no `.cpp` a palavra-chave `static` não pode ser repetida na definição de membros de classe).
 */
/* static */ uint Map::log_x;     ///< 2^_map_log_x == _map_size_x
/* static */ uint Map::log_y;     ///< 2^_map_log_y == _map_size_y
/* static */ uint Map::size_x;    ///< Size of the map along the X
/* static */ uint Map::size_y;    ///< Size of the map along the Y
/* static */ uint Map::size;      ///< The number of tiles on the map
/* static */ uint Map::tile_mask; ///< _map_size - 1 (to mask the mapsize)

/* static */ uint Map::initial_land_count; ///< Initial number of land tiles on the map.

/* static */ std::unique_ptr<Tile::TileBase[]> Tile::base_tiles; ///< Base tiles of the map
/* static */ std::unique_ptr<Tile::TileExtended[]> Tile::extended_tiles; ///< Extended tiles of the map


/*
 * [ESTUDO - TESTE BIT-A-BIT DE POTÊNCIA DE 2 E std::make_unique<T[]>]
 * 1. `(size_x & (size_x - 1)) != 0`: clássico algoritmo de manipulação de bits!
 *    Um número inteiro positivo é potência de 2 se e somente se tiver EXATAMENTE UM bit `1` em binário.
 *    Ex.: `64` = `01000000`, `63` = `00111111` -> `64 & 63 == 0` (é potência de 2).
 *    Ex.: `65` = `01000001`, `64` = `01000000` -> `65 & 64 == 64 != 0` (NÃO é potência de 2).
 * 2. `std::make_unique<Tile::TileBase[]>(Map::size)`: aloca na heap um novo array com `Map::size`
 *    elementos zerados (inicialização por valor). Ao atribuir para `Tile::base_tiles`, o `unique_ptr`
 *    automaticamente libera (`delete[]`) o array do mapa anterior, evitando vazamento de memória!
 */
/**
 * (Re)allocates a map with the given dimension
 * @param size_x the width of the map along the NE/SW edge
 * @param size_y the 'height' of the map along the SE/NW edge
 */
/* static */ void Map::Allocate(uint size_x, uint size_y)
{
	/* Make sure that the map size is within the limits and that
	 * size of both axes is a power of 2. */
	if (!IsInsideMM(size_x, MIN_MAP_SIZE, MAX_MAP_SIZE + 1) ||
			!IsInsideMM(size_y, MIN_MAP_SIZE, MAX_MAP_SIZE + 1) ||
			(size_x & (size_x - 1)) != 0 ||
			(size_y & (size_y - 1)) != 0) {
		FatalError("Invalid map size");
	}

	Debug(Facility::Map, Severity::Error, "Allocating map of size {}x{}", size_x, size_y);

	Map::log_x = FindFirstBit(size_x);
	Map::log_y = FindFirstBit(size_y);
	Map::size_x = size_x;
	Map::size_y = size_y;
	Map::size = size_x * size_y;
	Map::tile_mask = Map::size - 1;

	Tile::base_tiles = std::make_unique<Tile::TileBase[]>(Map::size);
	Tile::extended_tiles = std::make_unique<Tile::TileExtended[]>(Map::size);

	AllocateWaterRegions();
}

/* static */ void Map::CountLandTiles()
{
	/* Count number of tiles that are land. */
	Map::initial_land_count = 0;
	for (const auto tile : Map::Iterate()) {
		Map::initial_land_count += IsWaterTile(tile) ? 0 : 1;
	}

	/* Compensate for default values being set for (or users are most familiar with) at least
	 * very low sea level. Dividing by 12 adds roughly 8%. */
	Map::initial_land_count += Map::initial_land_count / 12;
	Map::initial_land_count = std::min(Map::initial_land_count, Map::size);
}

/**
 * Get a tile from the virtual XY-coordinate.
 * Coordinates outside of the map are clamped to the map edge.
 * @param x The virtual x coordinate of the tile.
 * @param y The virtual y coordinate of the tile.
 * @return The TileIndex calculated by the coordinate, clamped to the map bounds.
 */
TileIndex TileVirtXYClampedToMap(int x, int y)
{
	return TileIndex{(static_cast<uint>(Clamp<int>(y / static_cast<int>(TILE_SIZE), 0, Map::MaxY())) << Map::LogX()) + static_cast<uint>(Clamp<int>(x / static_cast<int>(TILE_SIZE), 0, Map::MaxX()))};
}

#ifdef _DEBUG
TileIndex TileAdd(TileIndex tile, TileIndexDiff offset)
{
	int dx = offset & Map::MaxX();
	if (dx >= (int)Map::SizeX() / 2) dx -= Map::SizeX();
	int dy = (offset - dx) / (int)Map::SizeX();

	uint32_t x = TileX(tile) + dx;
	uint32_t y = TileY(tile) + dy;

	assert(x < Map::SizeX());
	assert(y < Map::SizeY());
	assert(TileXY(x, y) == Map::WrapToMap(tile + offset));

	return TileXY(x, y);
}
#endif

/**
 * This function checks if we add addx/addy to tile, if we
 * do wrap around the edges. For example, tile = (10,2) and
 * addx = +3 and addy = -4. This function will now return
 * INVALID_TILE, because the y is wrapped. This is needed in
 * for example, farmland. When the tile is not wrapped,
 * the result will be tile + TileDiffXY(addx, addy)
 *
 * @param tile the 'starting' point of the adding
 * @param addx the amount of tiles in the X direction to add
 * @param addy the amount of tiles in the Y direction to add
 * @return translated tile, or INVALID_TILE when it would've wrapped.
 */
TileIndex TileAddWrap(TileIndex tile, int addx, int addy)
{
	uint x = TileX(tile) + addx;
	uint y = TileY(tile) + addy;

	/* Disallow void tiles at the north border. */
	if ((x == 0 || y == 0) && _settings_game.construction.freeform_edges) return INVALID_TILE;

	/* Are we about to wrap? */
	if (x >= Map::MaxX() || y >= Map::MaxY()) return INVALID_TILE;

	return TileXY(x, y);
}

/*
 * [ESTUDO - TABELAS DE CONSULTA (LOOKUP TABLES)]
 * Em vez de escrever vários `if`/`switch` toda vez que precisamos andar 1 tile em uma direção,
 * armazenamos os deslocamentos `{dx, dy}` em arrays constantes indexados diretamente pelo enum da direção.
 * Assim, achar o vizinho em qualquer direção é uma única leitura de memória em tempo constante O(1).
 * Nota: o eixo X cresce para Sudoeste (SW) e o eixo Y cresce para Sudeste (SE) na projeção isométrica do jogo.
 */
/** 'Lookup table' for tile offsets given an Axis */
extern const AxisIndexArray<TileIndexDiffC> _tileoffs_by_axis{{{
	{1, 0}, // Axis::X
	{0, 1}, // Axis::Y
}}};

/** 'Lookup table' for tile offsets given a DiagDirection */
extern const DiagDirectionIndexArray<TileIndexDiffC> _tileoffs_by_diagdir{{{
	{-1,  0}, // DiagDirection::NE
	{ 0,  1}, // DiagDirection::SE
	{ 1,  0}, // DiagDirection::SW
	{ 0, -1}, // DiagDirection::NW
}}};

/** 'Lookup table' for tile offsets given a Direction */
extern const DirectionIndexArray<TileIndexDiffC> _tileoffs_by_dir{{{
	{-1, -1}, // Direction::N
	{-1,  0}, // Direction::NE
	{-1,  1}, // Direction::E
	{ 0,  1}, // Direction::SE
	{ 1,  1}, // Direction::S
	{ 1,  0}, // Direction::SW
	{ 1, -1}, // Direction::W
	{ 0, -1}, // Direction::NW
}}};

/*
 * [ESTUDO - MÉTRICAS DE DISTÂNCIA EM JOGOS DE GRADE (GRID)]
 * Repare nas três métricas clássicas implementadas abaixo:
 * 1. `DistanceManhattan` (|dx| + |dy|): distância andando apenas na horizontal/vertical (como ruas em quarteirões).
 * 2. `DistanceSquare` (dx² + dy²): distância em linha reta AO QUADRADO! Em jogos evitamos calcular raiz
 *    quadrada (`std::sqrt`) sempre que só queremos COMPARAR distâncias (se `d1 < d2`, então `d1² < d2²`),
 *    pois multiplicação inteira é muito mais rápida e exata (sem imprecisão de ponto flutuante).
 * 3. `DistanceMax` (max(|dx|, |dy|)): distância de Chebyshev — número de passos se puder andar na diagonal
 *    (como o rei no xadrez).
 */
/**
 * Gets the Manhattan distance between the two given tiles.
 * The Manhattan distance is the sum of the delta of both the
 * X and Y component.
 * Also known as L1-Norm
 * @param t0 the start tile
 * @param t1 the end tile
 * @return the distance
 */
uint DistanceManhattan(TileIndex t0, TileIndex t1)
{
	const uint dx = Delta(TileX(t0), TileX(t1));
	const uint dy = Delta(TileY(t0), TileY(t1));
	return dx + dy;
}


/**
 * Gets the 'Square' distance between the two given tiles.
 * The 'Square' distance is the square of the shortest (straight line)
 * distance between the two tiles.
 * Also known as Euclidean- or L2-Norm squared.
 * @param t0 the start tile
 * @param t1 the end tile
 * @return the distance
 */
uint DistanceSquare(TileIndex t0, TileIndex t1)
{
	const int dx = TileX(t0) - TileX(t1);
	const int dy = TileY(t0) - TileY(t1);
	return dx * dx + dy * dy;
}


/**
 * Gets the biggest distance component (x or y) between the two given tiles.
 * Also known as L-Infinity-Norm.
 * @param t0 the start tile
 * @param t1 the end tile
 * @return the distance
 */
uint DistanceMax(TileIndex t0, TileIndex t1)
{
	const uint dx = Delta(TileX(t0), TileX(t1));
	const uint dy = Delta(TileY(t0), TileY(t1));
	return std::max(dx, dy);
}


/**
 * Gets the biggest distance component (x or y) between the two given tiles
 * plus the Manhattan distance, i.e. two times the biggest distance component
 * and once the smallest component.
 * @param t0 the start tile
 * @param t1 the end tile
 * @return the distance
 */
uint DistanceMaxPlusManhattan(TileIndex t0, TileIndex t1)
{
	const uint dx = Delta(TileX(t0), TileX(t1));
	const uint dy = Delta(TileY(t0), TileY(t1));
	return dx > dy ? 2 * dx + dy : 2 * dy + dx;
}

/**
 * Param the minimum distance to an edge
 * @param tile the tile to get the distance from
 * @return the distance from the edge in tiles
 */
uint DistanceFromEdge(TileIndex tile)
{
	const uint xl = TileX(tile);
	const uint yl = TileY(tile);
	const uint xh = Map::SizeX() - 1 - xl;
	const uint yh = Map::SizeY() - 1 - yl;
	const uint minl = std::min(xl, yl);
	const uint minh = std::min(xh, yh);
	return std::min(minl, minh);
}

/**
 * Gets the distance to the edge of the map in given direction.
 * @param tile the tile to get the distance from
 * @param dir the direction of interest
 * @return the distance from the edge in tiles
 */
uint DistanceFromEdgeDir(TileIndex tile, DiagDirection dir)
{
	switch (dir) {
		case DiagDirection::NE: return             TileX(tile) - (_settings_game.construction.freeform_edges ? 1 : 0);
		case DiagDirection::NW: return             TileY(tile) - (_settings_game.construction.freeform_edges ? 1 : 0);
		case DiagDirection::SW: return Map::MaxX() - TileX(tile) - 1;
		case DiagDirection::SE: return Map::MaxY() - TileY(tile) - 1;
		default: NOT_REACHED();
	}
}

/*
 * [ESTUDO - BUSCA EM ESPIRAL POR ANÉIS DE DISTÂNCIA MANHATTAN]
 * Para achar a água (ou terra) mais próxima de `tile`, em vez de varrer o mapa inteiro (que seria O(N²)),
 * expandimos anéis em formato de losango com distância Manhattan `dist = 1, 2, 3, ...`.
 * O primeiro tile encontrado que satisfaz `HasTileWaterGround(t) == water` é garantidamente o mais próximo!
 * - `0x7F` e `0x200` são literais em hexadecimal (base 16): `0x7F == 127`, `0x200 == 512`.
 * - `IsInsideMM(val, min, max)` testa o intervalo semiaberto `min <= val < max` (inclui `min`, exclui `max`).
 */
/**
 * Finds the distance for the closest tile with water/land given a tile
 * @param tile  the tile to find the distance too
 * @param water whether to find water or land
 * @return distance to nearest water (max 0x7F) / land (max 0x1FF; 0x200 if there is no land)
 */
uint GetClosestWaterDistance(TileIndex tile, bool water)
{
	if (HasTileWaterGround(tile) == water) return 0;

	uint max_dist = water ? 0x7F : 0x200;

	int x = TileX(tile);
	int y = TileY(tile);

	uint max_x = Map::MaxX();
	uint max_y = Map::MaxY();
	uint min_xy = _settings_game.construction.freeform_edges ? 1 : 0;

	/* go in a 'spiral' with increasing manhattan distance in each iteration */
	for (uint dist = 1; dist < max_dist; dist++) {
		/* next 'diameter' */
		y--;

		/* going counter-clockwise around this square */
		for (DiagDirection dir : EnumRange(DiagDirection::End)) {
			static constexpr DiagDirectionIndexArray<int8_t> ddx{-1,  1,  1, -1};
			static constexpr DiagDirectionIndexArray<int8_t> ddy{ 1,  1, -1, -1};

			int dx = ddx[dir];
			int dy = ddy[dir];

			/* each side of this square has length 'dist' */
			for (uint a = 0; a < dist; a++) {
				/* TileType::Void tiles are not checked (interval is [min; max) for IsInsideMM())*/
				if (IsInsideMM(x, min_xy, max_x) && IsInsideMM(y, min_xy, max_y)) {
					TileIndex t = TileXY(x, y);
					if (HasTileWaterGround(t) == water) return dist;
				}
				x += dx;
				y += dy;
			}
		}
	}

	if (!water) {
		/* no land found - is this a water-only map? */
		for (const auto t : Map::Iterate()) {
			if (!IsTileType(t, TileType::Void) && !IsTileType(t, TileType::Water)) return 0x1FF;
		}
	}

	return max_dist;
}
