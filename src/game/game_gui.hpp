/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file game_gui.hpp %Window for configuring GS. */

/* [ESTUDO - INTERFACE MINIMA DE CABECALHO PARA JANELAS DE UI]
 * Seguindo o mesmo padrão de encapsulamento de `ai_gui.hpp`, este cabeçalho publica
 * apenas a função livre `ShowGSConfigWindow()`, mantendo `GSConfigWindow`, sua árvore
 * de widgets e o `WindowDesc` totalmente privados dentro de `game_gui.cpp`.
 * - Vantagem arquitetural: módulos que abrem a tela de configuração de GameScript
 *   dependem apenas desta assinatura, reduzindo recompilações em cascata e evitando
 *   vazar detalhes internos de UI.
 */

#ifndef GAME_GUI_HPP
#define GAME_GUI_HPP

void ShowGSConfigWindow();

#endif /* GAME_GUI_HPP */
