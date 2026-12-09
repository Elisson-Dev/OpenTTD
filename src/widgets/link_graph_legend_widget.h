/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file link_graph_legend_widget.h Types related to the linkgraph_legend widgets. */

#ifndef WIDGETS_LINKGRAPH_LEGEND_WIDGET_H
#define WIDGETS_LINKGRAPH_LEGEND_WIDGET_H

#include "../cargo_type.h"

/* [ESTUDO - ARITMETICA DE CONSTANTES PARA FAIXAS DE WIDGETS EM COMPILE-TIME]
 * Este cabeçalho define os IDs da legenda do grafo de distribuição de cargas
 * (`LinkGraphLegend`), onde existem famílias inteiras de botões gerados
 * conforme limites do motor (níveis de saturação, empresas e tipos de carga).
 *
 * Em C++, valores de `enum` são expressões constantes avaliadas em tempo de
 * compilação. Aqui, o código reserva intervalos contíguos de `WidgetID` usando
 * constantes simbólicas (`MAX_COMPANIES` e `NUM_CARGO` vindas de `cargo_type.h`):
 *   - `WID_LGL_SATURATION_FIRST` .. `WID_LGL_SATURATION_LAST` (12 níveis),
 *   - `WID_LGL_COMPANY_FIRST`    .. `WID_LGL_COMPANY_LAST`,
 *   - `WID_LGL_CARGO_FIRST`      .. `WID_LGL_CARGO_LAST`.
 *
 * Na GUI, isso permite testar cliques por faixa (`widget >= FIRST && widget <= LAST`)
 * e recuperar o índice da empresa ou carga em O(1) via subtração direta
 * (`widget - WID_LGL_CARGO_FIRST`), sem tabelas de mapeamento dinâmicas.
 */

/** Widgets of the WindowClass::LinkGraphLegend. */

enum LinkGraphLegendWidgets : WidgetID {
	WID_LGL_CAPTION,           ///< Caption widget.
	WID_LGL_SATURATION,        ///< Saturation legend.
	WID_LGL_SATURATION_FIRST,
	WID_LGL_SATURATION_LAST = WID_LGL_SATURATION_FIRST + 11,
	WID_LGL_COMPANIES,         ///< Company selection widget.
	WID_LGL_COMPANY_FIRST,
	WID_LGL_COMPANY_LAST = WID_LGL_COMPANY_FIRST + MAX_COMPANIES - 1,
	WID_LGL_COMPANIES_ALL,
	WID_LGL_COMPANIES_NONE,
	WID_LGL_CARGOES,           ///< Cargo selection widget.
	WID_LGL_CARGO_FIRST,
	WID_LGL_CARGO_LAST = WID_LGL_CARGO_FIRST + NUM_CARGO - 1,
	WID_LGL_CARGOES_ALL,
	WID_LGL_CARGOES_NONE,
};

#endif /* WIDGETS_LINKGRAPH_LEGEND_WIDGET_H */
