/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file settings_gui.h Functions for setting GUIs. */

#ifndef SETTING_GUI_H
#define SETTING_GUI_H

#include "gfx_type.h"
#include "dropdown_type.h"

/* [ESTUDO - COMPONENTES VISUAIS DE CONFIGURACAO E ENUM CLASS]
 * Este cabecalho expoe utilitarios compartilhados de desenho de botoes usados pelas
 * diversas janelas de configuracao (setas esquerda/direita, cima/baixo, dropdown e bool).
 *
 * Conceitos de C++ em destaque:
 * - `enum class DrawUpDownButtonState : uint8_t`: enumeracao fortemente tipada (C++11)
 *   com tipo subjacente explícito de 1 byte; evita conversoes implicitas para `int` e
 *   poluicao do escopo global.
 * - Macros de dimensao dinamica (`SETTING_BUTTON_WIDTH` e `SETTING_BUTTON_HEIGHT`):
 *   calculam o tamanho proporcional a barra de rolagem para respeitar o zoom da interface.
 * - Template `BuildSetDropDownList<T>`: declara uma fabrica generica para montar listas
 *   suspensas de BaseSets (graficos, sons e musicas) sem duplicar codigo.
 */

/** Width of setting buttons */
#define SETTING_BUTTON_WIDTH  ((int)NWidgetScrollbar::GetHorizontalDimension().width * 2)
/** Height of setting buttons */
#define SETTING_BUTTON_HEIGHT ((int)NWidgetScrollbar::GetHorizontalDimension().height)

/** State enumeration of #DrawUpDownButtons. */
enum class DrawUpDownButtonState : uint8_t {
	NoneLowered, ///< Neither of the buttons is lowered.
	UpLowered, ///< The up button is lowered.
	DownLowered, ///< The down button is lowered.
};

void DrawArrowButtons(int x, int y, Colours button_colour, uint8_t state, bool clickable_left, bool clickable_right);
void DrawUpDownButtons(int x, int y, Colours button_colour, DrawUpDownButtonState state, bool clickable_up, bool clickable_down);
void DrawDropDownButton(int x, int y, Colours button_colour, bool state, bool clickable);
void DrawBoolButton(int x, int y, Colours button_colour, Colours background, bool state, bool clickable);

template <class T>
DropDownList BuildSetDropDownList(int *selected_index);

/* Actually implemented in music_gui.cpp */
void ChangeMusicSet(int index);

#endif /* SETTING_GUI_H */

