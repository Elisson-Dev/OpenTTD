/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_objecttypelist.cpp Implementation of ScriptObjectTypeList. */

#include "../../stdafx.h"
#include "script_objecttypelist.hpp"
#include "../../newgrf_object.h"

#include "../../safeguards.h"

/* [ESTUDO - POPULACAO DE LISTA DE ESPECIFICACOES COM RANGE-BASED FOR]
 * Este construtor preenche a lista herdada de ScriptList iterando sobre o repositorio
 * global ObjectSpec::Specs() com um laco range-based for usando referencia constante
 * (const auto &spec), evitando copias desnecessarias de cada especificacao NewGRF.
 * O filtro spec.IsEverAvailable() aplica retorno/continuacao antecipada (guard clause)
 * para descartar objetos que nunca poderao ser construidos na partida atual.
 * Os indices validos sao inseridos via this->AddItem(spec.Index()), permitindo que
 * scripts Squirrel apliquem Valuate(), KeepValue() e ordenacao de forma uniforme.
 */

ScriptObjectTypeList::ScriptObjectTypeList()
{
	for (const auto &spec : ObjectSpec::Specs()) {
		if (!spec.IsEverAvailable()) continue;
		this->AddItem(spec.Index());
	}
}
