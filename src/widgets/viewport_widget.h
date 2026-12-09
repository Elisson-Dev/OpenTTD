/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file viewport_widget.h Types related to the viewport widgets. */

#ifndef WIDGETS_VIEWPORT_WIDGET_H
#define WIDGETS_VIEWPORT_WIDGET_H

/* [ESTUDO - CONTRATO DE WIDGETS DE VIEWPORT AUXILIAR]
 * Define o conjunto enxuto de identificadores da janela ExtraViewportWindow, que
 * oferece cameras secundarias independentes (efeito Picture-in-Picture) sobre o
 * mapa do jogo.
 *
 * Conceitos de C++ e Arquitetura:
 * - Especificacao explicita de tipo subjacente (`enum ... : WidgetID`, C++11):
 *   assegura compatibilidade direta de ABI e tipagem com o motor de janelas
 *   (window_gui.h) sem depender de macros ou constantes soltas.
 * - Desacoplamento de contrato: manter apenas o enum neste header leve evita que
 *   modulos interessados em referenciar os controles (zoom e sincronizacao
 *   bidirecional `MAIN_TO_VIEW` / `VIEW_TO_MAIN`) precisem incluir toda a logica
 *   de renderizacao e projeccao isometrica de viewport_gui.cpp.
 */

/** Widgets of the #ExtraViewportWindow class. */
enum ExtraViewportWidgets : WidgetID {
	WID_EV_CAPTION,      ///< Caption of window.
	WID_EV_VIEWPORT,     ///< The viewport.
	WID_EV_ZOOM_IN,      ///< Zoom in.
	WID_EV_ZOOM_OUT,     ///< Zoom out.
	WID_EV_MAIN_TO_VIEW, ///< Center the view of this viewport on the main view.
	WID_EV_VIEW_TO_MAIN, ///< Center the main view on the view of this viewport.
};

#endif /* WIDGETS_VIEWPORT_WIDGET_H */
