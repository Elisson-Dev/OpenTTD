/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file flatset_type.cpp Test functionality of FlatSet. */

#include "../stdafx.h"

#include <ranges>

#include "../3rdparty/catch2/catch.hpp"

#include "../core/flatset_type.hpp"

#include "../safeguards.h"

/* [ESTUDO - FlatSet (CONJUNTO CONTIGUO) E TESTES DE INVARIANTES STL]
 * Este arquivo testa `FlatSet<uint8_t>`, uma estrutura de conjunto ordenado
 * armazenada em memoria contigua (tipicamente sobre um vetor ordenado), em
 * contraste com `std::set` (arvore rubro-negra alocada no por no).
 *
 * Por que `FlatSet` e tao usado em motores de jogos como o OpenTTD?
 * Para conjuntos pequenos/medios ou com muitas leituras e poucas insercoes,
 * manter os elementos contiguos oferece excelente localidade de cache da CPU e
 * evita dezenas de alocacoes dinamicas no heap.
 *
 * Recursos de C++20 em destaque no teste:
 * - `std::to_array<uint8_t>({...})`: cria um `std::array` deduzindo o tamanho
 *   automaticamente em tempo de compilacao.
 * - `std::ranges::equal(set, values)`: valida que, mesmo inserindo fora de ordem,
 *   os elementos ficam ordenados e sem duplicatas.
 * - Contrato compativel com a STL: `insert()` retorna um `std::pair` cujo
 *   `.second` indica se houve insercao inedita (`true`) ou chave duplicada (`false`),
 *   e `erase()` retorna quantos elementos foram efetivamente removidos (0 ou 1).
 */

TEST_CASE("FlatSet - basic")
{
	/* Sorted array of expected values. */
	const auto values = std::to_array<uint8_t>({5, 10, 15, 20, 25});

	FlatSet<uint8_t> set;

	/* Set should be empty. */
	CHECK(set.empty());

	/* Insert in a random order,. */
	CHECK(set.insert(values[1]).second);
	CHECK(set.insert(values[2]).second);
	CHECK(set.insert(values[4]).second);
	CHECK(set.insert(values[3]).second);
	CHECK(set.insert(values[0]).second);
	CHECK(set.size() == 5);
	CHECK(set.contains(values[0]));
	CHECK(set.contains(values[1]));
	CHECK(set.contains(values[2]));
	CHECK(set.contains(values[3]));
	CHECK(set.contains(values[4]));
	CHECK(std::ranges::equal(set, values));

	/* Test inserting an existing value does not affect order. */
	CHECK_FALSE(set.insert(values[1]).second);
	CHECK(set.size() == 5);
	CHECK(set.contains(values[0]));
	CHECK(set.contains(values[1]));
	CHECK(set.contains(values[2]));
	CHECK(set.contains(values[3]));
	CHECK(set.contains(values[4]));
	CHECK(std::ranges::equal(set, values));

	/* Insert a value multiple times. */
	CHECK(set.insert(0).second);
	CHECK_FALSE(set.insert(0).second);
	CHECK_FALSE(set.insert(0).second);
	CHECK(set.size() == 6);
	CHECK(set.contains(0));

	/* Remove a value multiple times. */
	CHECK(set.erase(0) == 1);
	CHECK(set.erase(0) == 0);
	CHECK(set.erase(0) == 0);
	CHECK(set.size() == 5);
	CHECK(!set.contains(0));
}
