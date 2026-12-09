/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_signlist.hpp List all the signs of your company. */

#ifndef SCRIPT_SIGNLIST_HPP
#define SCRIPT_SIGNLIST_HPP

#include "script_list.hpp"

/* [ESTUDO - CONSTRUTOR VARIADICO EM SQUIRREL VIA HSQUIRRELVM E DOXYGEN_API]
 * Este cabecalho ilustra como o OpenTTD expoe construtores variadicos para Squirrel:
 * - No ramo #ifdef DOXYGEN_API (usado para gerar a documentacao da API), aparecem
 *   duas sobrecargas amigaveis: ScriptSignList() e ScriptSignList(filter_function, ...).
 * - Na compilacao C++ real (#else), existe apenas ScriptSignList(HSQUIRRELVM), que
 *   recebe o ponteiro da VM para inspecionar dinamicamente a pilha de argumentos e
 *   executar o callback de filtragem durante a construcao da lista.
 */

/**
 * Create a list of signs your company has created.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptSignList : public ScriptList {
public:
#ifdef DOXYGEN_API
	ScriptSignList();

	/**
	 * Apply a filter when building the list.
	 * @param filter_function The function which will be doing the filtering.
	 * @param ... The params to give to the filters (minus the first param,
	 *  which is always the index-value).
	 * @note You can write your own filters and use them. Just remember that
	 *  the first parameter should be the index-value, and it should return
	 *  a bool.
	 * @note Example:
	 * @code
	 *  function Contains(sign_id, str)
	 *  {
	 *    local name = ScriptSign.GetName(sign_id);
	 *    return name != null && name.find(str) != null;
	 *  }
	 *  local signs = ScriptSignList(Contains, "something");
	 * @endcode
	 */
	ScriptSignList(function filter_function, ...);
#else
	ScriptSignList(HSQUIRRELVM);
#endif /* DOXYGEN_API */
};

#endif /* SCRIPT_SIGNLIST_HPP */
