/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file highscore_widget.h Types related to the highscore widgets. */

#ifndef WIDGETS_HIGHSCORE_WIDGET_H
#define WIDGETS_HIGHSCORE_WIDGET_H

/* [ESTUDO - CONTRATO DE WIDGET UNICO E DESENHO CUSTOMIZADO]
 * Este cabeçalho é um exemplo minimalista de contrato na GUI do OpenTTD: o
 * `enum HighscoreWidgets : WidgetID` declara apenas `WID_H_BACKGROUND` e é
 * compartilhado por duas classes (`EndGameHighScoreBaseWindow` e
 * `HighScoreWindow`).
 *
 * Arquiteturalmente, em vez de instanciar dezenas de widgets de texto para
 * cada linha e coluna da tabela de recordes, a janela usa um único painel de
 * fundo sobre o qual `DrawWidget()` realiza desenho customizado (custom
 * painting). Essa estratégia reduz a árvore de widgets, simplifica o layout
 * e evita sobrecarga de memória em telas estáticas de apresentação.
 */

/** Widgets of the #EndGameHighScoreBaseWindow class and #HighScoreWindow class. */
enum HighscoreWidgets : WidgetID {
	WID_H_BACKGROUND, ///< Background of the window.
};

#endif /* WIDGETS_HIGHSCORE_WIDGET_H */
