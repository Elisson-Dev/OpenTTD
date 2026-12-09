/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file library_loader_unix.cpp Implementation of the LibraryLoader for Linux and MacOS. */

#include "../../stdafx.h"

#include <dlfcn.h>

#include "../../library_loader.h"

#include "../../safeguards.h"

/* [ESTUDO - CARREGAMENTO DINAMICO POSIX (DLFCN) E PORTABILIDADE EMSCRIPTEN]
 * Este arquivo implementa os metodos dependentes de plataforma de LibraryLoader
 * para sistemas Unix (Linux e macOS), permitindo carregar bibliotecas compartilhadas
 * (.so/.dylib) e resolver simbolos em tempo de execucao via <dlfcn.h>.
 *
 * Pontos-chave de C/C++ e arquitetura:
 * - API POSIX dlopen/dlsym/dlclose: OpenLibrary() usa RTLD_NOW (resolve todas as
 *   dependencias imediatamente, falhando cedo) combinado com RTLD_LOCAL (impede que
 *   simbolos da biblioteca carregada vazem para o espaco global do processo).
 * - Tratamento de erros: falhas em dlopen() ou dlsym() registram a mensagem de
 *   dlerror() em this->error, escondendo detalhes POSIX da classe LibraryLoader.
 * - Adaptacao a WebAssembly (#if defined(__EMSCRIPTEN__)): fornece stubs seguros
 *   que reportam erro claro sem tentar invocar carregamento dinamico indisponivel.
 */

/* Emscripten cannot dynamically load other files. */
#if defined(__EMSCRIPTEN__)

void *LibraryLoader::OpenLibrary(const std::string &)
{
	this->error = "Dynamic loading is not supported on this platform.";
	return nullptr;
}

void LibraryLoader::CloseLibrary()
{
}

void *LibraryLoader::GetSymbol(const std::string &)
{
	this->error = "Dynamic loading is not supported on this platform.";
	return nullptr;
}

#else

void *LibraryLoader::OpenLibrary(const std::string &filename)
{
	void *h = dlopen(filename.c_str(), RTLD_NOW | RTLD_LOCAL);
	if (h == nullptr) {
		this->error = dlerror();
	}

	return h;
}

void LibraryLoader::CloseLibrary()
{
	dlclose(this->handle);
}

void *LibraryLoader::GetSymbol(const std::string &symbol_name)
{
	void *p = dlsym(this->handle, symbol_name.c_str());
	if (p == nullptr) {
		this->error = dlerror();
	}

	return p;
}

#endif /* __EMSCRIPTEN__ */
