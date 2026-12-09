/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file screenshot_gui.cpp GUI functions related to screenshots. */

#include "stdafx.h"
#include "window_func.h"
#include "window_gui.h"
#include "screenshot.h"
#include "gfx_func.h"

#include "widgets/screenshot_widget.h"

#include "table/strings.h"

#include "safeguards.h"

/* [ESTUDO - JANELA DE WIDGETS ANINHADOS, RTTI E OCULTACAO TEMPORARIA]
 * Este arquivo implementa a janela de menu para acionar os diferentes modos
 * de captura de tela, seguindo a arquitetura declarativa de GUI do OpenTTD.
 * Conceitos de C++ em destaque:
 * - Arvore declarativa em tempo de compilacao ("static constexpr
 *   std::initializer_list<NWidgetPart>"): descreve o layout hierarquico de
 *   botoes (NWID_HORIZONTAL/NWID_VERTICAL) consumido por WindowDesc.
 * - Polimorfismo com "override" e atributo C++17 "[[maybe_unused]]" nos
 *   parametros nao utilizados de OnClick(), mantendo compilacao limpa com -Wall.
 * - "dynamic_cast<ScreenshotWindow *>(FindWindowById(...))": downcast seguro
 *   em tempo de execucao que retorna nullptr se a janela nao estiver aberta.
 * - Truque de ocultacao sem destruir a janela: SetScreenshotWindowVisibility()
 *   desloca "scw->left" para fora da tela (+2 * _screen.width) durante a
 *   captura e restaura a posicao ao terminar, evitando que a GUI apareca na foto.
 */

struct ScreenshotWindow : Window {
	ScreenshotWindow(WindowDesc &desc) : Window(desc)
	{
		this->CreateNestedTree();
		this->FinishInitNested();
	}

	void OnPaint() override
	{
		this->DrawWidgets();
	}

	void OnClick([[maybe_unused]] Point pt, WidgetID widget, [[maybe_unused]] int click_count) override
	{
		ScreenshotType st;
		switch (widget) {
			default: return;
			case WID_SC_TAKE:             st = SC_VIEWPORT;    break;
			case WID_SC_TAKE_ZOOMIN:      st = SC_ZOOMEDIN;    break;
			case WID_SC_TAKE_DEFAULTZOOM: st = SC_DEFAULTZOOM; break;
			case WID_SC_TAKE_WORLD:       st = SC_WORLD;       break;
			case WID_SC_TAKE_HEIGHTMAP:   st = SC_HEIGHTMAP;   break;
			case WID_SC_TAKE_MINIMAP:     st = SC_MINIMAP;     break;
		}
		MakeScreenshotWithConfirm(st);
	}
};

static constexpr std::initializer_list<NWidgetPart> _nested_screenshot = {
	NWidget(NWID_HORIZONTAL),
		NWidget(WWT_CLOSEBOX, Colours::Grey),
		NWidget(WWT_CAPTION, Colours::Grey), SetStringTip(STR_SCREENSHOT_CAPTION),
		NWidget(WWT_SHADEBOX, Colours::Grey),
		NWidget(WWT_STICKYBOX, Colours::Grey),
	EndContainer(),
	NWidget(NWID_VERTICAL, NWidContainerFlag::EqualSize),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_SCREENSHOT), SetMinimalTextLines(2, 0),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE_ZOOMIN), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_ZOOMIN_SCREENSHOT), SetMinimalTextLines(2, 0),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE_DEFAULTZOOM), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_DEFAULTZOOM_SCREENSHOT), SetMinimalTextLines(2, 0),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE_WORLD), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_WORLD_SCREENSHOT), SetMinimalTextLines(2, 0),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE_HEIGHTMAP), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_HEIGHTMAP_SCREENSHOT), SetMinimalTextLines(2, 0),
		NWidget(WWT_PUSHTXTBTN, Colours::Grey, WID_SC_TAKE_MINIMAP), SetFill(1, 1), SetStringTip(STR_SCREENSHOT_MINIMAP_SCREENSHOT), SetMinimalTextLines(2, 0),
	EndContainer(),
};

/** Window definition for the screenshot window. */
static WindowDesc _screenshot_window_desc(
	WindowPosition::Automatic, "take_a_screenshot", 200, 100,
	WindowClass::Screenshot, WindowClass::None,
	{},
	_nested_screenshot
);

void ShowScreenshotWindow()
{
	CloseWindowById(WindowClass::Screenshot, 0);
	new ScreenshotWindow(_screenshot_window_desc);
}

/**
 * Set the visibility of the screenshot window when taking a screenshot.
 * @param hide Are we hiding the window or showing it again after the screenshot is taken?
 */
void SetScreenshotWindowVisibility(bool hide)
{
	ScreenshotWindow *scw = dynamic_cast<ScreenshotWindow *>(FindWindowById(WindowClass::Screenshot, 0));

	if (scw == nullptr) return;

	if (hide) {
		/* Set dirty the screen area where the window is covering (not the window itself), then move window off screen. */
		scw->SetDirty();
		scw->left += 2 * _screen.width;
	} else {
		/* Return window to original position. */
		scw->left -= 2 * _screen.width;
		scw->SetDirty();
	}
}
