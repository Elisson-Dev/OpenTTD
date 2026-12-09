/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot.cpp Handling of depots. */

#include "stdafx.h"
#include "depot_base.h"
#include "order_backup.h"
#include "order_func.h"
#include "window_func.h"
#include "core/pool_func.hpp"
#include "vehicle_gui.h"
#include "vehiclelist.h"

#include "safeguards.h"

/* [ESTUDO - OBJECT POOL E LIMPEZA EM CASCATA NO DESTRUTOR]
 * Depósitos (rodoviários, ferroviários e navais) são gerenciados pelo padrão *Object Pool*
 * do OpenTTD: `_depot_pool` armazena instâncias contíguas indexadas por `DepotID`, e a
 * macro `INSTANTIATE_POOL_METHODS(Depot)` gera os métodos estáticos de alocação/busca.
 * O destrutor `Depot::~Depot()` ilustra a integridade referencial por RAII no motor:
 * - `if (CleaningPool()) return;` é uma guarda essencial durante o encerramento ou carga
 *   de um novo mapa, evitando custos O(N) e acesso a outros pools já desmontados.
 * - Em remoções durante a partida, valida defensivamente o tile (compatibilidade com
 *   savegames antigos de TTO/TTD) e propaga a limpeza em cascata: limpa backups de ordens
 *   (`OrderBackup::Reset`), remove ordens `OT_GOTO_DEPOT` dos veículos e fecha tanto a
 *   janela do depósito quanto a lista de veículos vinculada a ele.
 */

/** All our depots tucked away in a pool. */
DepotPool _depot_pool("Depot");
INSTANTIATE_POOL_METHODS(Depot)

/**
 * Remove any references to this depot.
 */
Depot::~Depot()
{
	if (CleaningPool()) return;

	if (!IsDepotTile(this->xy) || GetDepotIndex(this->xy) != this->index) {
		/* It can happen there is no depot here anymore (TTO/TTD savegames) */
		return;
	}

	/* Clear the order backup. */
	OrderBackup::Reset(this->xy, false);

	/* Clear the depot from all order-lists */
	RemoveOrderFromAllVehicles(OT_GOTO_DEPOT, this->index);

	/* Delete the depot-window */
	CloseWindowById(WindowClass::VehicleDepot, this->xy);

	/* Delete the depot list */
	VehicleType vt = GetDepotVehicleType(this->xy);
	CloseWindowById(GetWindowClassForVehicleType(vt), VehicleListIdentifier(VehicleListType::Depot, vt, GetTileOwner(this->xy), this->index).ToWindowNumber());
}
