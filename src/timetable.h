/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timetable.h Functions related to time tabling. */

#ifndef TIMETABLE_H
#define TIMETABLE_H

/*
 * [ESTUDO - TABELAS DE HORARIOS (TIMETABLES), TIPOS DE TEMPO E `std::pair`]
 * O sistema de horarios mede atrasos e tempos de viagem internamente em ticks
 * do jogo (`TimerGameTick`), mas permite ao jogador visualizar tudo em dias,
 * segundos reais ou ticks (`enum class TimetableMode`).
 *
 * Observe a seguranca de tipos (Type Safety):
 * - `GetStartTickFromDate` e `GetDateFromStartTick` convertem explicitamente
 *   entre `TimerGameEconomy::Date` (relogio da economia) e `TickCounter`, sem
 *   nunca confundir com `TimerGameCalendar` (datas visuais).
 * - `GetTimetableParameters` retorna `std::pair<StringParameter, StringParameter>`
 *   para devolver dois valores tipados de uma vez sem usar ponteiros de saida.
 */
#include "strings_type.h"
#include "timer/timer_game_tick.h"
#include "timer/timer_game_economy.h"
#include "vehicle_type.h"

static const TimerGameEconomy::Year MAX_TIMETABLE_START_YEARS{15}; ///< The maximum start date offset, in economy years.

/** Way the timetable is visualised. */
enum class TimetableMode : uint8_t {
	Days, ///< In in-game days.
	Seconds, ///< In wall clock seconds.
	Ticks, ///< In game ticks.
};

TimerGameTick::TickCounter GetStartTickFromDate(TimerGameEconomy::Date start_date);
TimerGameEconomy::Date GetDateFromStartTick(TimerGameTick::TickCounter start_tick);

void ShowTimetableWindow(const Vehicle *v);
void UpdateVehicleTimetable(Vehicle *v, bool travelling);

std::pair<StringParameter, StringParameter> GetTimetableParameters(TimerGameTick::Ticks ticks);

#endif /* TIMETABLE_H */
