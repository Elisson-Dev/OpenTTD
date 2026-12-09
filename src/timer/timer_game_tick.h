/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timer_game_tick.h Definition of the tick-based game-timer. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Em jogos de simulação (especialmente com multiplayer determinístico), o tempo do mundo
 * não avança em segundos contínuos, mas em passos discretos chamados "ticks".
 * No OpenTTD, 1 tick dura ~27 ms e 1 dia de jogo equivale a 74 ticks (~2 segundos).
 *
 * Este arquivo define:
 * 1. `TimerGameTick`: a "política" (traits/configuração) usada pelo sistema genérico de
 *    temporizadores (`TimerManager<TimerGameTick>`) para agendar eventos baseados em ticks.
 * 2. `Ticks`: uma classe que centraliza constantes de duração de ciclos do jogo.
 */
#ifndef TIMER_GAME_TICK_H
#define TIMER_GAME_TICK_H

#include "../gfx_type.h"

/*
 * [ESTUDO - class E ENCAPSULAMENTO]
 * Em C++, `class` cria um tipo cujos membros são `private` por padrão; `public:` torna
 * tudo abaixo acessível de fora da classe.
 */
/**
 * Timer that represents the game-ticks. It will pause when the game is paused.
 *
 * @note Callbacks are executed in the game-thread.
 */
class TimerGameTick {
public:
	/* [ESTUDO - TIPOS COM TAMANHO FIXO]
	 * `int32_t`: inteiro COM sinal de 32 bits (permite valores negativos como `-1` para inválido).
	 * `uint64_t`: inteiro SEM sinal de 64 bits (vai até ~1.8 x 10^19; praticamente impossível estourar). */
	using Ticks = int32_t; ///< The type to store ticks in
	using TickCounter = uint64_t; ///< The type that the tick counter is stored in

	/* [ESTUDO - DETERMINISMO EM MULTIPLAYER]
	 * Se dois timers dispararem no mesmo tick, a ordem de execução pode alterar o resultado
	 * da simulação. `Priority` define uma ordem fixa quando isso importa. */
	/** Different levels of priority to run the timers in. */
	enum class Priority : uint8_t {
		None, ///< These timers can be executed in any order; the order is not relevant.

		/* For all other priorities, the order is important.
		 * For safety, you can only setup a single timer on a single priority. */

		CompetitorTimeout, ///< Considering starting a new competitor/AI.
	};

	/*
	 * [ESTUDO - CONSTRUTOR E LISTA DE INICIALIZAÇÃO]
	 * `TPeriod(Priority priority, uint value) : priority(priority), value(value) {}`
	 * A parte após `:` inicializa os atributos diretamente na construção do objeto
	 * (mais eficiente do que atribuir dentro do corpo `{ ... }`).
	 */
	struct TPeriod {
		Priority priority;
		uint value;

		TPeriod(Priority priority, uint value) : priority(priority), value(value)
		{}

		/*
		 * [ESTUDO - OPERADOR NAVE ESPACIAL (operator<=>) DO C++20]
		 * - `operator<=>`: chamado de "three-way comparison" (ou spaceship operator).
		 *   Definindo apenas ele (junto com `operator==`), o C++ gera automaticamente
		 *   `<`, `<=`, `>`, `>=` e `!=`!
		 * - `constexpr`: permite avaliar a função em tempo de compilação, se os argumentos forem constantes.
		 * - `const` no fim da assinatura: promete que o método NÃO altera o objeto atual (`this`).
		 * - `noexcept`: promete que a função nunca lança exceções (ajuda o compilador a otimizar).
		 * - `this->priority`: `this` é um ponteiro para o próprio objeto; `->` acessa membros via ponteiro.
		 */
		/**
		 * Compare with another instance of this class.
		 * @param other The other instance.
		 * @return The std::strong_ordering of the comparison.
		 */
		constexpr auto operator<=>(const TPeriod &other) const noexcept
		{
			/* Sort by priority before value, such that changes in value for priorities other than NONE do not change the container order */
			if (this->priority != other.priority) return this->priority <=> other.priority;
			return this->value <=> other.value;
		}

		/**
		 * Compare with another instance of this class.
		 * @param other The other instance.
		 * @return \c true iff the other instance matches this value.
		 */
		constexpr bool operator==(const TPeriod &other) const noexcept
		{
			return this->priority == other.priority && this->value == other.value;
		}
	};

	using TElapsed = uint;
	struct TStorage {
		uint elapsed;
	};

	/* [ESTUDO - ATRIBUTO static]
	 * `static` dentro de uma classe significa que existe APENAS UMA cópia desta variável
	 * compartilhada por todo o programa (acessada via `TimerGameTick::counter`), sem precisar
	 * instanciar um objeto `TimerGameTick`. A definição real dela está em `timer_game_tick.cpp`. */
	static TickCounter counter; ///< Monotonic counter, in ticks, since start of game.
};

/*
 * [ESTUDO - static constexpr]
 * `static constexpr` define constantes pertencentes à classe calculadas em tempo de compilação
 * (não ocupam memória em tempo de execução como variáveis comuns).
 */
/**
 * Storage class for Ticks constants.
 */
class Ticks {
public:
	static constexpr TimerGameTick::Ticks INVALID_TICKS = -1; ///< Representation of an invalid number of ticks.

	/**
	 * 1 day is 74 ticks; TimerGameCalendar::date_fract used to be uint16_t and incremented by 885. On an overflow the new day begun and 65535 / 885 = 74.
	 * 1 tick is approximately 27 ms.
	 * 1 day is thus about 2 seconds (74 * 27 = 1998) on a machine that can run OpenTTD normally
	 */
	static constexpr TimerGameTick::Ticks DAY_TICKS = 74; ///< ticks per day
	static constexpr TimerGameTick::Ticks TICKS_PER_SECOND = 1000 / MILLISECONDS_PER_TICK; ///< Estimation of how many ticks fit in a single second.

	static constexpr TimerGameTick::Ticks STATION_RATING_TICKS = 185; ///< Cycle duration for updating station rating.
	static constexpr TimerGameTick::Ticks STATION_ACCEPTANCE_TICKS = 250; ///< Cycle duration for updating station acceptance.
	static constexpr TimerGameTick::Ticks STATION_LINKGRAPH_TICKS = 504; ///< Cycle duration for cleaning dead links.
	static constexpr TimerGameTick::Ticks CARGO_AGING_TICKS = 185; ///< Cycle duration for aging cargo.
	static constexpr TimerGameTick::Ticks INDUSTRY_PRODUCE_TICKS = 256; ///< Cycle duration for industry production.
	static constexpr TimerGameTick::Ticks TOWN_GROWTH_TICKS = 70;  ///< Cycle duration for towns trying to grow (this originates from the size of the town array in TTD).
	static constexpr TimerGameTick::Ticks INDUSTRY_CUT_TREE_TICKS = INDUSTRY_PRODUCE_TICKS * 2; ///< Cycle duration for lumber mill's extra action.
};

#endif /* TIMER_GAME_TICK_H */
