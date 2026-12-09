/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file build_vehicle_widget.h Types related to the build_vehicle widgets. */

#ifndef WIDGETS_BUILD_VEHICLE_WIDGET_H
#define WIDGETS_BUILD_VEHICLE_WIDGET_H

/* [ESTUDO - COMPOSICAO DE FILTROS, CONTAINERS DINAMICOS E EVOLUCAO DE GUI]
 * BuildVehicleWidgets define os IDs da janela unificada #BuildVehicleWindow,
 * usada para comprar trens, veiculos rodoviarios, navios e aeronaves.
 * O enum organiza o contrato visual em blocos funcionais: ordenacao, filtragem
 * combinada (carga, texto em WID_BV_FILTER, motores ocultos e container dinamico
 * de badges WID_BV_BADGE_FILTER), lista com scrollbar, painel de detalhes e acoes.
 * Repare em WID_BV_BUILD_SEL: um no seletor (NWID_SELECTION) que alterna widgets
 * conforme o contexto. Usar constantes simbolicas em enum : WidgetID permite
 * evoluir a tela com novos filtros sem quebrar indices numericos fixos.
 */

/** Widgets of the #BuildVehicleWindow class. */
enum BuildVehicleWidgets : WidgetID {
	WID_BV_CAPTION,                   ///< Caption of window.
	WID_BV_SORT_ASCENDING_DESCENDING, ///< Sort direction.
	WID_BV_SORT_DROPDOWN,             ///< Criteria of sorting dropdown.
	WID_BV_CARGO_FILTER_DROPDOWN,     ///< Cargo filter dropdown.
	WID_BV_FILTER,                    ///< Filter by name.
	WID_BV_SHOW_HIDDEN_ENGINES,       ///< Toggle whether to display the hidden vehicles.
	WID_BV_LIST,                      ///< List of vehicles.
	WID_BV_SCROLLBAR,                 ///< Scrollbar of list.
	WID_BV_PANEL,                     ///< Button panel.
	WID_BV_BUILD,                     ///< Build panel.
	WID_BV_SHOW_HIDE,                 ///< Button to hide or show the selected engine.
	WID_BV_BUILD_SEL,                 ///< Build button.
	WID_BV_RENAME,                    ///< Rename button.
	WID_BV_CONFIGURE_BADGES, ///< Button to configure badges.
	WID_BV_BADGE_FILTER, ///< Container for dropdown badge filters.
};

#endif /* WIDGETS_BUILD_VEHICLE_WIDGET_H */
