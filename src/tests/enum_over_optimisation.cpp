/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/**
 * @file enum_over_optimisation.cpp Test whether we do not trigger an over optimisation of enums.
 *
 * For more details, see http://gcc.gnu.org/PR43680 and PR#5246.
 */

#include "../stdafx.h"

#include "../core/enum_type.hpp"

#include "../3rdparty/catch2/catch.hpp"

#include "../safeguards.h"

/* [ESTUDO - TIPO SUBJACENTE FIXO EM ENUMS E OTIMIZACOES AGRESSIVAS DO COMPILADOR]
 * Este teste de regressao protege o OpenTTD contra uma armadilha classica da
 * especificacao do C++ (relacionada ao bug GCC PR43680):
 *
 * Em um `enum` SEM tipo subjacente fixo (`enum Foo { ZERO, ONE, TWO };`), o
 * padrao C++ define que os unicos valores validos sao aqueles que cabem no menor
 * campo de bits capaz de representar os enumeradores (aqui, 2 bits: 0..3).
 * Converter `-1` ou `4` via `static_cast` gera Undefined Behavior (UB), e o
 * otimizador do compilador pode assumir que `negative_one < ZERO` e SEMPRE falso
 * e eliminar a verificacao de limites!
 *
 * A solucao do C++11+ validada aqui:
 * 1) Fixar o tipo subjacente (`enum TestEnum : int8_t` e `enum class TestEnumFlags : uint8_t`):
 *    pela regra do padrao, TODOS os valores representaveis por `int8_t` (-128..127)
 *    ou `uint8_t` (0..255) passam a ser legalmente validos, preservando checagens
 *    de intervalo e combinacoes de flags de bits (`One | Two`).
 * 2) `DECLARE_ENUM_AS_BIT_SET(TestEnumFlags)`: macro do core que habilita
 *    operadores bit a bit (`|`, `&`, `HasFlag`) de forma segura para `enum class`.
 */

enum TestEnum : int8_t {
	ZERO,
	ONE,
	TWO
};

TEST_CASE("EnumOverOptimisation_BoundsCheck")
{
	TestEnum negative_one = static_cast<TestEnum>(-1);
	CHECK(negative_one < ZERO);

	TestEnum three = static_cast<TestEnum>(3);
	CHECK(TWO < three);
}

enum class TestEnumFlags : uint8_t {
	Zero = 0,
	One = 1 << 0,
	Two = 1 << 1,
};
DECLARE_ENUM_AS_BIT_SET(TestEnumFlags)

TEST_CASE("EnumOverOptimisation_Bitmask")
{
	TestEnumFlags three = TestEnumFlags::One | TestEnumFlags::Two;
	CHECK(HasFlag(three, TestEnumFlags::One));
	CHECK(HasFlag(three, TestEnumFlags::Two));
}
