/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file label_type.hpp A type for 4 character labels/tags/ids in files that should be read/shown as is. */

#ifndef LABEL_TYPE_HPP
#define LABEL_TYPE_HPP

/* [ESTUDO - TAGS DE 4 BYTES, HERANCA DE STD::ARRAY E RANGES C++20]
 * Muitos formatos binarios e NewGRFs no OpenTTD identificam recursos (cargas, tipos de
 * trilho, industrias) por etiquetas de 4 bytes (estilo FourCC, como "PASS" ou "RAIL").
 * - BaseLabel herda de std::array<uint8_t, 4>, obtendo armazenamento contiguo de tamanho
 *   fixo na pilha (sem alocacao dinamica), iteradores e metodo size() gratuitamente.
 * - constexpr: permite avaliar Empty() e construir rotulos em tempo de compilacao.
 * - std::ranges::all_of (C++20) com funcao lambda [](uint8_t b) { return b == 0; }:
 *   verifica de forma expressiva e segura se todos os 4 bytes do rotulo sao zero.
 */
/** Base for a four character label/tag/id. */
struct BaseLabel : std::array<uint8_t, 4> {
	/**
	 * Check whether the label is empty.
	 * @return \c true iff the label is empty, i.e. all zeros.
	 */
	constexpr bool Empty() const
	{
		return std::ranges::all_of(*this, [](uint8_t b) { return b == 0; });
	};

	/**
	 * Get the label as a \c std::string.
	 * If the label is all \c std::isgraph characters, it will return these characters as string,
	 * otherwise it will format it as a 8-digit hexadecimal.
	 * @return The label as string.
	 */
	std::string AsString() const;
};

/* [ESTUDO - PHANTOM TYPES, REFERENCIA A ARRAY FIXO E OPERADOR SPACESHIP]
 * Label<Tag> aplica o idioma de tipos fortes conhecido como Phantom Type (tipo fantasma):
 * o parametro de template Tag nunca e armazenado na memoria, mas faz com que Label<TagA>
 * e Label<TagB> sejam tipos completamente incompativeis para o compilador, impedindo que
 * um identificador de uma categoria seja passado por engano no lugar de outro.
 * - const char (&label)[5] e const uint8_t (&label)[4]: referencias a arrays de tamanho
 *   exato (evitando o decaimento automatico de array para ponteiro). No caso de literal de
 *   string de 4 letras, o 5o caractere e o terminador nulo '\0', por isso o tamanho 5.
 * - operator<=> (C++20, operador "spaceship" com std::strong_ordering e = default): gera
 *   automaticamente todas as comparacoes (==, !=, <, <=, >, >=) de forma lexicografica.
 */
/**
 * A four character label/tag/id.
 * @tparam Tag Type to distinguish labels/tags/ids of different types.
 */
template <typename Tag>
struct Label : BaseLabel {
	/** Create an empty label, i.e. all zeros. */
	constexpr Label()
	{
		std::ranges::fill(*this, 0);
	}

	/**
	 * Create a label with the given 4 letter character string.
	 * @param label The label value.
	 * @note This defines 5 characters, but the 5th character is assumed to null-terminator.
	 */
	constexpr Label(const char (&label)[5])
	{
		std::copy(label, label + this->size(), this->begin());
	}

	/**
	 * Create a label with the given 4 bytes.
	 * @param label The label value.
	 */
	constexpr Label(const uint8_t (&label)[4])
	{
		std::copy(label, label + this->size(), this->begin());
	}

	/**
	 * Default spaceship operator.
	 * @param other The label to compare to.
	 * @return The comparison ordering.
	 */
	constexpr std::strong_ordering operator<=>(const Label<Tag> &other) const = default;
};

#endif /* LABEL_TYPE_HPP */
