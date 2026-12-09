/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file saveload_error.hpp Functions/types related to errors from savegames. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: ATRIBUTO [[noreturn]] E EXCEÇÕES NO SAVELOAD]
 * Lembra que na Etapa 2 vimos que o OpenTTD evita exceções C++ na lógica normal de comandos?
 * O sistema de Save/Load é a EXCEÇÃO intencional a essa regra!
 * Ao ler um arquivo corrompido com centenas de funções aninhadas, checar `if (erro) return;` em cada
 * byte lido deixaria o código ilegível. Em vez disso, `SlError` e `SlErrorCorrupt` lançam uma exceção
 * capturada lá no topo em `SaveOrLoad()`, desenrolando a pilha inteira de uma vez (graças ao RAII!).
 *
 * - `[[noreturn]]`: atributo C++11 que promete ao compilador que a função NUNCA volta ao ponto de chamada
 *   (elimina falsos avisos de "função sem return" após chamar `SlErrorCorrupt`).
 * - `fmt::format_string<Args...>`: verifica em TEMPO DE COMPILAÇÃO se os `{}` combinam com os argumentos!
 */
#ifndef SAVELOAD_ERROR_HPP
#define SAVELOAD_ERROR_HPP

#include "../3rdparty/fmt/format.h"
#include "../strings_type.h"

[[noreturn]] void SlError(StringID string, const std::string &extra_msg = {});
[[noreturn]] void SlErrorCorrupt(const std::string &msg);

/**
 * Issue an SlErrorCorrupt with a format string.
 * @param format The formatting string to tell what to do with the remaining arguments.
 * @param fmt_args The arguments to be passed to fmt.
 * @tparam Args The types of the fmt arguments.
 * @note This function does never return as it throws an exception to
 *       break out of all the saveload code.
 */
template <typename ... Args>
[[noreturn]] inline void SlErrorCorruptFmt(const fmt::format_string<Args...> format, Args&&... fmt_args)
{
	SlErrorCorrupt(fmt::format(format, std::forward<Args>(fmt_args)...));
}

#endif /* SAVELOAD_ERROR_HPP */
