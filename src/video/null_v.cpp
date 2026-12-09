/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file null_v.cpp The video driver that doesn't blit. */

#include "../stdafx.h"
#include "../gfx_func.h"
#include "../blitter/factory.hpp"
#include "../saveload/saveload_func.h"
#include "../window_func.h"
#include "null_v.h"

#include "../safeguards.h"

/* [ESTUDO - DRIVER DE VIDEO NULL (PADRAO NULL OBJECT PARA TESTES E BENCHMARKS)]
 * Implementa o driver de video "null", usado em testes automatizados, CI e
 * benchmarks de desempenho onde nao ha janela nem renderizacao grafica.
 * Arquitetura e conceitos de C++ presentes:
 * - Padrao Null Object: Stop, MakeDirty, ChangeResolution e ToggleFullscreen
 *   cumprem a interface de VideoDriver sem realizar trabalho grafico, e
 *   _screen.dst_ptr permanece nullptr enquanto BlitterFactory::SelectBlitter("null")
 *   desliga completamente o pipeline de blitting.
 * - Execucao deterministica: Start() le o parametro "ticks" via GetDriverParamInt()
 *   e MainLoop() avanca exatamente esse numero de ciclos (::GameLoop, ::InputLoop,
 *   ::UpdateWindows), encerrando com DoExitSave() se autosave_on_exit estiver ativo.
 * - Retorno std::optional<std::string_view> (std::nullopt = sucesso sem erro).
 */

/** Factory for the null video driver. */
static FVideoDriver_Null iFVideoDriver_Null;

std::optional<std::string_view> VideoDriver_Null::Start(const StringList &parm)
{
#ifdef _MSC_VER
	/* Disable the MSVC assertion message box. */
	_set_error_mode(_OUT_TO_STDERR);
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
#endif

	this->UpdateAutoResolution();

	this->ticks = GetDriverParamInt(parm, "ticks", 1000);
	_screen.width  = _screen.pitch = _cur_resolution.width;
	_screen.height = _cur_resolution.height;
	_screen.dst_ptr = nullptr;
	ScreenSizeChanged();

	/* Do not render, nor blit */
	Debug(Facility::Misc, Severity::Error, "Forcing blitter 'null'...");
	BlitterFactory::SelectBlitter("null");
	return std::nullopt;
}

void VideoDriver_Null::Stop() { }

void VideoDriver_Null::MakeDirty(int, int, int, int) {}

void VideoDriver_Null::MainLoop()
{
	uint i;

	for (i = 0; i < this->ticks; i++) {
		::GameLoop();
		::InputLoop();
		::UpdateWindows();
	}

	/* If requested, make a save just before exit. The normal exit-flow is
	 * not triggered from this driver, so we have to do this manually. */
	if (_settings_client.gui.autosave_on_exit) {
		DoExitSave();
	}
}

bool VideoDriver_Null::ChangeResolution(int, int) { return false; }

bool VideoDriver_Null::ToggleFullscreen(bool) { return false; }
