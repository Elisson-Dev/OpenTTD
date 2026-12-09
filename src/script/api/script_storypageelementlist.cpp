/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_storypageelementlist.cpp Implementation of ScriptStoryPageElementList and friends. */

#include "../../stdafx.h"
#include "script_storypageelementlist.hpp"
#include "script_story_page.hpp"
#include "../../story_base.h"

#include "../../safeguards.h"

/* [ESTUDO - CLAUSULA DE GUARDA E FILTRAGEM COM LAMBDA]
 * Este arquivo implementa o preenchimento de ScriptStoryPageElementList.
 * Primeiro aplica o padrao guard clause (retorno antecipado) verificando
 * ScriptStoryPage::IsValidStoryPage(story_page_id) para retornar uma lista
 * vazia sem erros caso o ID seja invalido.
 * Em seguida, delega a iteracao sobre o pool global de StoryPageElement ao
 * template generico ScriptList::FillList<StoryPageElement>, passando uma
 * expressao lambda que captura [story_page_id] por valor como predicado de
 * filtro (pe->page == story_page_id) — desacoplando iteracao e criterio.
 */

ScriptStoryPageElementList::ScriptStoryPageElementList(StoryPageID story_page_id)
{
	if (!ScriptStoryPage::IsValidStoryPage(story_page_id)) return;

	ScriptList::FillList<StoryPageElement>(this,
		[story_page_id](const StoryPageElement *pe) {return pe->page == story_page_id; }
	);
}
