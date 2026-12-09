/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_roadtypelist.cpp Implementation of ScriptRoadTypeList and friends. */

#include "../../stdafx.h"
#include "script_roadtypelist.hpp"
#include "../../road_func.h"

#include "../../safeguards.h"

/* [ESTUDO - FILTRAGEM POR BITSET TIPADO E ENUMRANGE EM ROADTYPES]
 * Diferente de ScriptRailTypeList, este construtor recebe uma mascara rtts
 * (estradas, bondes ou ambos) e a envolve no bitset fortemente tipado
 * ::RoadTramTypes{rtts} para testar cada candidato com .Test(GetRoadTramType(rt)).
 * O laco percorre todos os tipos via EnumRange(ROADTYPE_END), aplica duas guard
 * clauses (categoria Road/Tram e disponibilidade ::HasRoadTypeAvail para owner) e
 * registra os itens validos na lista base herdada de ScriptList.
 */

ScriptRoadTypeList::ScriptRoadTypeList(ScriptRoad::RoadTramTypes rtts)
{
	EnforceDeityOrCompanyModeValid_Void();
	::CompanyID owner = ScriptObject::GetCompany();
	for (RoadType rt : EnumRange(ROADTYPE_END)) {
		if (!::RoadTramTypes{rtts}.Test(GetRoadTramType(rt))) continue;
		if (::HasRoadTypeAvail(owner, rt)) this->AddItem(rt);
	}
}
