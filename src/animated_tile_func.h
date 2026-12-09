/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file animated_tile_func.h %Tile animation! */

#ifndef ANIMATED_TILE_FUNC_H
#define ANIMATED_TILE_FUNC_H

/*
 * [ESTUDO - LISTA ESPARSA DE TILES ANIMADOS E REMOCAO DIFERIDA (`immediate = false`)]
 * Um mapa grande do OpenTTD tem milhoes de tiles, mas apenas uma pequena fracao
 * possui animacoes ativas (semaforos, chamines de industria, fontes, radar de
 * aeroporto). Em vez de varrer o mapa inteiro a cada tick, o jogo mantem uma
 * lista esparsa gerenciada por `AddAnimatedTile` e `AnimateAnimatedTiles()`.
 *
 * Note o parametro `bool immediate = false` em `DeleteAnimatedTile`: remover
 * itens de um vetor enquanto `AnimateAnimatedTiles()` o percorre invalidaria
 * iteradores; por padrao a remocao e adiada com seguranca para depois do laco.
 */
#include "tile_type.h"

void AddAnimatedTile(TileIndex tile, bool mark_dirty = true);
void DeleteAnimatedTile(TileIndex tile, bool immediate = false);
void AnimateAnimatedTiles();
void InitializeAnimatedTiles();

#endif /* ANIMATED_TILE_FUNC_H */
