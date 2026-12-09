/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file subsidy_widget.h Types related to the subsidy widgets. */

#ifndef WIDGETS_SUBSIDY_WIDGET_H
#define WIDGETS_SUBSIDY_WIDGET_H

/* [ESTUDO - PADRAO MINIMO PAINEL + SCROLLBAR EM LISTAS DO OPENTTD]
 * Contrato da janela SubsidyListWindow, que exibe ofertas de subsidios e
 * contratos ja concedidos no jogo.
 * - Arquitetura enxuta de lista desenhada sob demanda: apenas dois IDs sao
 *   necessarios (`WID_SUL_PANEL` e `WID_SUL_SCROLLBAR`), pois o motor de GUI
 *   do OpenTTD nao cria um widget filho por linha da lista; em vez disso, o
 *   painel calcula quantas linhas cabem na altura visivel e desenha apenas a
 *   janela de itens indicada pela barra de rolagem (virtualizacao leve).
 * - Convencao de prefixo em enum sem escopo: usa `WID_SUL_` em vez de
 *   `WID_SL_` para evitar conflito de nomes globais com `SaveLoadWidgets`.
 */

/** Widgets of the #SubsidyListWindow class. */
enum SubsidyListWidgets : WidgetID {
	/* Name starts with SU instead of S, because of collision with SaveLoadWidgets. */
	WID_SUL_PANEL,     ///< Main panel of window.
	WID_SUL_SCROLLBAR, ///< Scrollbar of panel.
};

#endif /* WIDGETS_SUBSIDY_WIDGET_H */
