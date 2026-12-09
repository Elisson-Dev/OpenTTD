/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file timetable_cmd.h Command definitions related to timetables. */

/* [ESTUDO - CONTRATO DE COMANDOS E TRAITS DE REDE (DEF_CMD_TRAIT)]
 * Este cabeçalho declara a interface pública dos comandos de quadro de horários
 * executados pelo motor determinístico (tanto localmente quanto via rede multiplayer).
 * Cada função Cmd* recebe DoCommandFlags e retorna CommandCost (custo ou erro).
 * A macro DEF_CMD_TRAIT registra metadados em tempo de compilação ligando cada
 * enum Commands::* à sua função manipuladora, flags e categoria
 * (CommandType::RouteManagement), permitindo que o despachante de comandos serialize
 * parâmetros automaticamente com segurança de tipos e valide permissões no servidor.
 */

#ifndef TIMETABLE_CMD_H
#define TIMETABLE_CMD_H

#include "command_type.h"
#include "order_type.h"
#include "timer/timer_game_tick.h"
#include "vehicle_type.h"

CommandCost CmdChangeTimetable(DoCommandFlags flags, VehicleID veh, VehicleOrderID order_number, ModifyTimetableFlags mtf, uint16_t data);
CommandCost CmdBulkChangeTimetable(DoCommandFlags flags, VehicleID veh, ModifyTimetableFlags mtf, uint16_t data);
CommandCost CmdSetVehicleOnTime(DoCommandFlags flags, VehicleID veh, bool apply_to_group);
CommandCost CmdAutofillTimetable(DoCommandFlags flags, VehicleID veh, bool autofill, bool preserve_wait_time);
CommandCost CmdSetTimetableStart(DoCommandFlags flags, VehicleID veh_id, bool timetable_all, TimerGameTick::TickCounter start_tick);

DEF_CMD_TRAIT(Commands::ChangeTimetable, CmdChangeTimetable, {}, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::ChangeTimetableBulk, CmdBulkChangeTimetable, {}, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::SetVehicleOnTime, CmdSetVehicleOnTime, {}, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::AutofillTimetable, CmdAutofillTimetable, {}, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::SetTimetableStart, CmdSetTimetableStart, {}, CommandType::RouteManagement)

#endif /* TIMETABLE_CMD_H */
