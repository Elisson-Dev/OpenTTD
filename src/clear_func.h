/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file clear_func.h Functions related to clear (TileType::Clear) land. */

#ifndef CLEAR_FUNC_H
#define CLEAR_FUNC_H

#include "tile_cmd.h"

/* [ESTUDO - INTERFACE PUBLICA DE TERRENO LIVRE E CONST-CORRECTNESS]
 * Este header exporta apenas as funcoes de `clear_cmd.cpp` que precisam ser chamadas
 * por outros subsistemas (como geracao de mundo para `GenerateRocks` e outros tipos
 * de tile que reutilizam o desenho de solo gramado ou acidentado).
 *
 * Observe dois bons habitos de C++ e modularizacao:
 * - Os ponteiros `const TileInfo *ti` garantem const-correctness: as funcoes de desenho
 *   apenas leem coordenadas, altura e inclinacao (`tileh`) sem poder alterar o contexto.
 * - Enquanto estas funcoes tem ligacao externa (declaradas aqui), os callbacks internos
 *   de `TileTypeProcs` permanecem `static` em `clear_cmd.cpp`, ocultando detalhes privados.
 */

void DrawRoughLandTile(const TileInfo *ti);
void DrawClearLandTile(const TileInfo *ti, uint8_t density);
void GenerateRocks(TileIndex tile, uint32_t count);

#endif /* CLEAR_FUNC_H */
