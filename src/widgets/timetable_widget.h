/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timetable_widget.h Types related to the timetable widgets. */

#ifndef WIDGETS_TIMETABLE_WIDGET_H
#define WIDGETS_TIMETABLE_WIDGET_H

/* [ESTUDO - JANELA DE HORARIOS (TIMETABLE) E PAINEIS SINCRONIZADOS]
 * Contrato de widgets da TimetableWindow, par complementar de OrdersWindow
 * (alternancia direta entre ambas via `WID_VT_ORDER_VIEW`).
 * - Dois paineis sob uma barra de rolagem: `WID_VT_TIMETABLE_PANEL` (tempos
 *   de espera/viagem e limites de velocidade) e `WID_VT_ARRIVAL_DEPARTURE_PANEL`
 *   (chegadas e partidas previstas) compartilham `WID_VT_SCROLLBAR`, mantendo
 *   as linhas perfeitamente alinhadas durante a rolagem.
 * - Ocultacao condicional (NWID_SELECTION): `WID_VT_ARRIVAL_DEPARTURE_SELECTION`
 *   e `WID_VT_EXPECTED_SELECTION` permitem colapsar o painel de previsoes e o
 *   botao de alternancia esperado/agendado conforme a configuracao do jogador.
 */

/** Widgets of the #TimetableWindow class. */
enum VehicleTimetableWidgets : WidgetID {
	WID_VT_CAPTION,                     ///< Caption of the window.
	WID_VT_ORDER_VIEW,                  ///< Order view.
	WID_VT_TIMETABLE_PANEL,             ///< Timetable panel.
	WID_VT_ARRIVAL_DEPARTURE_PANEL,     ///< Panel with the expected/scheduled arrivals.
	WID_VT_SCROLLBAR,                   ///< Scrollbar for the panel.
	WID_VT_SUMMARY_PANEL,               ///< Summary panel.
	WID_VT_START_DATE,                  ///< Start date button.
	WID_VT_CHANGE_TIME,                 ///< Change time button.
	WID_VT_CLEAR_TIME,                  ///< Clear time button.
	WID_VT_RESET_LATENESS,              ///< Reset lateness button.
	WID_VT_AUTOFILL,                    ///< Autofill button.
	WID_VT_EXPECTED,                    ///< Toggle between expected and scheduled arrivals.
	WID_VT_SHARED_ORDER_LIST,           ///< Show the shared order list.
	WID_VT_ARRIVAL_DEPARTURE_SELECTION, ///< Disable/hide the arrival departure panel.
	WID_VT_EXPECTED_SELECTION,          ///< Disable/hide the expected selection button.
	WID_VT_CHANGE_SPEED,                ///< Change speed limit button.
	WID_VT_CLEAR_SPEED,                 ///< Clear speed limit button.
};

#endif /* WIDGETS_TIMETABLE_WIDGET_H */
