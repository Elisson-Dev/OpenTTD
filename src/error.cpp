/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file error.cpp Reporting of errors. */

#include "stdafx.h"
#include "error_func.h"
#include "safeguards.h"

/* [ESTUDO - ASSERÇÕES EM C++20: [[noreturn]], std::source_location E string_view]
 * Este arquivo implementa os pontos centrais de falha fatal para invariantes
 * quebradas (`NOT_REACHED` e `AssertFailedError`), usando recursos modernos
 * de C++17/C++20 no lugar das antigas macros de pré-processador.
 *
 * - `[[noreturn]]` (C++11): atributo padrão que garante ao compilador que a
 *   função nunca retorna ao chamador, eliminando avisos de controle sem retorno
 *   após ramos impossíveis (ex.: `default: NOT_REACHED();`) e permitindo
 *   otimizações de fluxo.
 * - `std::source_location` (C++20): substitui `__FILE__` e `__LINE__` por um
 *   objeto fortemente tipado preenchido automaticamente no ponto de chamada
 *   (via argumento padrão em `error_func.h`), fornecendo `.file_name()` e `.line()`.
 * - `std::string_view` (C++17): referencia o texto da expressão de asserção
 *   sem cópia nem alocação na heap antes de formatar a mensagem via `FatalError`.
 */

[[noreturn]] void NOT_REACHED(const std::source_location location)
{
	FatalError("NOT_REACHED triggered at line {} of {}", location.line(), location.file_name());
}

[[noreturn]] void AssertFailedError(std::string_view expression, const std::source_location location)
{
	FatalError("Assertion failed at line {} of {}: {}", location.line(), location.file_name(), expression);
}
