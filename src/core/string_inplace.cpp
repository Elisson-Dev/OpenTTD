/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file string_inplace.cpp Inplace-replacement of textual and binary data. */

#include "../stdafx.h"
#include "string_inplace.hpp"
#include "../safeguards.h"

/* [ESTUDO - [[nodiscard]], noexcept E GARANTIA DE LIMITES EM ESCRITA IN-PLACE]
 * `InPlaceBuilder` especializa `BaseStringBuilder` para gravar bytes no mesmo
 * buffer que um `StringConsumer` esta lendo simultaneamente.
 *
 * Recursos de C++ moderno nos metodos de consulta e escrita:
 * - `[[nodiscard]]` (C++17): emite aviso do compilador se quem chamar
 *   `AnyBytesUnused()` ou `GetBytesUnused()` ignorar o valor retornado.
 * - `const noexcept`: promete que o metodo nao altera o objeto nem lanca excecoes,
 *   permitindo otimizacoes melhores pelo compilador.
 * - `PutBuffer(std::span<const char> str)`: verifica a invariante critica
 *   `str.size() <= unused` (abortando com `NOT_REACHED()` em caso de bug logico)
 *   antes de copiar via `std::ranges::copy` (C++20) diretamente para o offset
 *   `this->dest.data() + this->position`.
 */

/**
 * Check whether any unused bytes are left between the Builder and Consumer position.
 * @return \c true iff the number of bytes read from the consumer is bigger than the number of bytes written to this builder.
 */
[[nodiscard]] bool InPlaceBuilder::AnyBytesUnused() const noexcept
{
	return this->consumer.GetBytesRead() > this->position;
}

/**
 * Get number of unused bytes left between the Builder and Consumer position.
 * @return The difference between the number of bytes read from the consumer and bytes written to this builder.
 */
[[nodiscard]] InPlaceBuilder::size_type InPlaceBuilder::GetBytesUnused() const noexcept
{
	return this->consumer.GetBytesRead() - this->position;
}

/**
 * Append buffer.
 * @param str The string to add to the buffer.
 */
void InPlaceBuilder::PutBuffer(std::span<const char> str)
{
	auto unused = this->GetBytesUnused();
	if (str.size() > unused) NOT_REACHED();
	std::ranges::copy(str, this->dest.data() + this->position);
	this->position += str.size();
}

/* [ESTUDO - CONSTRUTOR DE COPIA CUSTOMIZADO PARA REFERENCIAS INTERNAS]
 * `InPlaceReplacement` e um excelente exemplo real do por que as vezes NAO
 * podemos usar o construtor de copia e `operator=` gerados automaticamente pelo
 * compilador (Regra dos Tres / Regra dos Cinco em C++):
 *
 * O membro `builder` guarda uma REFERENCIA para o membro irmao `this->consumer`.
 * Se deixassemos o compilador gerar a copia padrao, o `builder` do novo objeto
 * continuaria apontando para `src.consumer` (do objeto original!), causando um
 * bug sutil de aliasing ou dangling reference se `src` fosse destruido.
 *
 * Por isso:
 * - O construtor de copia explicitamente reconecta `builder(src.builder, consumer)`
 *   ao `consumer` DO PROPRIO novo objeto;
 * - O `operator=` copia `consumer` e usa `builder.AssignBuffer(src.builder)`
 *   para copiar apenas o buffer/posicao sem quebrar a referencia interna.
 */

/**
 * Create coupled Consumer+Builder pair.
 * @param buffer Data to consume and replace.
 * @note The lifetime of the buffer must exceed the lifetime of both the Consumer and the Builder.
 */
InPlaceReplacement::InPlaceReplacement(std::span<char> buffer)
	: consumer(buffer), builder(buffer, consumer)
{
}

/**
 * Copy constructor.
 * @param src The in place replacement to copy.
 * @note The lifetime of the buffer must exceed the lifetime of both the Consumer and the Builder.
 */
InPlaceReplacement::InPlaceReplacement(const InPlaceReplacement &src)
	: consumer(src.consumer), builder(src.builder, consumer)
{
}

InPlaceReplacement& InPlaceReplacement::operator=(const InPlaceReplacement &src)
{
	this->consumer = src.consumer;
	this->builder.AssignBuffer(src.builder);
	return *this;
}
