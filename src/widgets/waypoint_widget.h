/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file waypoint_widget.h Types related to the waypoint widgets. */

#ifndef WIDGETS_WAYPOINT_WIDGET_H
#define WIDGETS_WAYPOINT_WIDGET_H

/* [ESTUDO - CONTRATO DE WIDGETS DE WAYPOINTS]
 * Declara os identificadores tipados (`: WidgetID`) utilizados pela janela
 * WaypointWindow para inspecionar pontos de passagem (waypoints ferroviarios
 * e boias maritimas) usados no roteamento fino de frotas.
 *
 * Papel arquitetural e boas praticas:
 * - Cabecalho de contrato puro (Header-Only Interface): nao inclui dependencias
 *   pesadas e expoe somente os indices simbolicos que conectam a arvore estatica
 *   de layout (NWidgetPart) aos handlers de clique (OnClick) e atualizacao visual.
 * - Composicao reutilizavel: ilustra o padrao recorrente das janelas de entidades
 *   do mapa no OpenTTD, combinando viewport embarcada (`WID_W_VIEWPORT`), acao de
 *   foco na camera principal, renomeacao, consulta de veiculos associados e
 *   alternancia da visualizacao de area de cobertura (`WID_W_CATCHMENT`).
 */

/** Widgets of the #WaypointWindow class. */
enum WaypointWidgets : WidgetID {
	WID_W_CAPTION,       ///< Caption of window.
	WID_W_VIEWPORT,      ///< The viewport on this waypoint.
	WID_W_CENTER_VIEW,   ///< Center the main view on this waypoint.
	WID_W_RENAME,        ///< Rename this waypoint.
	WID_W_SHOW_VEHICLES, ///< Show the vehicles visiting this waypoint.
	WID_W_CATCHMENT,     ///< Coverage button.
};

#endif /* WIDGETS_WAYPOINT_WIDGET_H */
