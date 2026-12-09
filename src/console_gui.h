/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file console_gui.h GUI related functions in the console. */

#ifndef CONSOLE_GUI_H
#define CONSOLE_GUI_H

#include "window_type.h"

/* [ESTUDO - HEADER DE INTERFACE MINIMA PARA A GUI DO CONSOLE]
 * Este arquivo declara apenas os dois pontos de entrada externos da GUI do console:
 * redimensionar a janela quando a resolucao muda (`IConsoleResize`) e alternar sua
 * abertura/fechamento via atalho (`IConsoleSwitch`).
 *
 * Note que ele inclui somente `window_type.h` (que fornece a declaracao antecipada
 * de `Window`), sem arrastar `window_gui.h` nem a classe `IConsoleWindow` — mantendo
 * a definicao da janela encapsulada em `console_gui.cpp` e reduzindo recompilacoes.
 */

void IConsoleResize(Window *w);
void IConsoleSwitch();

#endif /* CONSOLE_GUI_H */
