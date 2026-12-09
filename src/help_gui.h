/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file help_gui.h GUI to access manuals and related. */

#ifndef HELP_GUI_H
#define HELP_GUI_H

/* [ESTUDO - CABECALHO ZERO-DEPENDENCIA E ENCAPSULAMENTO TOTAL]
 * Exemplo extremo de baixo acoplamento em C++: este cabecalho nao precisa de
 * nenhum #include adicional e expoe apenas uma unica funcao livre
 * (ShowHelpWindow). Toda a implementacao das janelas HelpWindow e
 * GameManualTextfileWindow, listas de arquivos de documentacao e URLs fica
 * encapsulada em help_gui.cpp, acelerando compilacao e facilitando manutencao.
 */

void ShowHelpWindow();

#endif /* HELP_GUI_H */
