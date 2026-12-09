/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_townlist.cpp Implementation of ScriptTownList and friends. */

#include "../../stdafx.h"
#include "script_townlist.hpp"
#include "../../town.h"

#include "../../safeguards.h"

/* [ESTUDO - POPULACAO GENERICA DE LISTAS POR TEMPLATE E ENUMRANGE]
 * Implementa as listas de cidades (ScriptTownList) e de efeitos de carga em
 * cidades (ScriptTownEffectList) com codigo extremamente conciso e reutilizavel.
 * - Programacao generica (template): ScriptList::FillList<Town>(vm, this)
 *   abstrai a iteracao sobre o pool de entidades Town e aplica opcionalmente
 *   um valuator passado na pilha da VM Squirrel (HSQUIRRELVM), evitando duplicar
 *   lacos de preenchimento em cada classe de lista da API.
 * - Iteracao segura sobre enums: ScriptTownEffectList usa EnumRange combinado
 *   com range-based for (C++11+) sobre TownAcceptanceEffect::End, eliminando
 *   aritmetica manual de inteiros e conversoes propensas a erro.
 * - Conversao explicita: to_underlying(i) extrai o valor inteiro subjacente do
 *   enum class para registra-lo como item manipulavel na ScriptList.
 */
ScriptTownList::ScriptTownList(HSQUIRRELVM vm)
{
	ScriptList::FillList<Town>(vm, this);
}

ScriptTownEffectList::ScriptTownEffectList()
{
	for (TownAcceptanceEffect i : EnumRange(TownAcceptanceEffect::End)) {
		this->AddItem(to_underlying(i));
	}
}
