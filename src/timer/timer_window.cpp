/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timer_window.cpp This file implements the timer logic for the Window system. */

#include "../stdafx.h"
#include "timer.h"
#include "timer_window.h"

#include "../safeguards.h"

/* [ESTUDO - RELÓGIO DE INTERFACE COM STD::CHRONO E REENTRÂNCIA SEGURA]
 * Enquanto os relógios de simulação avançam por ticks determinísticos do jogo, `TimerWindow`
 * controla animações e atualizações periódicas da interface gráfica usando tempo real via
 * `std::chrono::milliseconds`. Pontos importantes de C++ neste arquivo:
 * 1. Guarda contra `std::chrono::milliseconds::zero()` impede laço infinito no `while`.
 * 2. Em `IntervalTimer::Elapsed`, o tempo acumulado (`storage.elapsed`) é abatido em múltiplos
 *    de `period`, informando ao callback quantos períodos venceram (`count`).
 * 3. Em `TimeoutTimer::Elapsed`, `this->fired = true` é atribuído ANTES de chamar `callback()`,
 *    protegendo contra reentrância caso o próprio callback modifique ou reagende o timer.
 */
template <>
void IntervalTimer<TimerWindow>::Elapsed(TimerWindow::TElapsed delta)
{
	if (this->period == std::chrono::milliseconds::zero()) return;

	this->storage.elapsed += delta;

	uint count = 0;
	while (this->storage.elapsed >= this->period) {
		this->storage.elapsed -= this->period;
		count++;
	}

	if (count > 0) {
		this->callback(count);
	}
}

template <>
void TimeoutTimer<TimerWindow>::Elapsed(TimerWindow::TElapsed delta)
{
	if (this->fired) return;
	if (this->period == std::chrono::milliseconds::zero()) return;

	this->storage.elapsed += delta;

	if (this->storage.elapsed >= this->period) {
		this->fired = true;
		this->callback();
	}
}

template <>
bool TimerManager<TimerWindow>::Elapsed(TimerWindow::TElapsed delta)
{
	/* Make a temporary copy of the timers, as a timer's callback might add/remove other timers. */
	auto timers = TimerManager<TimerWindow>::GetTimers();

	for (auto timer : timers) {
		timer->Elapsed(delta);
	}

	return true;
}

#ifdef WITH_ASSERT
template <>
void TimerManager<TimerWindow>::Validate(TimerWindow::TPeriod)
{
}
#endif /* WITH_ASSERT */
