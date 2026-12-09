/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_industrylist.cpp Implementation of ScriptIndustryList and friends. */

#include "../../stdafx.h"
#include "script_industrylist.hpp"
#include "../../industry.h"

#include "../../safeguards.h"

/*
 * [ESTUDO - SOBRECARGA DE TEMPLATES E PREDICADOS LAMBDA EM LISTAS DE SCRIPT]
 * Este arquivo implementa tres colecoes de industrias (`ScriptIndustryList`,
 * `ScriptIndustryList_CargoAccepting` e `ScriptIndustryList_CargoProducing`).
 * Conceitos de C++ e arquitetura demonstrados:
 * 1) Sobrecarga do template `ScriptList::FillList<Industry>`: a primeira versao
 *    recebe `HSQUIRRELVM vm` para aplicar filtros definidos pelo proprio script;
 *    as outras duas recebem um predicado C++ executado diretamente em codigo nativo.
 * 2) Lambdas por valor (`[cargo_type](const Industry *i)`): oferecem filtragem
 *    rapida sem criar functors manuais, evitando cruzar a fronteira C++/Squirrel
 *    para cada industria do mapa.
 */

ScriptIndustryList::ScriptIndustryList(HSQUIRRELVM vm)
{
	ScriptList::FillList<Industry>(vm, this);
}

ScriptIndustryList_CargoAccepting::ScriptIndustryList_CargoAccepting(CargoType cargo_type)
{
	ScriptList::FillList<Industry>(this,
		[cargo_type](const Industry *i) { return i->IsCargoAccepted(cargo_type); }
	);
}

ScriptIndustryList_CargoProducing::ScriptIndustryList_CargoProducing(CargoType cargo_type)
{
	ScriptList::FillList<Industry>(this,
		[cargo_type](const Industry *i) { return i->IsCargoProduced(cargo_type); }
	);
}
