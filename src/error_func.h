/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file error_func.h Error reporting related functions. */

#ifndef ERROR_FUNC_H
#define ERROR_FUNC_H

#include "3rdparty/fmt/format.h"

/* [ESTUDO - RELATO DE ERROS FATAIS, fmt E __VA_OPT__ (C++20)]
 * Este cabeçalho separa erros causados pelo ambiente/usuário (`UserError`, ex.:
 * arquivos base ausentes) de bugs internos irrecuperáveis (`FatalError`),
 * ambos marcados com `[[noreturn]]` para sinalizar encerramento imediato.
 *
 * - `FMT_STRING(format_string)` + `fmt::format`: valida os especificadores de
 *   formato e os tipos dos argumentos em tempo de compilação, eliminando erros
 *   silenciosos e riscos de memória comuns nas macros variádicas de `printf`.
 * - `__VA_OPT__(,)` (C++20): recurso padrão do pré-processador que só emite a
 *   vírgula quando há argumentos extras em `...`, substituindo a antiga
 *   extensão não-portável `##__VA_ARGS__` do GCC/Clang.
 * - Funções internas `UserErrorI`/`FatalErrorI`: centralizam a lógica real de
 *   exibição e aborto recebendo `const std::string &`, evitando inflar o código
 *   gerado nos pontos de chamada.
 */

[[noreturn]] void UserErrorI(const std::string &str);

/**
 * Error handling for fatal non-user errors.
 * @param str the string to print.
 * @attention Function does not return.
 */
[[noreturn]] void FatalErrorI(const std::string &str);

#define UserError(format_string, ...) UserErrorI(fmt::format(FMT_STRING(format_string) __VA_OPT__(,) __VA_ARGS__))
#define FatalError(format_string, ...) FatalErrorI(fmt::format(FMT_STRING(format_string) __VA_OPT__(,) __VA_ARGS__))

#endif /* ERROR_FUNC_H */
