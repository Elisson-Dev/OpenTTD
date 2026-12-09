/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_railtypelist.cpp Implementation of ScriptRailTypeList and friends. */

#include "../../stdafx.h"
#include "script_railtypelist.hpp"
#include "script_error.hpp"
#include "../../rail.h"

#include "../../safeguards.h"

/* [ESTUDO - ENUMRANGE E INVARIANTES DE LACO EM CONSTRUTORES DE LISTA]
 * O construtor de ScriptRailTypeList popula a colecao com os tipos de trilho
 * disponiveis no contexto atual da VM:
 * - EnforceDeityOrCompanyModeValid_Void() valida a pre-condicao de modo (empresa ou
 *   GameScript/Deity) na variante _Void, propria para construtores sem valor de retorno.
 * - is_deity e owner sao lidos uma unica vez antes do laco (hoisting de invariantes).
 * - EnumRange(RAILTYPE_END) oferece iteracao segura por range-based for sobre o enum
 *   RailType sem precisar de contadores inteiros nem casts manuais a cada iteracao.
 */

ScriptRailTypeList::ScriptRailTypeList()
{
	EnforceDeityOrCompanyModeValid_Void();
	bool is_deity = ScriptCompanyMode::IsDeity();
	::CompanyID owner = ScriptObject::GetCompany();
	for (RailType rt : EnumRange(RAILTYPE_END)) {
		if (is_deity || ::HasRailTypeAvail(owner, rt)) this->AddItem(rt);
	}
}
