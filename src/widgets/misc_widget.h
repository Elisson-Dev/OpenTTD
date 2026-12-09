/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file misc_widget.h Types related to the misc widgets. */

#ifndef WIDGETS_MISC_WIDGET_H
#define WIDGETS_MISC_WIDGET_H

/* [ESTUDO - DIALOGOS TRANSVERSAIS E REUTILIZACAO DE COMPONENTES DE UI]
 * Este cabeçalho reúne seis contratos de janelas utilitárias transversais
 * usadas em quase todos os módulos do OpenTTD: inspeção de terreno (`LandInfo`),
 * dicas flutuantes (`ToolTips`), créditos (`About`), entrada de texto genérica
 * (`QueryString`), confirmação binária (`Query`) e leitor de arquivos de texto
 * (`Textfile`).
 *
 * Todos utilizam `enum ... : WidgetID` com prefixos próprios (`WID_LI_`,
 * `WID_TT_`, `WID_A_`, `WID_QS_`, `WID_Q_`, `WID_TF_`) para coexistir no
 * escopo global sem colisões.
 *
 * Destaque arquitetural para os seletores de visibilidade (`WID_QS_DEFAULT_SEL`,
 * `WID_QS_MOVE_SEL` e `WID_TF_SEL_JUMPLIST`): permitem reutilizar o mesmo
 * diálogo parametrizado ocultando botões opcionais ou o sumário de navegação
 * (`WID_TF_JUMPLIST`) conforme o contexto de chamada.
 */

/** Widgets of the #LandInfoWindow class. */
enum LandInfoWidgets : WidgetID {
	WID_LI_LOCATION, ///< Scroll to location.
	WID_LI_BACKGROUND, ///< Background of the window.
};

/** Widgets of the #TooltipsWindow class. */
enum ToolTipsWidgets : WidgetID {
	WID_TT_BACKGROUND, ///< Background of the window.
};

/** Widgets of the #AboutWindow class. */
enum AboutWidgets : WidgetID {
	WID_A_SCROLLING_TEXT, ///< The actually scrolling text.
	WID_A_WEBSITE,        ///< URL of OpenTTD website.
	WID_A_COPYRIGHT,      ///< Copyright string
};

/** Widgets of the #QueryStringWindow class. */
enum QueryStringWidgets : WidgetID {
	WID_QS_CAPTION, ///< Caption of the window.
	WID_QS_TEXT,    ///< Text of the query.
	WID_QS_DEFAULT, ///< Default button.
	WID_QS_DEFAULT_SEL, ///< Container for default button, which can be hidden.
	WID_QS_CANCEL,  ///< Cancel button.
	WID_QS_OK,      ///< OK button.
	WID_QS_MOVE,    ///< Move button.
	WID_QS_MOVE_SEL, ///< Container for move button, which can be hidden.
};

/** Widgets of the #QueryWindow class. */
enum QueryWidgets : WidgetID {
	WID_Q_CAPTION, ///< Caption of the window.
	WID_Q_TEXT,    ///< Text of the query.
	WID_Q_NO,      ///< Yes button.
	WID_Q_YES,     ///< No button.
};

/** Widgets of the #TextfileWindow class. */
enum TextfileWidgets : WidgetID {
	WID_TF_CAPTION,      ///< The caption of the window.
	WID_TF_NAVBACK,      ///< Navigate back button.
	WID_TF_NAVFORWARD,   ///< Navigate forward button.
	WID_TF_WRAPTEXT,     ///< Whether or not to wrap the text.
	WID_TF_JUMPLIST,     ///< List to jump around the file.
	WID_TF_SEL_JUMPLIST, ///< Selection to display the jump list or not.
	WID_TF_BACKGROUND,   ///< Panel to draw the textfile on.
	WID_TF_VSCROLLBAR,   ///< Vertical scrollbar to scroll through the textfile up-and-down.
	WID_TF_HSCROLLBAR,   ///< Horizontal scrollbar to scroll through the textfile left-to-right.
};

#endif /* WIDGETS_MISC_WIDGET_H */
