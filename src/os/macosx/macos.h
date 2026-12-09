/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file macos.h Functions related to MacOS support. */

#ifndef MACOS_H
#define MACOS_H

/* [ESTUDO - FACHADA MACOS, UNIQUE_PTR COM DELETER CUSTOMIZADO E TYPE TRAITS]
 * Este cabecalho define a camada de portabilidade para utilitarios especificos do
 * macOS (dialogos nativos, versao do SO, fontes, nome de threads e memoria RAM),
 * isolando chamadas Cocoa/CoreFoundation do restante do codigo C++ do OpenTTD.
 *
 * Pontos-chave de C++ e arquitetura:
 * - C++ moderno nas interfaces: std::string_view evita alocacoes temporarias em
 *   ShowMacDialog(), e std::tuple<int, int, int> retorna major/minor/patch de
 *   GetMacOSVersion() sem precisar de parametros de saida por ponteiro.
 * - Smart pointer para APIs C (RAII sem overhead): CFDeleter<T> e um functor
 *   customizado cujo operator() invoca ::CFRelease(p).
 * - Template alias + type traits: como tipos CF*Ref da Apple ja sao typedefs de
 *   ponteiro, CFAutoRelease<T> usa std::remove_pointer<T>::type para extrair o
 *   tipo apontado e parametrizar std::unique_ptr corretamente.
 */

void ShowMacDialog(std::string_view title, std::string_view message, std::string_view button_label);

std::tuple<int, int, int> GetMacOSVersion();

bool IsMonospaceFont(CFStringRef name);

void MacOSSetThreadName(const std::string &name);

uint64_t MacOSGetPhysicalMemory();


/** Deleter that calls CFRelease rather than deleting the pointer. */
template <typename T> struct CFDeleter {
	void operator()(T *p)
	{
		if (p) ::CFRelease(p);
	}
};

/** Specialisation of std::unique_ptr for CoreFoundation objects. */
template <typename T>
using CFAutoRelease = std::unique_ptr<typename std::remove_pointer<T>::type, CFDeleter<typename std::remove_pointer<T>::type>>;

#endif /* MACOS_H */
