/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file transparency_widget.h Types related to the transparency widgets. */

#ifndef WIDGETS_TRANSPARENCY_WIDGET_H
#define WIDGETS_TRANSPARENCY_WIDGET_H

/* [ESTUDO - MAPEAMENTO 1-PARA-1 DE TRANSPARENCIA VIA INTERVALO SEMI-ABERTO]
 * Define a barra flutuante TransparenciesWindow, que controla transparencia e
 * invisibilidade (cadeados) de cada camada visual renderizada no mapa.
 * - Intervalo semi-aberto `[WID_TT_BEGIN, WID_TT_END)`: o alias
 *   `WID_TT_SIGNS = WID_TT_BEGIN` marca o inicio sem consumir um ID extra,
 *   permitindo iterar todos os botoes de camada em um unico laco `for`.
 * - Acoplamento posicional O(1): a ordem dos enumeradores (`SIGNS` ate `TEXT`)
 *   espelha a ordem de `TransparencyOption`, convertendo um clique diretamente
 *   em indice de camada via `widget - WID_TT_BEGIN`.
 * - Painel auxiliar: `WID_TT_BUTTONS` agrupa a linha inferior de botoes que
 *   alternam invisibilidade permanente (lock) para as mesmas camadas.
 */

/** Widgets of the #TransparenciesWindow class. */
enum TransparencyToolbarWidgets : WidgetID {
	/* Button row. */
	WID_TT_BEGIN,                    ///< First toggle button.
	WID_TT_SIGNS = WID_TT_BEGIN,     ///< Signs background transparency toggle button.
	WID_TT_TREES,                    ///< Trees transparency toggle button.
	WID_TT_HOUSES,                   ///< Houses transparency toggle button.
	WID_TT_INDUSTRIES,               ///< industries transparency toggle button.
	WID_TT_BUILDINGS,                ///< Company buildings and structures transparency toggle button.
	WID_TT_BRIDGES,                  ///< Bridges transparency toggle button.
	WID_TT_STRUCTURES,               ///< Object structure transparency toggle button.
	WID_TT_CATENARY,                 ///< Catenary transparency toggle button.
	WID_TT_TEXT,                     ///< Loading and cost/income text transparency toggle button.
	WID_TT_END,                      ///< End of toggle buttons.

	/* Panel with buttons for invisibility */
	WID_TT_BUTTONS,                  ///< Panel with 'invisibility' buttons.
};

#endif /* WIDGETS_TRANSPARENCY_WIDGET_H */
