/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file airport_widget.h Types related to the airport widgets. */

#ifndef WIDGETS_AIRPORT_WIDGET_H
#define WIDGETS_AIRPORT_WIDGET_H

/* [ESTUDO - AGRUPAMENTO DE CONTRATOS POR DOMINIO E PREFIXOS DE ENUM]
 * Este cabecalho declara os IDs de widgets de duas janelas coesas do dominio de
 * aeroportos: a barra de ferramentas (#BuildAirToolbarWindow) e o seletor de
 * layout/cobertura (#BuildAirportWindow).
 * Como ambos sao enums nao-escopados com tipo subjacente explicito (WidgetID),
 * seus identificadores vivem no escopo global e convertem implicitamente para
 * indices na arvore de widgets da janela. Para evitar colisoes de nomes entre
 * janelas diferentes, o OpenTTD adota prefixos padronizados (WID_AT_ para
 * Airport Toolbar e WID_AP_ para Airport Picker), mantendo o arquivo leve e
 * livre de dependencias pesadas de implementacao.
 */

/** Widgets of the #BuildAirToolbarWindow class. */
enum AirportToolbarWidgets : WidgetID {
	WID_AT_AIRPORT,  ///< Build airport button.
	WID_AT_DEMOLISH, ///< Demolish button.
};

/** Widgets of the #BuildAirportWindow class. */
enum AirportPickerWidgets : WidgetID {
	WID_AP_CLASS_DROPDOWN,  ///< Dropdown of airport classes.
	WID_AP_AIRPORT_LIST,    ///< List of airports.
	WID_AP_SCROLLBAR,       ///< Scrollbar of the list.
	WID_AP_LAYOUT_NUM,      ///< Current number of the layout.
	WID_AP_LAYOUT_DECREASE, ///< Decrease the layout number.
	WID_AP_LAYOUT_INCREASE, ///< Increase the layout number.
	WID_AP_AIRPORT_SPRITE,  ///< A visual display of the airport currently selected.
	WID_AP_EXTRA_TEXT,      ///< Additional text about the airport.
	WID_AP_COVERAGE_LABEL,  ///< Label if you want to see the coverage.
	WID_AP_BTN_DONTHILIGHT, ///< Don't show the coverage button.
	WID_AP_BTN_DOHILIGHT,   ///< Show the coverage button.
	WID_AP_ACCEPTANCE,      ///< Acceptance info.
};

#endif /* WIDGETS_AIRPORT_WIDGET_H */
