/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_subsidylist.cpp Implementation of ScriptSubsidyList. */

#include "../../stdafx.h"
#include "script_subsidylist.hpp"
#include "../../subsidy_base.h"

#include "../../safeguards.h"

/* [ESTUDO - SOBRECAGA COM VM SQUIRREL E FILTRO SOB DEMANDA]
 * Diferente de listas com predicado C++ fixo, ScriptSubsidyList recebe o handle
 * da maquina virtual Squirrel (HSQUIRRELVM vm) e repassa diretamente para o
 * template ScriptList::FillList<Subsidy>(vm, this).
 * Essa sobrecarga inspeciona argumentos opcionais na pilha da VM (como uma
 * funcao valuator/filtro passada pelo script), permitindo filtrar subsidios
 * durante a varredura do pool ::Subsidy em vez de alocar itens descartaveis.
 * E um exemplo conciso de reutilizacao generica via templates C++.
 */

ScriptSubsidyList::ScriptSubsidyList(HSQUIRRELVM vm)
{
	ScriptList::FillList<Subsidy>(vm, this);
}
