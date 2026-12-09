/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timer_game_tick.cpp This file implements the timer logic for the tick-based game-timer. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Aqui implementamos como os temporizadores baseados em ticks avançam a cada passo
 * da simulação (`StateGameLoop` chama `TimerManager<TimerGameTick>::Elapsed(1)`).
 *
 * Existem dois tipos de temporizadores:
 * - `IntervalTimer`: dispara repetidamente a cada N ticks (ex.: verificar algo a cada 74 ticks).
 * - `TimeoutTimer`: dispara apenas UMA vez após N ticks (ex.: aguardar antes de abrir uma IA).
 */
#include "../stdafx.h"
#include "timer.h"
#include "timer_game_tick.h"

#include "../safeguards.h"

/* [ESTUDO - DEFINIÇÃO DE MEMBRO ESTÁTICO]
 * No `.h` nós apenas declaramos `static TickCounter counter;`.
 * Aqui no `.cpp` alocamos de fato a variável na memória e a inicializamos com 0. */
TimerGameTick::TickCounter TimerGameTick::counter = 0;

/*
 * [ESTUDO - ESPECIALIZAÇÃO EXPLÍCITA DE TEMPLATE (template <>)]
 * `IntervalTimer<T>` é uma classe genérica (template) que funciona para vários relógios
 * (tempo real, calendário, economia, ticks). Ao escrever `template <>` seguido de
 * `IntervalTimer<TimerGameTick>::Elapsed(...)`, fornecemos a implementação específica
 * para quando `T` for `TimerGameTick`.
 */
template <>
void IntervalTimer<TimerGameTick>::Elapsed(TimerGameTick::TElapsed delta)
{
	/* [ESTUDO] Período 0 significa timer desabilitado; retornamos cedo (early return). */
	if (this->period.value == 0) return;

	/* Acumula os ticks passados (`delta`, normalmente 1). */
	this->storage.elapsed += delta;

	/* Conta quantos ciclos completos já se passaram, mantendo o resto em `elapsed` para não perder precisão. */
	uint count = 0;
	while (this->storage.elapsed >= this->period.value) {
		this->storage.elapsed -= this->period.value;
		count++;
	}

	/* Se completou ao menos 1 ciclo, invoca a função de retorno (`callback`) cadastrada no timer. */
	if (count > 0) {
		this->callback(count);
	}
}

/* [ESTUDO] Versão para `TimeoutTimer`: dispara uma única vez e marca `this->fired = true`. */
template <>
void TimeoutTimer<TimerGameTick>::Elapsed(TimerGameTick::TElapsed delta)
{
	if (this->fired) return;
	if (this->period.value == 0) return;

	this->storage.elapsed += delta;

	if (this->storage.elapsed >= this->period.value) {
		this->callback();
		this->fired = true;
	}
}

/*
 * [ESTUDO - ITERADORES E REMOÇÃO SEGURA DURANTE O LAÇO]
 * `TimerManager<TimerGameTick>::Elapsed` percorre todos os timers ativos a cada tick.
 * - `auto &timers`: `auto` deduz o tipo automaticamente; `&` cria uma referência (sem copiar a coleção).
 * - `auto it = timers.begin()`: `it` é um iterador (um objeto que se comporta como ponteiro para o elemento atual).
 * - `auto &timer = *it++;`: truque clássico de C++! Primeiro obtemos o elemento apontado por `it` (`*it`)
 *   e JÁ avançamos `it` para o próximo (`++`) ANTES de chamar `timer->Elapsed(delta)`.
 *   Por quê? Porque o callback do timer pode destruir/remover a si mesmo da coleção; se incrementássemos
 *   `it` depois, estaríamos usando um iterador invalidado (comportamento indefinido / crash!).
 */
template <>
bool TimerManager<TimerGameTick>::Elapsed(TimerGameTick::TElapsed delta)
{
	TimerGameTick::counter++;

	auto &timers = TimerManager<TimerGameTick>::GetTimers();
	for (auto it = timers.begin(); it != timers.end(); /* nothing */) {
		/* Increment iterator before calling the timer in case the timer wishes to erase itself. */
		auto &timer = *it++;
		timer->Elapsed(delta);
	}

	return true;
}

/*
 * [ESTUDO - COMPILAÇÃO CONDICIONAL (#ifdef) E assert()]
 * Este bloco só é compilado quando a macro `WITH_ASSERT` está ativa (builds de debug/teste).
 * `assert(condição)` encerra o programa imediatamente com erro se a condição for falsa —
 * excelente para capturar bugs de programação ainda durante o desenvolvimento.
 */
#ifdef WITH_ASSERT
template <>
void TimerManager<TimerGameTick>::Validate(TimerGameTick::TPeriod period)
{
	if (period.priority == TimerGameTick::Priority::None) return;

	/* Validate we didn't make a developer error and scheduled more than one
	 * entry on the same priority. There can only be one timer on
	 * a specific priority, to ensure we are deterministic, and to avoid
	 * container sort order invariant issues with timer period saveload. */
	/* [ESTUDO - RANGE-BASED FOR]
	 * `for (const auto &timer : coleção)` percorre cada item da coleção sem precisar de índices ou iteradores manuais. */
	for (const auto &timer : TimerManager<TimerGameTick>::GetTimers()) {
		assert(timer->period.priority != period.priority);
	}
}
#endif /* WITH_ASSERT */
