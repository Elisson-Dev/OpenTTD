/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cheat_func.h Functions related to cheating. */

#ifndef CHEAT_FUNC_H
#define CHEAT_FUNC_H

/* [ESTUDO - CONVENCÃO *_func.h E MINIMIZACAO DE ACOPLAMENTO]
 * No OpenTTD, headers com sufixo `_func.h` declaram apenas a interface funcional
 * publica minima de um subsistema, separando-a de tipos (`_type.h`) e detalhes
 * internos de GUI (`_gui.cpp`).
 *
 * Ao expor apenas o prototipo `void ShowCheatWindow();` protegido pelo include guard
 * (`#ifndef`/`#define`), qualquer modulo (como atalhos de teclado ou menus) pode abrir
 * a janela de cheats sem incluir headers pesados de widgets ou janelas — reduzindo
 * drasticamente o acoplamento e o tempo de compilacao incremental.
 */

void ShowCheatWindow();


#endif /* CHEAT_FUNC_H */
