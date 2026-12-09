/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_storypageelementlist.hpp List all story page elements. */

#ifndef SCRIPT_STORYPAGEELEMENTLIST_HPP
#define SCRIPT_STORYPAGEELEMENTLIST_HPP

#include "script_list.hpp"
#include "../../story_type.h"

/* [ESTUDO - HERANCA DE COLECAO E SEPARACAO DE CABECALHOS]
 * ScriptStoryPageElementList herda publicamente de ScriptList e expoe a
 * Game Scripts (@api game) todos os elementos pertencentes a uma StoryPageID.
 * Arquiteturalmente, segue o padrao comum das listas do OpenTTD: a subclasse
 * define apenas o construtor que coleta os itens, reaproveitando de ScriptList
 * toda a infraestrutura de ordenacao, filtragem e iteracao em Squirrel.
 * Observe tambem a higiene de dependencias em C++: o cabecalho inclui apenas
 * story_type.h (declaracao leve de StoryPageID), deixando o cabecalho pesado
 * story_base.h restrito ao arquivo .cpp para acelerar a compilacao.
 */

/**
 * Create a list of all story page elements.
 * @api game
 * @ingroup ScriptList
 */
class ScriptStoryPageElementList : public ScriptList {
public:
	/**
	 * @param story_page_id The page id of the story page of which all page elements should be included in the list.
	 */
	ScriptStoryPageElementList(StoryPageID story_page_id);
};

#endif /* SCRIPT_STORYPAGEELEMENTLIST_HPP */
