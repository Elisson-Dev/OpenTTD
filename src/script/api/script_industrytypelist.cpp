/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_industrytypelist.cpp Implementation of ScriptIndustryTypeList. */

#include "../../stdafx.h"
#include "script_industrytypelist.hpp"
#include "script_industrytype.hpp"
#include "../../industry_type.h"

#include "../../safeguards.h"

/*
 * [ESTUDO - ITERACAO EM TABELA FIXA VS. POOL DINAMICO DE ENTIDADES]
 * Diferente de `ScriptIndustryList` ou `ScriptGroupList`, que usam o template
 * `ScriptList::FillList<T>` sobre pools dinamicos de objetos ativos no mapa,
 * `ScriptIndustryTypeList` percorre um intervalo fixo (`0` ate `NUM_INDUSTRYTYPES`).
 * Conceitos de C++ e arquitetura demonstrados:
 * 1) Reuso de validacao canonica: delega a checagem de habilitacao/NewGRF para
 *    `ScriptIndustryType::IsValidIndustryType(i)`, evitando duplicar regras.
 * 2) Populacao via metodo herdado: `this->AddItem(i)` insere cada tipo valido
 *    na estrutura interna de `ScriptList`, deixando o construtor enxuto e legivel.
 */

ScriptIndustryTypeList::ScriptIndustryTypeList()
{
	for (int i = 0; i < NUM_INDUSTRYTYPES; i++) {
		if (ScriptIndustryType::IsValidIndustryType(i)) this->AddItem(i);
	}
}
