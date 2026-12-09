/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file bridge_widget.h Types related to the bridge widgets. */

#ifndef WIDGETS_BRIDGE_WIDGET_H
#define WIDGETS_BRIDGE_WIDGET_H

/* [ESTUDO - CONTRATO DE LISTA ORDENAVEL E INDICES DENSO EM WIDGETID]
 * BuildBridgeSelectionWidgets define o contrato simbolico de #BuildBridgeWindow,
 * ilustrando o padrao recorrente de "lista rolavel e ordenavel" na GUI do OpenTTD:
 * titulo (CAPTION), controles de direcao e criterio de ordenacao (DROPDOWN_*),
 * area de exibicao (BRIDGE_LIST) e barra de rolagem pareada (SCROLLBAR).
 * Ao especificar ": WidgetID", o compilador gera uma sequencia densa de indices
 * inteiros a partir de 0 que mapeia diretamente para os nos da arvore NWidget,
 * desacoplando a identidade logica de cada controle da sua geometria de tela.
 */

/** Widgets of the #BuildBridgeWindow class. */
enum BuildBridgeSelectionWidgets : WidgetID {
	WID_BBS_CAPTION,           ///< Caption of the window.
	WID_BBS_DROPDOWN_ORDER,    ///< Direction of sort dropdown.
	WID_BBS_DROPDOWN_CRITERIA, ///< Criteria of sort dropdown.
	WID_BBS_BRIDGE_LIST,       ///< List of bridges.
	WID_BBS_SCROLLBAR,         ///< Scrollbar of the list.
};

#endif /* WIDGETS_BRIDGE_WIDGET_H */
