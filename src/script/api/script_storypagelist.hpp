/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_storypagelist.hpp List all story pages. */

#ifndef SCRIPT_STORYPAGELIST_HPP
#define SCRIPT_STORYPAGELIST_HPP

#include "script_list.hpp"
#include "script_company.hpp"

/* [ESTUDO - LISTA DE ENTIDADES POR ESCOPO DE COMPANHIA]
 * ScriptStoryPageList herda de ScriptList e expoe a Game Scripts (@api game)
 * as paginas do Story Book visiveis para uma determinada companhia.
 * Em termos de arquitetura, o cabecalho mantem a interface minima (apenas um
 * construtor publico) e depende so dos tipos de API (script_list.hpp e
 * script_company.hpp), isolando completamente os detalhes do pool StoryPage.
 * Passar ScriptCompany::COMPANY_INVALID atua como valor sentinela para listar
 * somente paginas globais, enquanto qualquer companhia valida recebe as suas
 * proprias somadas as globais.
 */

/**
 * Create a list of all story pages.
 * @api game
 * @ingroup ScriptList
 */
class ScriptStoryPageList : public ScriptList {
public:
	/**
	 * @param company The company to list story pages for, or ScriptCompany::COMPANY_INVALID to only show global pages. Global pages are always included independent of this parameter.
	 */
	ScriptStoryPageList(ScriptCompany::CompanyID company);
};

#endif /* SCRIPT_STORYPAGELIST_HPP */
