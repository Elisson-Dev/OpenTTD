/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timer_window.h Definition of the Window system. */

/*
 * [ESTUDO - GUI & `<chrono>`: Timers Independentes da Simulação (`TimerWindow`)]
 * Animações de interface, rolagem de listas e o cursor piscando em caixas de
 * texto (`TIMER_BLINK_INTERVAL{450}` = 450 ms) precisam continuar rodando
 * suavemente mesmo quando o jogo está pausado ou no menu principal — e NUNCA
 * interferem no determinismo da simulação!
 * Por isso `TimerWindow` é um relógio separado exclusivo do sistema de janelas.
 */

#ifndef TIMER_WINDOW_H
#define TIMER_WINDOW_H

#include <chrono>

/**
 * Timer that represents the real time, usable for the Window system.
 *
 * This can be used to create intervals based on milliseconds, seconds, etc.
 * Mostly used for animation, scrolling, etc.
 *
 * Please be mindful that the order in which timers are called is not guaranteed.
 *
 * @note The lowest possible interval is 1ms.
 * @note These timers can only be used in the Window system.
 */
class TimerWindow {
public:
	using TPeriod = std::chrono::milliseconds;
	using TElapsed = std::chrono::milliseconds;
	struct TStorage {
		std::chrono::milliseconds elapsed;
	};
};

/** Interval used by blinking interface elements. */
static constexpr std::chrono::milliseconds TIMER_BLINK_INTERVAL{450};

#endif /* TIMER_WINDOW_H */
