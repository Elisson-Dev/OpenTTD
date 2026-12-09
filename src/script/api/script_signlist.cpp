/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_signlist.cpp Implementation of ScriptSignList and friends. */

#include "../../stdafx.h"
#include "script_signlist.hpp"
#include "script_sign.hpp"
#include "../../signs_base.h"

#include "../../safeguards.h"

/* [ESTUDO - TEMPLATE FILLLIST E LAMBDA PREDICADO SOBRE POOLS DO MOTOR]
 * Em vez de escrever manualmente um laco sobre o pool global de placas, o construtor
 * delega o trabalho ao template generico ScriptList::FillList<Sign>(vm, this, pred).
 * Ele percorre o pool de objetos Sign do OpenTTD, aplica a expressao lambda C++
 * [](const Sign *s) { return ScriptSign::IsValidSign(s->index); } para filtrar
 * apenas placas visiveis ao script e ainda invoca qualquer funcao de filtro opcional
 * que o usuario tenha passado na pilha da VM Squirrel (HSQUIRRELVM vm).
 */

ScriptSignList::ScriptSignList(HSQUIRRELVM vm)
{
	ScriptList::FillList<Sign>(vm, this,
		[](const Sign *s) { return ScriptSign::IsValidSign(s->index); }
	);
}
