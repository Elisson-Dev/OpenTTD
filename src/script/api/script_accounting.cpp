/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_accounting.cpp Implementation of ScriptAccounting. */

#include "../../stdafx.h"
#include "script_accounting.hpp"

#include "../../safeguards.h"

/* [ESTUDO - PADRAO RAII (SCOPE GUARD) EXPOSTO PARA SCRIPTS]
 * `ScriptAccounting` e um exemplo cristalino e minimalista do idioma RAII
 * (Resource Acquisition Is Initialization) aplicado como Scope Guard: ao criar
 * uma instancia no script, o construtor salva o acumulador atual de custos de
 * comandos em `this->last_costs` e zera o contador do `ScriptObject`.
 *
 * Quando o objeto sai de escopo (ou e coletado pelo Squirrel), o destrutor
 * `~ScriptAccounting()` restaura automaticamente `this->last_costs`. Isso
 * permite que IAs e Game Scripts aninhem blocos de medicao ou estimativa de
 * custos de construcao de forma deterministica, sem risco de esquecer de
 * restaurar o estado anterior mesmo em retornos antecipados.
 */

Money ScriptAccounting::GetCosts() const
{
	return this->GetDoCommandCosts();
}

void ScriptAccounting::ResetCosts()
{
	this->SetDoCommandCosts(0);
}

ScriptAccounting::ScriptAccounting()
{
	this->last_costs = this->GetDoCommandCosts();
	this->SetDoCommandCosts(0);
}

ScriptAccounting::~ScriptAccounting()
{
	this->SetDoCommandCosts(this->last_costs);
}
