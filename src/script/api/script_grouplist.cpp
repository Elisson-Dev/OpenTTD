/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_grouplist.cpp Implementation of ScriptGroupList and friends. */

#include "../../stdafx.h"
#include "script_grouplist.hpp"
#include "script_error.hpp"
#include "../../group.h"

#include "../../safeguards.h"

/*
 * [ESTUDO - PREENCHIMENTO GENERICO DE LISTAS COM TEMPLATES E LAMBDA]
 * Este arquivo implementa `ScriptGroupList`, construindo para a VM Squirrel uma
 * colecao contendo apenas os grupos pertencentes a empresa ativa do script.
 * Conceitos de C++ e arquitetura demonstrados:
 * 1) Template parametrizado por entidade: `ScriptList::FillList<Group>(vm, this, ...)`
 *    percorre o pool de `Group` do OpenTTD de forma generica, eliminando codigo
 *    repetitivo de iteracao entre todas as classes `*List` da API.
 * 2) Expressao lambda como predicado: `[owner](const Group *g) { ... }` captura
 *    o `CompanyID` por valor e filtra cada grupo em tempo de construcao, alem de
 *    repassar filtros opcionais vindos da pilha da VM (`HSQUIRRELVM`).
 */

ScriptGroupList::ScriptGroupList(HSQUIRRELVM vm)
{
	EnforceCompanyModeValid_Void();
	::CompanyID owner = ScriptObject::GetCompany();
	ScriptList::FillList<Group>(vm, this,
		[owner](const Group *g) { return g->owner == owner; }
	);
}
