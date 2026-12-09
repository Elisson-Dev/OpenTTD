/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file screenshot_widget.h Types related to the screenshot widgets. */

#ifndef WIDGETS_SCREENSHOT_WIDGET_H
#define WIDGETS_SCREENSHOT_WIDGET_H

/* [ESTUDO - CONTRATO MINIMALISTA DE ACOES DE CAPTURA DE TELA]
 * Define os seis botoes da janela ScreenshotWindow, que expoe diferentes
 * modos de exportacao visual do mapa e do viewport do OpenTTD.
 * - Enum tipado (C++11): `enum ScreenshotWindowWidgets : WidgetID` associa
 *   cada modo de captura (tela atual, zoom aproximado, zoom padrao, mapa
 *   inteiro, mapa de relevo/heightmap e minimapa) a um identificador inteiro.
 * - Baixo acoplamento (MVC / separacao UI-Nucleo): este header nao conhece
 *   formatos de arquivo (PNG, BMP, PCX) nem rotinas de renderizacao off-screen;
 *   ele atua como tabela de despacho simbolica entre os botoes da janela e
 *   as funcoes de captura implementadas em `screenshot.cpp`.
 */

/** Widgets of the #ScreenshotWindow class. */

enum ScreenshotWindowWidgets : WidgetID {
	WID_SC_TAKE,             ///< Button for taking a normal screenshot
	WID_SC_TAKE_ZOOMIN,      ///< Button for taking a zoomed in screenshot
	WID_SC_TAKE_DEFAULTZOOM, ///< Button for taking a screenshot at normal zoom
	WID_SC_TAKE_WORLD,       ///< Button for taking a screenshot of the whole world
	WID_SC_TAKE_HEIGHTMAP,   ///< Button for taking a heightmap "screenshot"
	WID_SC_TAKE_MINIMAP,     ///< Button for taking a minimap screenshot
};


#endif /* WIDGETS_SCREENSHOT_WIDGET_H */

