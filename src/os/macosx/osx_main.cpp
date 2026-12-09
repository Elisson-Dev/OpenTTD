/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file osx_main.cpp Main entry for Mac OS X. */

#include "../../stdafx.h"
#include "../../openttd.h"
#include "../../crashlog.h"
#include "../../core/random_func.hpp"
#include "../../string_func.h"

#include <time.h>
#include <signal.h>

#include "macos.h"

#include "../../safeguards.h"

/* [ESTUDO - PONTO DE ENTRADA MACOS, STRING_VIEW E C++20]
 * Este arquivo define a funcao main() especifica do macOS, preparando o ambiente
 * operacional antes de transferir o controle para o nucleo multiplataforma em
 * openttd_main().
 *
 * Pontos-chave de C++ e arquitetura:
 * - Argumentos sem copia (C++17/C++20): os argumentos argv sao higienizados in-place
 *   para UTF-8 valido e armazenados em std::vector<std::string_view> via emplace_back.
 *   O metodo starts_with("-psn") (C++20) detecta e descarta o parametro "-psn_..."
 *   (Process Serial Number) que o macOS injeta ao abrir um pacote .app pelo Finder.
 * - Ciclo de vida do processo: inicializa e libera o NSAutoreleasePool do Cocoa
 *   ao redor de openttd_main(), instala o CrashLog, semeia o PRNG e ignora SIGPIPE
 *   (SIG_IGN) para impedir que desconexoes de socket encerrem o jogo abruptamente.
 */

void CocoaSetupAutoreleasePool();
void CocoaReleaseAutoreleasePool();

int CDECL main(int argc, char *argv[])
{
	/* Make sure our arguments contain only valid UTF-8 characters. */
	std::vector<std::string_view> params;
	for (int i = 0; i < argc; ++i) {
		StrMakeValidInPlace(argv[i]);
		params.emplace_back(argv[i]);
	}

	CocoaSetupAutoreleasePool();
	/* This is passed if we are launched by double-clicking */
	if (params.size() >= 2 && params[1].starts_with("-psn")) {
		params.resize(1);
	}

	CrashLog::InitialiseCrashLog();

	SetRandomSeed(time(nullptr));

	signal(SIGPIPE, SIG_IGN);

	int ret = openttd_main(params);

	CocoaReleaseAutoreleasePool();

	return ret;
}
