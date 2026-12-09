/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_bridgelist.cpp Implementation of ScriptBridgeList and friends. */

#include "../../stdafx.h"
#include "script_bridgelist.hpp"
#include "script_bridge.hpp"
#include "../../bridge.h"

#include "../../safeguards.h"

/* [ESTUDO - CONSTRUCAO ANSIOSA (EAGER) DE LISTAS FILTRADAS]
 * `ScriptBridgeList` e `ScriptBridgeList_Length` herdam de `ScriptList` e populam seus
 * itens diretamente no construtor (padrao de inicializacao imediata), reutilizando a
 * propria fachada `ScriptBridge` como fonte unica de verdade para validacao e limites.
 * - Iteracao limitada sobre catalogo estatico: o laco `for (uint8_t j = 0; j < MAX_BRIDGES; j++)`
 *   varre todos os slots possiveis de pontes (incluindo tipos definidos por NewGRF) e usa
 *   `ScriptBridge::IsValidBridge(j)` para filtrar apenas os ja disponiveis no ano atual.
 * - `ScriptBridgeList_Length` aplica composicao de filtros no construtor: aceita um
 *   `SQInteger length` e retem somente pontes cujo intervalo `[GetMinLength, GetMaxLength]`
 *   comporta o vao desejado, inserindo o ID via `this->AddItem(j)` na estrutura de `ScriptList`.
 */

ScriptBridgeList::ScriptBridgeList()
{
	for (uint8_t j = 0; j < MAX_BRIDGES; j++) {
		if (ScriptBridge::IsValidBridge(j)) this->AddItem(j);
	}
}

ScriptBridgeList_Length::ScriptBridgeList_Length(SQInteger length)
{
	for (uint8_t j = 0; j < MAX_BRIDGES; j++) {
		if (ScriptBridge::IsValidBridge(j)) {
			if (length >= ScriptBridge::GetMinLength(j) && length <= ScriptBridge::GetMaxLength(j)) this->AddItem(j);
		}
	}
}
