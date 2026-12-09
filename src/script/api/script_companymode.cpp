/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_companymode.cpp Implementation of ScriptCompanyMode. */

#include "../../stdafx.h"
#include "../../company_base.h"
#include "script_companymode.hpp"

#include "../../safeguards.h"

/* [ESTUDO - RAII PARA TROCA TEMPORÁRIA DE CONTEXTO DE EMPRESA]
 * Este arquivo implementa o idioma RAII (Resource Acquisition Is Initialization)
 * aplicado a estado de contexto (padrão Scope Guard):
 * - No construtor, ScriptCompanyMode resolve o ID recebido, guarda a empresa
 *   ativa anterior em this->last_company e troca o contexto global do script
 *   via ScriptObject::SetCompany().
 * - No destrutor (~ScriptCompanyMode), a empresa anterior é restaurada
 *   automaticamente assim que o objeto sai de escopo (ou é coletado no Squirrel),
 *   evitando vazamento de contexto mesmo diante de retornos antecipados ou erros.
 * - Os métodos estáticos IsValid() e IsDeity() consultam o estado atual:
 *   Company::IsValidID verifica se a empresa existe; OWNER_DEITY indica que o
 *   Game Script está atuando como "divindade" (sem atuar em nome de uma empresa).
 */

ScriptCompanyMode::ScriptCompanyMode(ScriptCompany::CompanyID company)
{
	company = ScriptCompany::ResolveCompanyID(company);

	this->last_company = ScriptObject::GetCompany();
	ScriptObject::SetCompany(ScriptCompany::FromScriptCompanyID(company));
}

ScriptCompanyMode::~ScriptCompanyMode()
{
	ScriptObject::SetCompany(this->last_company);
}

/* static */ bool ScriptCompanyMode::IsValid()
{
	return ::Company::IsValidID(ScriptObject::GetCompany());
}

/* static */ bool ScriptCompanyMode::IsDeity()
{
	return ScriptObject::GetCompany() == OWNER_DEITY;
}
