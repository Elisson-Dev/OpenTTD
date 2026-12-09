/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file survey_unix.cpp Unix implementation of OS-specific survey information. */

#include "../../stdafx.h"
#include "../../survey.h"

#include <sys/utsname.h>
#include <thread>
#include <unistd.h>

#include "../../safeguards.h"

/* [ESTUDO - TELEMETRIA DE SISTEMA UNIX/POSIX (UNAME, SYSCONF) E JSON]
 * Este arquivo implementa SurveyOS() para sistemas Unix/Linux, preenchendo um
 * objeto nlohmann::json com dados tecnicos do ambiente de execucao para o sistema
 * opcional de survey e relatorios de diagnostico do OpenTTD.
 *
 * Pontos-chave de POSIX, C++ e portabilidade:
 * - Identificacao portavel do kernel: uname(&name) (POSIX <sys/utsname.h>) extrai
 *   sysname, release, machine e version com fallback seguro para "Unix" em erro.
 * - Consulta de memoria fisica sem dependencia de Linux: sysconf(_SC_PHYS_PAGES)
 *   multiplicado por sysconf(_SC_PAGE_SIZE) calcula a RAM total de forma portavel
 *   entre distribuicoes Linux e derivados Unix, sem precisar ler /proc/meminfo.
 * - Concorrencia padrao C++: std::thread::hardware_concurrency() reporta o numero
 *   de nucleos logicos disponiveis usando a biblioteca padrao multiplataforma.
 */

void SurveyOS(nlohmann::json &json)
{
	struct utsname name;
	if (uname(&name) < 0) {
		json["os"] = "Unix";
		return;
	}

	json["os"] = name.sysname;
	json["release"] = name.release;
	json["machine"] = name.machine;
	json["version"] = name.version;

	long pages = sysconf(_SC_PHYS_PAGES);
	long page_size = sysconf(_SC_PAGE_SIZE);
	json["memory"] = SurveyMemoryToText(pages * page_size);
	json["hardware_concurrency"] = std::thread::hardware_concurrency();
}
