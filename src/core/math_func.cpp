/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file math_func.cpp Math functions. */

#include "../stdafx.h"
#include "math_func.hpp"

#include "../safeguards.h"

/* [ESTUDO - MATEMATICA INTEIRA DETERMINISTICA PARA MULTIPLAYER LOCKSTEP]
 * Em jogos multiplayer com arquitetura lockstep (como o OpenTTD), todos os
 * clientes simulam o mesmo mundo a partir dos mesmos comandos e precisam chegar
 * ao MESMO resultado bit a bit — evitando `float`/`double`, que podem variar
 * em arredondamento entre CPUs e compiladores.
 *
 * `DivideApprox(a, b)` realiza divisao inteira com arredondamento pseudoaleatorio
 * deterministico: como `a / b` em C++ trunca em direcao a zero, aplicar isso
 * repetidamente acumularia erro sistematico. O calculo de `random_like` usa o
 * resto para decidir de forma reprodutivel se soma +1/-1, e a expressao XOR
 * `((a < 0) ^ (b < 0))` identifica se o quociente e negativo (sinais opostos).
 */

/**
 * Deterministic approximate division.
 * Cancels out division errors stemming from the integer nature of the division over multiple runs.
 * @param a Dividend.
 * @param b Divisor.
 * @return a/b or (a/b)+1.
 */
int DivideApprox(int a, int b)
{
	int random_like = ((a + b) * (a - b)) % b;

	int remainder = a % b;

	int ret = a / b;
	if (abs(random_like) < abs(remainder)) {
		ret += ((a < 0) ^ (b < 0)) ? -1 : 1;
	}

	return ret;
}

/* [ESTUDO - RAIZ QUADRADA INTEIRA BIT A BIT (SEM PONTO FLUTUANTE)]
 * `IntSqrt(uint32_t num)` calcula a raiz quadrada inteira arredondada usando
 * apenas deslocamentos de bits (`<<`, `>>`) e subtracoes — sem depender de
 * `std::sqrt` em ponto flutuante (FPU).
 *
 * O algoritmo processa o numero em pares de bits (potencias de 4, comecando em
 * `1UL << 30`, a maior potencia de 4 em `uint32_t`, descendo via `bit >>= 2`),
 * construindo o resultado um bit por iteracao em tempo O(1) (no maximo 16 passos).
 * Ao final, `if (num > res) res++;` faz o arredondamento para o inteiro mais
 * proximo com base no resto final.
 */

/**
 * Compute the integer square root.
 * @param num Radicand.
 * @return Rounded integer square root.
 * @note Algorithm taken from http://en.wikipedia.org/wiki/Methods_of_computing_square_roots
 */
uint32_t IntSqrt(uint32_t num)
{
	uint32_t res = 0;
	uint32_t bit = 1UL << 30; // Second to top bit number.

	/* 'bit' starts at the highest power of four <= the argument. */
	while (bit > num) bit >>= 2;

	while (bit != 0) {
		if (num >= res + bit) {
			num -= res + bit;
			res = (res >> 1) + bit;
		} else {
			res >>= 1;
		}
		bit >>= 2;
	}

	/* Arithmetic rounding to nearest integer. */
	if (num > res) res++;

	return res;
}
