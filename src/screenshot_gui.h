/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file screenshot_gui.h GUI functions related to screenshots. */

#ifndef SCREENSHOT_GUI_H
#define SCREENSHOT_GUI_H

/* [ESTUDO - SEPARACAO ENTRE LOGICA DE CAPTURA E INTERFACE GRAFICA]
 * Este cabecalho atua como ponte minima entre a barra de ferramentas/motor de
 * captura (screenshot.cpp) e a janela grafica (screenshot_gui.cpp).
 * Arquitetura:
 * - ShowScreenshotWindow() abre a janela interativa de opcoes de captura.
 * - SetScreenshotWindowVisibility(bool hide) permite ao motor de screenshots
 *   ocultar temporariamente a propria janela de dialogo antes de copiar o
 *   framebuffer, mantendo toda a definicao de widgets e WindowDesc privada no
 *   arquivo .cpp (baixo acoplamento e compilacao rapida).
 */

void ShowScreenshotWindow();
void SetScreenshotWindowVisibility(bool hide);

#endif /* SCREENSHOT_GUI_H */
