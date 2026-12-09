/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file survey_osx.cpp OSX implementation of OS-specific survey information. */

#include "../../stdafx.h"

#include "../../3rdparty/fmt/format.h"
#include "../../survey.h"
#include "macos.h"

#include <mach-o/arch.h>
#include <thread>

#include "../../safeguards.h"

/* [ESTUDO - TELEMETRIA DE SISTEMA (SURVEY), STRUCTURED BINDINGS E JSON]
 * Este arquivo implementa SurveyOS() para o macOS, coletando dados tecnicos
 * anonimos do ambiente (versao do SO, arquitetura, RAM e nucleos de CPU) quando
 * o usuario opta por enviar relatorios de survey ou crash logs.
 *
 * Pontos-chave de C++17 e arquitetura:
 * - Structured bindings (C++17): "auto [ver_major, ver_minor, ver_patch] = GetMacOSVersion();"
 *   desempacota a std::tuple<int, int, int> em variaveis nomeadas de forma limpa.
 * - APIs nativas e biblioteca padrao: NXGetLocalArchInfo() identifica a arquitetura
 *   Mach-O (arm64/x86_64), macros do SDK registram min_ver/max_ver suportados, e
 *   std::thread::hardware_concurrency() reporta a contagem de threads de hardware.
 * - Serializacao declarativa: os campos sao escritos diretamente em nlohmann::json
 *   usando fmt::format() para formatacao segura de tipos.
 */

void SurveyOS(nlohmann::json &json)
{
	auto [ver_major, ver_minor, ver_patch] = GetMacOSVersion();

	const NXArchInfo *arch = NXGetLocalArchInfo();

	json["os"] = "MacOS";
	json["release"] = fmt::format("{}.{}.{}", ver_major, ver_minor, ver_patch);
	json["machine"] = arch != nullptr ? arch->description : "unknown";
	json["min_ver"] = MAC_OS_X_VERSION_MIN_REQUIRED;
	json["max_ver"] = MAC_OS_X_VERSION_MAX_ALLOWED;

	json["memory"] = SurveyMemoryToText(MacOSGetPhysicalMemory());
	json["hardware_concurrency"] = std::thread::hardware_concurrency();
}
