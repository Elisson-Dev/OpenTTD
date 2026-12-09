/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai_gui.hpp %Window for configuring the AIs. */

/* [ESTUDO - CABECALHO MINIMALISTA E ENCAPSULAMENTO DE MODULO EM C++]
 * Este cabeçalho expõe apenas a função de entrada `ShowAIConfigWindow()`, ocultando
 * completamente a estrutura `AIConfigWindow`, o `WindowDesc` e a árvore de widgets
 * dentro de `ai_gui.cpp`.
 * - Baixo acoplamento e compilação rápida: arquivos que apenas abrem a janela de IA
 *   não precisam incluir cabeçalhos pesados de widgets, strings ou `AIConfig`.
 * - Include guards (`#ifndef AI_GUI_HPP` / `#define AI_GUI_HPP`): impedem redefinição
 *   caso o cabeçalho seja incluído múltiplas vezes na mesma unidade de tradução.
 */

#ifndef AI_GUI_HPP
#define AI_GUI_HPP

void ShowAIConfigWindow();

#endif /* AI_GUI_HPP */
