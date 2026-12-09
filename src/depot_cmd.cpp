/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot_cmd.cpp %Command Handling for depots. */

#include "stdafx.h"
#include "command_func.h"
#include "depot_base.h"
#include "company_func.h"
#include "string_func.h"
#include "town.h"
#include "vehicle_gui.h"
#include "vehiclelist.h"
#include "window_func.h"
#include "depot_cmd.h"

#include "table/strings.h"

#include "safeguards.h"

/*
 * [ESTUDO - RECEITA DE UM COMANDO REAL EM 2 FASES (`depot_cmd.cpp`)]
 * Este arquivo de 78 linhas é o melhor "Olá, Mundo!" para ver na prática o
 * **Padrão Command em 2 Fases** (estudado na Etapa 2 em `command_func.h` / `command.cpp`):
 *
 * Todo `Cmd*` do OpenTTD segue exatamente esta anatomia:
 *   1. **Fase de Validação (sempre executada — tanto em Teste quanto em Execução)**:
 *      - Nunca confie em IDs vindos da rede/cliente: use `Depot::GetIfValid(depot_id)`;
 *      - Verifique permissão (`CheckTileOwnership`), tamanho UTF-8 (`Utf8StringLength`)
 *        e unicidade (`IsUniqueDepotName`, percorrendo o Pool com `Depot::Iterate()`);
 *      - Se algo falhar, retorne `CMD_ERROR` ou `CommandCost(STR_ERROR_...)` SEM
 *        ter alterado nenhum dado do jogo!
 *   2. **Fase de Execução (`if (flags.Test(DoCommandFlag::Execute))`)**:
 *      - Só aqui o estado do jogo é modificado (`d->name = text`) e as janelas
 *        afetadas são marcadas como sujas (`SetWindowDirty`) para redesenho!
 */

/**
 * Check whether the given name is globally unique amongst depots.
 * @param name The name to check.
 * @return True if there is no depot with the given name.
 */
static bool IsUniqueDepotName(const std::string &name)
{
	for (const Depot *d : Depot::Iterate()) {
		if (!d->name.empty() && d->name == name) return false;
	}

	return true;
}

/**
 * Rename a depot.
 * @param flags type of operation
 * @param depot_id id of depot
 * @param text the new name or an empty string when resetting to the default
 * @return the cost of this operation or an error
 */
CommandCost CmdRenameDepot(DoCommandFlags flags, DepotID depot_id, const std::string &text)
{
	Depot *d = Depot::GetIfValid(depot_id);
	if (d == nullptr) return CMD_ERROR;

	CommandCost ret = CheckTileOwnership(d->xy);
	if (ret.Failed()) return ret;

	bool reset = text.empty();

	if (!reset) {
		if (Utf8StringLength(text) >= MAX_LENGTH_DEPOT_NAME_CHARS) return CMD_ERROR;
		if (!IsUniqueDepotName(text)) return CommandCost(STR_ERROR_NAME_MUST_BE_UNIQUE);
	}

	if (flags.Test(DoCommandFlag::Execute)) {
		if (reset) {
			d->name.clear();
			MakeDefaultName(d);
		} else {
			d->name = text;
		}

		/* Update the orders and depot */
		SetWindowClassesDirty(WindowClass::VehicleOrders);
		SetWindowDirty(WindowClass::VehicleDepot, d->xy);

		/* Update the depot list */
		VehicleType vt = GetDepotVehicleType(d->xy);
		SetWindowDirty(GetWindowClassForVehicleType(vt), VehicleListIdentifier(VehicleListType::Depot, vt, GetTileOwner(d->xy), d->index).ToWindowNumber());
	}
	return CommandCost();
}
