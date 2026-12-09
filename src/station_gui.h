/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file station_gui.h Contains enums and function declarations connected with stations GUI. */

#ifndef STATION_GUI_H
#define STATION_GUI_H

#include "core/geometry_type.hpp"
#include "tilearea_orthogonal.h"
#include "window_type.h"
#include "station_type.h"

/* [ESTUDO - INTERFACE PÚBLICA DA GUI DE ESTAÇÕES E CALLBACKS]
 * Este cabeçalho expõe o contrato mínimo necessário para ferramentas de construção
 * (ferrovias, rodovias, aeroportos e docas) integrarem a pré-visualização da área
 * de cobertura e o diálogo de escolha de estação a unir (distant join).
 * Conceitos de C++ em destaque:
 * 1. `enum StationCoverageType : uint8_t`: especifica explicitamente o tipo inteiro
 *    subjacente de 1 byte para economizar memória e tornar o tamanho previsível.
 * 2. `using StationPickerCmdProc = std::function<bool(bool test, StationID to_join)>`:
 *    aplica type erasure funcional para desacoplar a janela seletora (`ShowSelect*`)
 *    do comando real de construção. Cada ferramenta passa uma lambda que sabe
 *    testar ou executar seu próprio comando `DoCommand` ao escolher `to_join`.
 */


/** Types of cargo to display for station coverage. */
enum StationCoverageType : uint8_t {
	SCT_PASSENGERS_ONLY,     ///< Draw only passenger class cargoes.
	SCT_NON_PASSENGERS_ONLY, ///< Draw all non-passenger class cargoes.
	SCT_ALL,                 ///< Draw all cargoes.
};

int DrawStationCoverageAreaText(const Rect &r, StationCoverageType sct, int rad, bool supplies);
void CheckRedrawStationCoverage(const Window *w);
void CheckRedrawRailWaypointCoverage(const Window *w);
void CheckRedrawRoadWaypointCoverage(const Window *w);

using StationPickerCmdProc = std::function<bool(bool test, StationID to_join)>;

void ShowSelectStationIfNeeded(TileArea ta, StationPickerCmdProc proc);
void ShowSelectRailWaypointIfNeeded(TileArea ta, StationPickerCmdProc proc);
void ShowSelectRoadWaypointIfNeeded(TileArea ta, StationPickerCmdProc proc);

#endif /* STATION_GUI_H */
