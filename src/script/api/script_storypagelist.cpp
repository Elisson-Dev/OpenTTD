/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_storypagelist.cpp Implementation of ScriptStoryPageList and friends. */

#include "../../stdafx.h"
#include "script_storypagelist.hpp"
#include "../../story_base.h"

#include "../../safeguards.h"

/* [ESTUDO - CONVERSAO DE TIPOS DE FRONTEIRA E PREDICADO LAMBDA]
 * ScriptStoryPageList demonstra a traducao na fronteira entre a API Squirrel
 * e o nucleo do OpenTTD: ScriptCompany::FromScriptCompanyID converte o enum
 * de script no identificador fortemente tipado ::CompanyID (escopo global ::).
 * A coleta reutiliza ScriptList::FillList<StoryPage> com uma lambda capturando
 * [c] por valor, cujo predicado (p->company == c || p->company == CompanyID::Invalid())
 * reflete a regra de negocio do Story Book: toda companhia enxerga tanto suas
 * proprias paginas quanto as paginas globais marcadas com CompanyID::Invalid().
 */

ScriptStoryPageList::ScriptStoryPageList(ScriptCompany::CompanyID company)
{
	::CompanyID c = ScriptCompany::FromScriptCompanyID(company);

	ScriptList::FillList<StoryPage>(this,
		[c](const StoryPage *p) {return p->company == c || p->company == CompanyID::Invalid(); }
	);
}
