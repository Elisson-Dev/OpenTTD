/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file order_sl_compat.h Loading of order chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_ORDER_H
#define SAVELOAD_COMPAT_ORDER_H

#include "../saveload.h"

/*
 * [ESTUDO - LISTAS ENCADEADAS EM POOL E PADRAO MEMENTO EM ORDENS DE VEICULOS]
 * Este arquivo preserva a ordem binaria legada de tres chunks do sistema de rotas:
 * 1. `_order_sl_compat` e `_orderlist_sl_compat`: modelam ordens compartilhadas entre varios
 *    veiculos como uma lista encadeada armazenada em pools (`OrderList::first` -> `Order::next`).
 *    No carregamento em duas passagens, esses campos comecam como indices inteiros e depois
 *    sao convertidos em ponteiros reais por `FixPointers()`. Os `SLC_NULL` descartam bytes
 *    obsoletos de versoes antigas de ordens de reequipamento (`RefitOrders`).
 * 2. `_order_backup_sl_compat`: aplica o padrao **Memento** — quando um jogador vende um
 *    veiculo em um deposito, um snapshot de suas ordens, grupo, atraso (`lateness_counter`) e
 *    horarios (`timetable_start`) fica salvo para restaurar a rota se outro veiculo for comprado
 *    no mesmo deposito, sobrevivendo inclusive a salvar e recarregar o jogo.
 */
/** Original field order for _order_desc. */
const SaveLoadCompat _order_sl_compat[] = {
	SLC_VAR("type"),
	SLC_VAR("flags"),
	SLC_VAR("dest"),
	SLC_VAR("next"),
	SLC_VAR("refit_cargo"),
	SLC_NULL(1, SaveLoadVersion::RefitOrders, SaveLoadVersion::GoalProgressPlaneAcceleration),
	SLC_VAR("wait_time"),
	SLC_VAR("travel_time"),
	SLC_VAR("max_speed"),
	SLC_NULL(10, SaveLoadVersion::BigMap, SaveLoadVersion::RefitOrders),
};

/** Original field order for _orderlist_desc. */
const SaveLoadCompat _orderlist_sl_compat[] = {
	SLC_VAR("first"),
};

/** Original field order for _order_backup_desc. */
const SaveLoadCompat _order_backup_sl_compat[] = {
	SLC_VAR("user"),
	SLC_VAR("tile"),
	SLC_VAR("group"),
	SLC_VAR("service_interval"),
	SLC_VAR("name"),
	SLC_NULL(2, SaveLoadVersion::MinVersion, SaveLoadVersion::FixOrderBackup),
	SLC_VAR("clone"),
	SLC_VAR("cur_real_order_index"),
	SLC_VAR("cur_implicit_order_index"),
	SLC_VAR("current_order_time"),
	SLC_VAR("lateness_counter"),
	SLC_VAR("timetable_start"),
	SLC_VAR("vehicle_flags"),
	SLC_VAR("orders"),
};

#endif /* SAVELOAD_COMPAT_ORDER_H */
