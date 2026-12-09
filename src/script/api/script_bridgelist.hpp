/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_bridgelist.hpp List all the bridges. */

#ifndef SCRIPT_BRIDGELIST_HPP
#define SCRIPT_BRIDGELIST_HPP

#include "script_list.hpp"

/* [ESTUDO - ESPECIALIZACAO DE LISTAS POR CONSTRUTOR (@ingroup ScriptList)]
 * Este cabecalho exemplifica o padrao de colecoes da API Squirrel do OpenTTD: todas
 * as listas de entidades derivam de `ScriptList` (um mapa ordenado item -> valor com
 * filtragem, ordenacao e iteracao integradas) e diferem apenas pelo construtor que
 * define o conjunto inicial de itens.
 * - Heranca publica sem sobrescrita de metodos: `ScriptBridgeList` e
 *   `ScriptBridgeList_Length` herdam integralmente a interface de `ScriptList`
 *   (`Valuate`, `Sort`, `KeepTop`, `Next`, etc.), evitando duplicacao de comportamento.
 * - A anotacao Doxygen `@ingroup ScriptList` agrupa todas essas subclasses especializadas
 *   em uma unica secao de documentacao para autores de AIs e Game Scripts.
 */

/**
 * Create a list of bridges types.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptBridgeList : public ScriptList {
public:
	ScriptBridgeList();
};

/**
 * Create a list of bridges types that can be built on a specific length.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptBridgeList_Length : public ScriptList {
public:
	/**
	 * @param length The length of the bridge you want to build.
	 */
	ScriptBridgeList_Length(SQInteger length);
};

#endif /* SCRIPT_BRIDGELIST_HPP */
