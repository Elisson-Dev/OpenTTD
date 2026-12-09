/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file main_widget.h Types related to the main widgets. */

#ifndef WIDGETS_MAIN_WIDGET_H
#define WIDGETS_MAIN_WIDGET_H

/* [ESTUDO - ABSTRACAO UNIFORME NA JANELA RAIZ DO MAPA]
 * `MainWidgets` define o contrato de um único widget (`WID_M_VIEWPORT`) para
 * a `MainWindow`, que representa o viewport principal em tela cheia onde todo
 * o mundo do OpenTTD é renderizado e manipulado pelo jogador.
 *
 * Arquiteturalmente, esse arquivo ilustra um princípio elegante de design de
 * software: em vez de tratar a tela principal como um caso especial fora do
 * gerenciador de janelas, o OpenTTD a modela como uma `Window` comum cujo
 * contrato segue o mesmo padrão `enum ... : WidgetID`. Isso unifica o despacho
 * de eventos de mouse/teclado, redimensionamento e renderização de viewports.
 */

/** Widgets of the #MainWindow class. */
enum MainWidgets : WidgetID {
	WID_M_VIEWPORT, ///< Main window viewport.
};

#endif /* WIDGETS_MAIN_WIDGET_H */
