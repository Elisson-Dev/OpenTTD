/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signs_func.h Functions related to signs. */

#ifndef SIGNS_FUNC_H
#define SIGNS_FUNC_H

#include "signs_type.h"
#include "tile_type.h"

/* [ESTUDO - SEPARACAO DE INTERFACES, FORWARD DECLARATION E CONST-CORRECTNESS]
 * Este cabecalho expoe a API funcional das placas do mapa, reunindo operacoes de
 * simulacao (`signs.cpp`) e pontos de entrada de interface grafica (`signs_gui.cpp`).
 *
 * Boas praticas de organizacao em C++ demonstradas:
 * - Forward declaration (`struct Window;`): permite declarar `Window *ShowSignList()`
 *   sem incluir `window_gui.h`, quebrando dependencias circulares entre cabecalhos.
 * - `const Sign *si` (const-correctness): garante em tempo de compilacao que funcoes de
 *   consulta ou abertura de janelas nao modificam os dados da placa diretamente (toda
 *   alteracao real passa pelos comandos em `signs_cmd.h`).
 * - Tipos fortes (`SignID`, `TileIndex`): evitam troca acidental de inteiros em chamadas.
 */

struct Window;

void UpdateAllSignVirtCoords();
void PlaceProc_Sign(TileIndex tile);
bool CompanyCanEditSign(const Sign *si);

/* signs_gui.cpp */
void ShowRenameSignWindow(const Sign *si);
void HandleClickOnSign(const Sign *si);
void DeleteRenameSignWindow(SignID sign);

Window *ShowSignList();

#endif /* SIGNS_FUNC_H */
