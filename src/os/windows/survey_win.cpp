/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file survey_win.cpp Windows implementation of OS-specific survey information. */

#include "../../stdafx.h"

#include "../../3rdparty/fmt/format.h"
#include "../../survey.h"

#include <thread>
#include <windows.h>

#include "../../safeguards.h"

/* [ESTUDO - TELEMETRIA DE SISTEMA NO WINDOWS E IDIOMA DE STRUCTS WIN32]
 * Implementa SurveyOS() para coletar dados anonimizados do ambiente Windows (versao
 * do SO, RAM fisica e nucleos logicos) no objeto nlohmann::json do sistema de pesquisa.
 * - Idioma de versionamento da API C Win32: structs como _OSVERSIONINFOA e
 *   MEMORYSTATUSEX exigem preencher dwOSVersionInfoSize/dwLength com sizeof(...) antes
 *   da chamada para manter compatibilidade binaria entre versoes do Windows.
 * - C++ moderno + bibliotecas: combina chamadas nativas (GetVersionExA,
 *   GlobalMemoryStatusEx) com std::thread::hardware_concurrency() (portavel na STL) e
 *   fmt::format para formatacao segura de strings em tempo de execucao.
 */

void SurveyOS(nlohmann::json &json)
{
	_OSVERSIONINFOA os;
	os.dwOSVersionInfoSize = sizeof(os);
	GetVersionExA(&os);

	json["os"] = "Windows";
	json["release"] = fmt::format("{}.{}.{} ({})", os.dwMajorVersion, os.dwMinorVersion, os.dwBuildNumber, os.szCSDVersion);

	MEMORYSTATUSEX status;
	status.dwLength = sizeof(status);
	GlobalMemoryStatusEx(&status);

	json["memory"] = SurveyMemoryToText(status.ullTotalPhys);
	json["hardware_concurrency"] = std::thread::hardware_concurrency();
}
