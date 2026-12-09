/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file http_none.cpp Emscripten-based implementation for HTTP requests. */

#include "../../stdafx.h"

#include "http.h"

#include "../../safeguards.h"

/* [ESTUDO - BACKEND NULO (NULL OBJECT / STUB) E SELEÇÃO EM TEMPO DE LINK]
 * Implementação stub da interface `NetworkHTTPSocketHandler` compilada quando o sistema de
 * build não dispõe de nenhum backend HTTP real (como libcurl, WinHTTP ou NSURLSession).
 * - Polimorfismo em tempo de ligação (Link-time): fornece as mesmas definições de símbolos
 *   declaradas em `http.h`, permitindo que todo o restante do jogo chame a API HTTP sem
 *   espalhar diretivas `#ifdef` pelo código.
 * - Falha limpa (Fail-fast): `Connect()` notifica imediatamente `callback->OnFailure()` para
 *   que o chamador (ex.: BaNaNaS ou pesquisa) trate a indisponibilidade de forma graciosa,
 *   omitindo nomes de parâmetros não utilizados para manter compilação limpa sem avisos.
 */

/* static */ void NetworkHTTPSocketHandler::Connect(std::string_view, HTTPCallback *callback, std::string&&)
{
	/* No valid HTTP backend was compiled in, so we fail all HTTP requests. */
	callback->OnFailure();
}

/* static */ void NetworkHTTPSocketHandler::HTTPReceive()
{
}

void NetworkHTTPInitialize()
{
}

void NetworkHTTPUninitialize()
{
}
