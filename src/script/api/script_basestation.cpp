/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_basestation.cpp Implementation of ScriptBaseStation. */

#include "../../stdafx.h"
#include "script_basestation.hpp"
#include "script_error.hpp"
#include "../../station_base.h"
#include "../../string_func.h"
#include "../../strings_func.h"
#include "../../station_cmd.h"
#include "../../waypoint_cmd.h"

#include "table/strings.h"

#include "../../safeguards.h"

/* [ESTUDO - CONSULTA POLIMORFICA, STD::OPTIONAL E COMANDOS EM REDE]
 * `ScriptBaseStation` unifica operacoes comuns a estacoes (`Station`) e waypoints
 * (`Waypoint`), aproveitando a hierarquia interna `BaseStation` do OpenTTD.
 * - Controle de acesso e escopo global (`::BaseStation::GetIfValid`): valida o ID no
 *   pool de entidades e checa se o script possui permissao (mesma companhia, modo Deity
 *   de Game Script ou estrutura sem dono `OWNER_NONE`).
 * - C++17 `std::optional<std::string>` em `GetName()`: representa ausencia de valor sem
 *   strings sentinela, retornando `std::nullopt` para IDs invalidos; `::StrMakeValid`
 *   higieniza o texto UTF-8 retornado por `::GetString`.
 * - Gerenciamento de tempo de vida e mutacao segura em `SetName()`: `ScriptObjectRef`
 *   (RAII com contagem de referencias) protege o ponteiro `Text *`, valida tamanho UTF-8
 *   e despacha o comando deterministico via template `ScriptObject::Command<...>::Do()`.
 */

/* static */ bool ScriptBaseStation::IsValidBaseStation(StationID station_id)
{
	EnforceDeityOrCompanyModeValid(false);
	const BaseStation *st = ::BaseStation::GetIfValid(station_id);
	return st != nullptr && (st->owner == ScriptObject::GetCompany() || ScriptCompanyMode::IsDeity() || st->owner == OWNER_NONE);
}

/* static */ ScriptCompany::CompanyID ScriptBaseStation::GetOwner(StationID station_id)
{
	if (!IsValidBaseStation(station_id)) return ScriptCompany::COMPANY_INVALID;
	return ScriptCompany::ToScriptCompanyID(::BaseStation::Get(station_id)->owner);
}

/* static */ std::optional<std::string> ScriptBaseStation::GetName(StationID station_id)
{
	if (!IsValidBaseStation(station_id)) return std::nullopt;

	return ::StrMakeValid(::GetString(::Station::IsValidID(station_id) ? STR_STATION_NAME : STR_WAYPOINT_NAME, station_id), {});
}

/* static */ bool ScriptBaseStation::SetName(StationID station_id, Text *name)
{
	ScriptObjectRef counter(name);

	EnforceCompanyModeValid(false);
	EnforcePrecondition(false, IsValidBaseStation(station_id));
	EnforcePrecondition(false, name != nullptr);
	const std::string &text = name->GetDecodedText();
	EnforcePreconditionEncodedText(false, text);
	EnforcePreconditionCustomError(false, ::Utf8StringLength(text) < MAX_LENGTH_STATION_NAME_CHARS, ScriptError::ERR_PRECONDITION_STRING_TOO_LONG);

	if (::Station::IsValidID(station_id)) {
		return ScriptObject::Command<Commands::RenameStation>::Do(station_id, text);
	} else {
		return ScriptObject::Command<Commands::RenameWaypoint>::Do(station_id, text);
	}
}

/* static */ TileIndex ScriptBaseStation::GetLocation(StationID station_id)
{
	if (!IsValidBaseStation(station_id)) return INVALID_TILE;

	return ::BaseStation::Get(station_id)->xy;
}

/* static */ ScriptDate::Date ScriptBaseStation::GetConstructionDate(StationID station_id)
{
	if (!IsValidBaseStation(station_id)) return ScriptDate::DATE_INVALID;

	return (ScriptDate::Date)::BaseStation::Get(station_id)->build_date.base();
}
