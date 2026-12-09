/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cheat_widget.h Types related to the cheat widgets. */

#ifndef WIDGETS_CHEAT_WIDGET_H
#define WIDGETS_CHEAT_WIDGET_H

/* [ESTUDO - PAINEL DESENHADO PROCEDURALMENTE VS. ARVORE DE WIDGETS]
 * CheatWidgets declara apenas tres regioes macro para #CheatWindow: aviso no
 * topo (WID_C_NOTE), painel de cheats (WID_C_PANEL) e painel de opcoes sandbox
 * (WID_C_SETTINGS).
 * Esse design mostra um compromisso arquitetural classico em interfaces graficas:
 * em vez de criar um WidgetID para cada linha de trapaca, o painel WID_C_PANEL
 * delega desenho (DrawWidget) e deteccao de cliques (OnClick) a um laco orientado
 * por dados sobre a tabela de cheats, reduzindo boilerplate quando todos os itens
 * compartilham o mesmo comportamento visual e de interacao.
 */

/** Widgets of the #CheatWindow class. */
enum CheatWidgets : WidgetID {
	WID_C_NOTE,  ///< Note on top of panel for use of cheat.
	WID_C_PANEL, ///< Panel where all cheats are shown in.
	WID_C_SETTINGS, ///< Panel where sandbox settings are shown.
};

#endif /* WIDGETS_CHEAT_WIDGET_H */
