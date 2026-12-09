/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file map_type.h Types related to maps. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Convenção de nomenclatura do OpenTTD:
 * - Arquivos `*_type.h` definem apenas TIPOS, structs, enums e constantes leves.
 * - Arquivos `*_func.h` definem FUNÇÕES que operam sobre esses tipos.
 * Separar `type` e `func` reduz dependências entre cabeçalhos e acelera a compilação!
 */
#ifndef MAP_TYPE_H
#define MAP_TYPE_H

/*
 * [ESTUDO - typedef vs using E DESLOCAMENTOS COM SINAL]
 * `typedef int32_t TileIndexDiff;` cria um apelido para `int32_t` (inteiro COM sinal de 32 bits).
 * Em C++ moderno, costuma-se preferir `using TileIndexDiff = int32_t;`, mas `typedef` ainda é
 * muito encontrado em bases de código antigas e tem exatamente o mesmo efeito.
 * Por que COM sinal (`int32_t`)? Porque a diferença entre dois tiles pode ser negativa (andar para trás no vetor do mapa).
 */
/**
 * An offset value between two tiles.
 *
 * This value is used for the difference between
 * two tiles. It can be added to a TileIndex to get
 * the resulting TileIndex of the start tile applied
 * with this saved difference.
 *
 * @see TileDiffXY(int, int)
 */
typedef int32_t TileIndexDiff;

/*
 * [ESTUDO - DESLOCAMENTO 2D (x, y)]
 * Enquanto `TileIndexDiff` guarda o deslocamento já achatado em 1D, `TileIndexDiffC` guarda
 * o par de coordenadas relativas `(x, y)` usando `int16_t` (2 bytes cada, intervalo -32768 a 32767),
 * mais do que suficiente já que o mapa máximo tem 4096 tiles de lado.
 */
/**
 * A pair-construct of a TileIndexDiff.
 *
 * This can be used to save the difference between to
 * tiles as a pair of x and y value.
 */
struct TileIndexDiffC {
	int16_t x;        ///< The x value of the coordinate
	int16_t y;        ///< The y value of the coordinate
};

/*
 * [ESTUDO - DIMENSÕES EM POTÊNCIAS DE 2 E OPERADOR <<]
 * - `1U`: o sufixo `U` indica um literal inteiro sem sinal (`unsigned int`).
 * - `1U << 6` = 2^6 = 64 tiles (menor lado possível de mapa).
 * - `1U << 12` = 2^12 = 4096 tiles (maior lado possível de mapa).
 * Manter o mapa sempre em potências de 2 permite converter (x, y) <-> índice 1D usando apenas
 * deslocamentos de bits (`<<`, `>>`) e máscara (`&`), sem multiplicações nem divisões lentas!
 */
/** Minimal and maximal map width and height */
static const uint MIN_MAP_SIZE_BITS = 6;                       ///< Minimal size of map is equal to 2 ^ MIN_MAP_SIZE_BITS
static const uint MAX_MAP_SIZE_BITS = 12;                      ///< Maximal size of map is equal to 2 ^ MAX_MAP_SIZE_BITS
static const uint MIN_MAP_SIZE      = 1U << MIN_MAP_SIZE_BITS; ///< Minimal map size = 64
static const uint MAX_MAP_SIZE      = 1U << MAX_MAP_SIZE_BITS; ///< Maximal map size = 4096

/* [ESTUDO] Enumeração fortemente tipada (1 byte) para a ferramenta de terraplanagem (nivelar, abaixar ou elevar terreno). */
/** Argument for CmdLevelLand describing what to do. */
enum class LevelMode : uint8_t {
	Level, ///< Level the land.
	Lower, ///< Lower the land.
	Raise, ///< Raise the land.
};

#endif /* MAP_TYPE_H */
