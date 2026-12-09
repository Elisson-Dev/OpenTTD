/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file statusbar_gui.h Functions, definitions and such used only by the GUI. */

#ifndef STATUSBAR_GUI_H
#define STATUSBAR_GUI_H

/* [ESTUDO - CONTRATO DE INVALIDAÇÃO DA BARRA DE STATUS]
 * Este cabeçalho expõe a interface pública mínima da barra de status inferior,
 * aplicando o princípio de baixo acoplamento: módulos como saveload e sistema de
 * notícias não precisam conhecer a classe `StatusBarWindow` nem incluir seus
 * widgets internos para atualizar a tela.
 * Recursos de C++ e arquitetura em destaque:
 * 1. `enum StatusBarInvalidate : uint8_t`: fixa o tamanho subjacente em 1 byte e
 *    define os códigos de evento (`SBI_*`) passados a `InvalidateWindowData` para
 *    sinalizar início/fim de salvamento, início do ticker ou remoção de notícia.
 * 2. Sentinela `SBI_END`: convenção usada no OpenTTD para delimitar o intervalo
 *    válido de valores do enumerador em verificações e asserções.
 */

/** What of the statusbar must be invalidated? */
enum StatusBarInvalidate : uint8_t {
	SBI_SAVELOAD_START,  ///< started saving
	SBI_SAVELOAD_FINISH, ///< finished saving
	SBI_SHOW_TICKER,     ///< start scrolling news
	SBI_SHOW_REMINDER,   ///< show a reminder (dot on the right side of the statusbar)
	SBI_NEWS_DELETED,    ///< abort current news display (active news were deleted)
	SBI_END
};

bool IsNewsTickerShown();
void ShowStatusBar();

#endif /* STATUSBAR_GUI_H */
