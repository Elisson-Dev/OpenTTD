/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file help_widget.h Types related to the help window widgets. */

#ifndef WIDGETS_HELP_WIDGET_H
#define WIDGETS_HELP_WIDGET_H

/* [ESTUDO - ENUMERADORES DENSOS E DESPACHO DE ACOES NA JANELA DE AJUDA]
 * `HelpWindowWidgets` define o contrato puramente declarativo da janela de
 * ajuda (`HelpWindow`), mapeando cada botão de documentação local (README,
 * changelog, bugs conhecidos, licença e fontes) e links externos (site, wiki,
 * bugtracker e comunidade) para um `WidgetID` único.
 *
 * Em C++, enumeradores sequenciais e densos (0, 1, 2, ..., N) com tipo base
 * fixo (`: WidgetID`) favorecem o otimizador do compilador: instruções `switch`
 * no handler `OnClick(Point, WidgetID)` podem ser compiladas como tabelas de
 * salto (jump tables) com despacho em tempo constante O(1), mantendo o código
 * de eventos legível e livre de literais numéricos mágicos.
 */

/** Widgets of the #HelpWindow class. */
enum HelpWindowWidgets : WidgetID {
	WID_HW_README,
	WID_HW_CHANGELOG,
	WID_HW_KNOWN_BUGS,
	WID_HW_LICENSE,
	WID_HW_FONTS,
	WID_HW_WEBSITE,
	WID_HW_WIKI,
	WID_HW_BUGTRACKER,
	WID_HW_COMMUNITY,
};

#endif /* WIDGETS_HELP_WIDGET_H */
