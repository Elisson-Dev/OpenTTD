/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tilehighlight_func.h Functions related to tile highlights. */

#ifndef TILEHIGHLIGHT_FUNC_H
#define TILEHIGHLIGHT_FUNC_H

#include "gfx_type.h"
#include "tilehighlight_type.h"

/* [ESTUDO - DESTAQUE DE TILES NO VIEWPORT E LINKAGE EXTERNA (extern)]
 * Este cabecalho expoe a API de selecao e destaque visual de tiles no mapa
 * (como arrastar trilhos, demolir areas, posicionar estacoes ou construir terrenos).
 *
 * Dois conceitos importantes de C++ e arquitetura de jogos aqui:
 * 1) Separacao `*_type.h` vs `*_func.h`: este arquivo declara apenas as funcoes
 *    operacionais (`SetObjectToPlace`, `VpStartPlaceSizing`, `UpdateTileSelection`),
 *    enquanto as structs e enums ficam em `tilehighlight_type.h`. Isso reduz
 *    acoplamento e acelera a recompilacao.
 * 2) `extern TileHighlightData _thd;`: a palavra-chave `extern` declara uma
 *    variavel global sem alocar memoria aqui — a definicao unica fica no `.cpp`
 *    correspondente (`viewport.cpp`). Isso evita erros de "multiple definition"
 *    no linker quando varios arquivos `.cpp` incluem este header, permitindo
 *    compartilhar o estado global do cursor/selecao ativa no viewport.
 */

void PlaceProc_DemolishArea(TileIndex tile);
bool GUIPlaceProcDragXY(ViewportDragDropSelectionProcess proc, TileIndex start_tile, TileIndex end_tile);

bool HandlePlacePushButton(Window *w, WidgetID widget, CursorID cursor, HighLightStyle mode);
void SetObjectToPlaceWnd(CursorID icon, PaletteID pal, HighLightStyle mode, Window *w);
void SetObjectToPlace(CursorID icon, PaletteID pal, HighLightStyle mode, WindowClass window_class, WindowNumber window_num);
void ResetObjectToPlace();

void VpSelectTilesWithMethod(int x, int y, ViewportPlaceMethod method);
void VpStartDragging(ViewportDragDropSelectionProcess process);
void VpStartPlaceSizing(TileIndex tile, ViewportPlaceMethod method, ViewportDragDropSelectionProcess process);
void VpSetPresizeRange(TileIndex from, TileIndex to);
void VpSetPlaceSizingLimit(int limit);

void UpdateTileSelection();

extern TileHighlightData _thd;

#endif /* TILEHIGHLIGHT_FUNC_H */
