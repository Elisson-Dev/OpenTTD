/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file string_builder.cpp Implementation of string composing. */

#include "../stdafx.h"
#include "string_builder.hpp"
#include "utf8.hpp"
#include "../safeguards.h"

/* [ESTUDO - SERIALIZACAO LITTLE-ENDIAN PORTATIL E SEMANTICAMENTE SEGURA]
 * `BaseStringBuilder` implementa a escrita de inteiros de 8 a 64 bits em ordem
 * Little-Endian usando deslocamentos de bits (`value >> 8`, `>> 16`, ...) para
 * preencher um `std::array<char, N>` na stack antes de chamar `PutBuffer()`.
 *
 * Por que nao usar `reinterpret_cast<const char*>(&value)`?
 * 1) Portabilidade de endianness: deslocamentos aritmeticos produzem exatamente
 *    os mesmos bytes tanto em CPUs Little-Endian (x86/ARM) quanto Big-Endian.
 * 2) Seguranca de tipos: evita violacoes de alinhamento e strict aliasing.
 * 3) Delegacao signed -> unsigned (`PutSint*` chama `PutUint*` via `static_cast`):
 *    em C++20, inteiros com sinal sao garantidamente complemento de dois, entao
 *    a conversao para `uint*_t` preserva exatamente o padrao de bits sem UB.
 */

/**
 * Append binary uint8.
 * @param value The value to append.
 */
void BaseStringBuilder::PutUint8(uint8_t value)
{
	std::array<char, 1> buf{
		static_cast<char>(value)
	};
	this->PutBuffer(buf);
}

/**
 * Append binary int8.
 * @param value The value to append.
 */
void BaseStringBuilder::PutSint8(int8_t value)
{
	this->PutUint8(static_cast<uint8_t>(value));
}

/**
 * Append binary uint16 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutUint16LE(uint16_t value)
{
	std::array<char, 2> buf{
		static_cast<char>(static_cast<uint8_t>(value)),
		static_cast<char>(static_cast<uint8_t>(value >> 8))
	};
	this->PutBuffer(buf);
}

/**
 * Append binary int16 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutSint16LE(int16_t value)
{
	this->PutUint16LE(static_cast<uint16_t>(value));
}

/**
 * Append binary uint32 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutUint32LE(uint32_t value)
{
	std::array<char, 4> buf{
		static_cast<char>(static_cast<uint8_t>(value)),
		static_cast<char>(static_cast<uint8_t>(value >> 8)),
		static_cast<char>(static_cast<uint8_t>(value >> 16)),
		static_cast<char>(static_cast<uint8_t>(value >> 24))
	};
	this->PutBuffer(buf);
}

/**
 * Append binary int32 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutSint32LE(int32_t value)
{
	this->PutUint32LE(static_cast<uint32_t>(value));
}

/**
 * Append binary uint64 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutUint64LE(uint64_t value)
{
	std::array<char, 8> buf{
		static_cast<char>(static_cast<uint8_t>(value)),
		static_cast<char>(static_cast<uint8_t>(value >> 8)),
		static_cast<char>(static_cast<uint8_t>(value >> 16)),
		static_cast<char>(static_cast<uint8_t>(value >> 24)),
		static_cast<char>(static_cast<uint8_t>(value >> 32)),
		static_cast<char>(static_cast<uint8_t>(value >> 40)),
		static_cast<char>(static_cast<uint8_t>(value >> 48)),
		static_cast<char>(static_cast<uint8_t>(value >> 56))
	};
	this->PutBuffer(buf);
}

/**
 * Append binary int64 using little endian.
 * @param value The value to append.
 */
void BaseStringBuilder::PutSint64LE(int64_t value)
{
	this->PutUint64LE(static_cast<uint64_t>(value));
}

/**
 * Append 8-bit char.
 * @param c The character to append.
 */
void BaseStringBuilder::PutChar(char c)
{
	this->PutUint8(static_cast<uint8_t>(c));
}

/* [ESTUDO - STRUCTURED BINDINGS (C++17), char32_t E PADRAO TEMPLATE METHOD]
 * Em `PutUtf8(char32_t c)`:
 * - `char32_t` representa um code point Unicode completo (UTF-32), convertido
 *   por `EncodeUtf8(c)` em 1 a 4 bytes UTF-8.
 * - `auto [buf, len] = EncodeUtf8(c);` usa Structured Bindings (C++17) para
 *   desempacotar o buffer e o tamanho retornado de forma legivel.
 *
 * Arquiteturalmente, `BaseStringBuilder` aplica o padrao Template Method: todos
 * os metodos `Put*` convertem dados em bytes e delegam ao metodo virtual
 * `PutBuffer(std::span<const char>)`, que aqui em `StringBuilder` apenas anexa
 * os bytes a uma `std::string` (`dest->append(...)`). Outras subclasses (como
 * `InPlaceBuilder`) reutilizam toda a logica `Put*` trocando apenas `PutBuffer`.
 */

/**
 * Append UTF-8 char.
 * @param c The character to append.
 */
void BaseStringBuilder::PutUtf8(char32_t c)
{
	auto [buf, len] = EncodeUtf8(c);
	this->PutBuffer({buf, len});
}

/**
 * Append buffer.
 * @param str The string to append to the buffer.
 */
void StringBuilder::PutBuffer(std::span<const char> str)
{
	this->dest->append(str.data(), str.size());
}
