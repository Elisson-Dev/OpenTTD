/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file intro_widget.h Types related to the intro widgets. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Convenção do OpenTTD: cada janela define os IDs dos seus botões/painéis em um arquivo
 * `src/widgets/*_widget.h`. Cada constante (`WID_SGI_*`) conecta três lugares em `intro_gui.cpp`:
 * 1. A árvore de layout (`_nested_select_game_widgets`) onde o botão é criado.
 * 2. Os eventos (`OnClick`, `DrawWidget`, `OnInit`, `OnResize`) que identificam qual widget foi clicado.
 * 3. `this->GetWidget<...>(WID_SGI_...)` para ler ou alterar o widget em tempo de execução.
 */
#ifndef WIDGETS_INTRO_WIDGET_H
#define WIDGETS_INTRO_WIDGET_H

/** Widgets of the #SelectGameWindow class. */
enum SelectGameIntroWidgets : WidgetID {
	WID_SGI_GENERATE_GAME,         ///< Generate game button.
	WID_SGI_LOAD_GAME,             ///< Load game button.
	WID_SGI_PLAY_SCENARIO,         ///< Play scenario button.
	WID_SGI_PLAY_HEIGHTMAP,        ///< Play heightmap button.
	WID_SGI_EDIT_SCENARIO,         ///< Edit scenario button.
	WID_SGI_PLAY_NETWORK,          ///< Play network button.
	WID_SGI_BASESET_SELECTION,     ///< Baseset selection.
	WID_SGI_BASESET,               ///< Baseset errors.
	WID_SGI_TRANSLATION_SELECTION, ///< Translation selection.
	WID_SGI_TRANSLATION,           ///< Translation errors.
	WID_SGI_OPTIONS,               ///< Options button.
	WID_SGI_HIGHSCORE,             ///< Highscore button.
	WID_SGI_HELP,                  ///< Help and manuals button.
	WID_SGI_CONTENT_DOWNLOAD,      ///< Content Download button.
	WID_SGI_EXIT,                  ///< Exit button.
};

#endif /* WIDGETS_INTRO_WIDGET_H */
