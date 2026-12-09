/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file dropdown_widget.h Types related to the dropdown widgets. */

#ifndef WIDGETS_DROPDOWN_WIDGET_H
#define WIDGETS_DROPDOWN_WIDGET_H

/* [ESTUDO - COMPONENTE BASE DE DROPDOWN COM LAYOUT ADAPTATIVO VIA SELECTION]
 * DropdownMenuWidgets define o contrato interno de #DropdownWindow, o componente
 * de menu suspenso compartilhado por praticamente toda a interface do OpenTTD.
 * Dois IDs ilustram como a arvore NWidget adapta o layout em tempo de execucao:
 * - WID_DM_FILTER_SEL alterna a exibicao da caixa de busca (WID_DM_FILTER_PANEL
 *   e WID_DM_FILTER) quando o menu suporta filtragem textual de itens.
 * - WID_DM_SHOW_SCROLL oculta a barra WID_DM_SCROLL quando todos os itens cabem
 *   na area WID_DM_ITEMS sem necessidade de rolagem, mantendo o popup compacto.
 */

/** Widgets of the #DropdownWindow class. */
enum DropdownMenuWidgets : WidgetID {
	WID_DM_FILTER_SEL, ///< Selection for item filter.
	WID_DM_FILTER_PANEL, ///< Panel for item filter.
	WID_DM_FILTER, ///< Item filter.
	WID_DM_ITEMS, ///< Panel showing the dropdown items.
	WID_DM_SHOW_SCROLL, ///< Hide scrollbar if too few items.
	WID_DM_SCROLL, ///< Scrollbar.
};

#endif /* WIDGETS_DROPDOWN_WIDGET_H */
