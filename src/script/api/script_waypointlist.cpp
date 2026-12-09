/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_waypointlist.cpp Implementation of ScriptWaypointList and friends. */

#include "../../stdafx.h"
#include "script_waypointlist.hpp"
#include "script_vehicle.hpp"
#include "../../vehicle_base.h"
#include "../../waypoint_base.h"

#include "../../safeguards.h"

/* [ESTUDO - FILTRAGEM POR LAMBDA E ITERACAO SOBRE ORDENS DE VEICULOS]
 * Implementa ScriptWaypointList e ScriptWaypointList_Vehicle, ilustrando duas
 * formas idiomaticas de popular subclasses de ScriptList em C++ moderno.
 * - Lambda com captura explicita: ScriptWaypointList chama o template
 *   ScriptList::FillList<Waypoint> passando um predicado que captura
 *   [is_deity, owner, waypoint_type], combinando verificacao de posse
 *   (incluindo boias publicas OWNER_NONE) com teste de bitset em facilities.
 * - Range-based for sobre vista de ordens: ScriptWaypointList_Vehicle itera
 *   v->Orders() com const Order &o (evitando copias), filtra ordens do tipo
 *   OT_GOTO_WAYPOINT e converte DestinationID para StationID via ToStationID().
 * - Deduplicacao transparente: AddItem insere cada identificador inteiro na
 *   estrutura interna de ScriptList, garantindo itens unicos para o script.
 */
ScriptWaypointList::ScriptWaypointList(ScriptWaypoint::WaypointType waypoint_type)
{
	EnforceDeityOrCompanyModeValid_Void();

	bool is_deity = ScriptCompanyMode::IsDeity();
	::CompanyID owner = ScriptObject::GetCompany();
	ScriptList::FillList<Waypoint>(this,
		[is_deity, owner, waypoint_type](const Waypoint *wp) {
			return (is_deity || wp->owner == owner || wp->owner == OWNER_NONE) && wp->facilities.Any(static_cast<StationFacilities>(waypoint_type));
		}
	);
}

ScriptWaypointList_Vehicle::ScriptWaypointList_Vehicle(VehicleID vehicle_id)
{
	if (!ScriptVehicle::IsPrimaryVehicle(vehicle_id)) return;

	const Vehicle *v = ::Vehicle::Get(vehicle_id);

	for (const Order &o : v->Orders()) {
		if (o.IsType(OT_GOTO_WAYPOINT)) this->AddItem(o.GetDestination().ToStationID().base());
	}
}
