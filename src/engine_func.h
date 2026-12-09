/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file engine_func.h Functions related to engines. */

#ifndef ENGINE_FUNC_H
#define ENGINE_FUNC_H

#include "engine_type.h"
#include "vehicle_type.h"
#include "company_type.h"
#include "timer/timer_game_calendar.h"

/* [ESTUDO - CICLO DE VIDA DE MODELOS (ENGINES) E DETERMINISMO]
 * Este cabeçalho concentra as operações de simulação sobre os modelos de
 * veículos (`Engine`), separando-as das definições de dados (`engine_base.h`)
 * e da interface gráfica (`engine_gui.h`).
 *
 * - Fluxo de inicialização: `SetupEngines`, `StartupEngines` e `CheckEngines`
 *   carregam os dados originais/NewGRF, calculam confiabilidade inicial e
 *   gerenciam introdução, exclusividade (preview) e aposentadoria de modelos.
 * - Passagem por referência constante (`const TimerGameCalendar::YearMonthDay &`):
 *   evita cópias desnecessárias ao consultar o calendário de jogo, enquanto
 *   `uint32_t seed` em `StartupOneEngine` garante geração pseudoaleatória
 *   determinística entre clientes em partidas multiplayer.
 * - Consultas de domínio: funções puras de consulta (`IsEngineBuildable`,
 *   `IsEngineRefittable`, `GetTotalCapacityOfArticulatedParts`) encapsulam
 *   regras de negócio usadas por IA, comandos e janelas de compra.
 */

void SetupEngines();
void StartupEngines();
void CheckEngines();

/* Original engine data counts and offsets */
uint8_t GetOriginalEngineCount(VehicleType type);
uint8_t GetOriginalEngineOffset(VehicleType type);

bool IsEngineBuildable(EngineID engine, VehicleType type, CompanyID company);
bool IsEngineRefittable(EngineID engine);
void SetYearEngineAgingStops();
void CalcEngineReliability(Engine *e, bool new_month);
void StartupOneEngine(Engine *e, const TimerGameCalendar::YearMonthDay &aging_ymd, uint32_t seed);

uint GetTotalCapacityOfArticulatedParts(EngineID engine);

#endif /* ENGINE_FUNC_H */
