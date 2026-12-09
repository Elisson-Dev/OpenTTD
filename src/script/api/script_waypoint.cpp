/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_waypoint.cpp Implementation of ScriptWaypoint. */

#include "../../stdafx.h"
#include "script_waypoint.hpp"
#include "../../waypoint_base.h"

#include "../../safeguards.h"

/* [ESTUDO - CONSULTA DE WAYPOINTS, BOIAS PUBLICAS E VALIDACAO BITWISE]
 * Implementa as consultas estaticas de ScriptWaypoint sobre o pool ::Waypoint,
 * que compartilha o espaco de identificadores StationID com estacoes.
 * - Regras de propriedade e entidades neutras: IsValidWaypoint aceita waypoints
 *   da propria companhia, do modo Deity ou com owner == OWNER_NONE — caso das
 *   boias maritimas (buoys), que nao pertencem a nenhuma empresa especifica.
 * - Curto-circuito defensivo: GetWaypointID valida o tile, verifica TileType
 *   e confirma ::Waypoint::GetByTile(tile) != nullptr antes de retornar o
 *   indice, devolvendo StationID::Invalid() em qualquer falha.
 * - Validacao de bit unico: HasWaypointType usa HasExactlyOneBit(waypoint_type)
 *   para garantir que o script consultou exatamente uma flag (rail ou buoy) e
 *   entao testa o conjunto de bits forte via facilities.Any(...).
 */
/* static */ bool ScriptWaypoint::IsValidWaypoint(StationID waypoint_id)
{
	EnforceDeityOrCompanyModeValid(false);
	const Waypoint *wp = ::Waypoint::GetIfValid(waypoint_id);
	return wp != nullptr && (wp->owner == ScriptObject::GetCompany() || ScriptCompanyMode::IsDeity() || wp->owner == OWNER_NONE);
}

/* static */ StationID ScriptWaypoint::GetWaypointID(TileIndex tile)
{
	if (!::IsValidTile(tile) || !::IsTileType(tile, TileType::Station) || ::Waypoint::GetByTile(tile) == nullptr) return StationID::Invalid();
	return ::GetStationIndex(tile);
}

/* static */ bool ScriptWaypoint::HasWaypointType(StationID waypoint_id, WaypointType waypoint_type)
{
	if (!IsValidWaypoint(waypoint_id)) return false;
	if (!HasExactlyOneBit(waypoint_type)) return false;

	return ::Waypoint::Get(waypoint_id)->facilities.Any(static_cast<StationFacilities>(waypoint_type));
}
