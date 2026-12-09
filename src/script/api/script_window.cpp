/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_window.cpp Implementation of ScriptWindow. */

#include "../../stdafx.h"
#include "script_window.hpp"
#include "script_game.hpp"
#include "../../window_func.h"
#include "../../window_gui.h"

#include "../../safeguards.h"

/* [ESTUDO - MANIPULACAO LOCAL DE JANELAS GUI E PROTECAO DE WIDGETS]
 * Implementa ScriptWindow, permitindo que Game Scripts (como tutoriais)
 * consultem, fechem ou destaquem widgets da interface grafica do jogador.
 * - Barreira single-player: todos os metodos retornam imediatamente quando
 *   ScriptGame::IsMultiplayer() e verdadeiro, pois janelas e widgets existem
 *   apenas no cliente local e nao fazem parte do estado sincronizado em rede.
 * - Tratamento de sentinelas e Clamp: suporta curingas como NUMBER_ALL,
 *   WIDGET_ALL e TC_INVALID e usa Clamp<SQInteger> (INT32_MAX / UINT8_MAX)
 *   para conter inteiros vindos do Squirrel antes de converter para o motor.
 * - Consulta tipada de widgets: Highlight usa assert(w != nullptr) apos
 *   garantir IsOpen e obtem o widget com o metodo template GetWidget<NWidgetBase>
 *   antes de aplicar destaque visual (SetWidgetHighlight) ou desativa-lo.
 */
/* static */ void ScriptWindow::Close(WindowClass window, SQInteger number)
{
	if (ScriptGame::IsMultiplayer()) return;

	if (number == NUMBER_ALL) {
		CloseWindowByClass((::WindowClass)window);
		return;
	}

	number = Clamp<SQInteger>(number, 0, INT32_MAX);

	CloseWindowById((::WindowClass)window, number);
}

/* static */ bool ScriptWindow::IsOpen(WindowClass window, SQInteger number)
{
	if (ScriptGame::IsMultiplayer()) return false;

	if (number == NUMBER_ALL) {
		return (FindWindowByClass((::WindowClass)window) != nullptr);
	}

	number = Clamp<SQInteger>(number, 0, INT32_MAX);

	return FindWindowById((::WindowClass)window, number) != nullptr;
}

/* static */ void ScriptWindow::Highlight(WindowClass window, SQInteger number, SQInteger widget, TextColour colour)
{
	if (ScriptGame::IsMultiplayer()) return;
	if (number == NUMBER_ALL) return;
	if (!IsOpen(window, number)) return;
	if (colour != TC_INVALID && (::TextColour)colour >= ::TextColour::End) return;

	number = Clamp<SQInteger>(number, 0, INT32_MAX);

	Window *w = FindWindowById((::WindowClass)window, number);
	assert(w != nullptr);

	if (widget == WIDGET_ALL) {
		if (colour != TC_INVALID) return;
		w->DisableAllWidgetHighlight();
		return;
	}

	widget = Clamp<SQInteger>(widget, 0, UINT8_MAX);

	const NWidgetBase *wid = w->GetWidget<NWidgetBase>(widget);
	if (wid == nullptr) return;
	w->SetWidgetHighlight(widget, (::TextColour)colour);
}
