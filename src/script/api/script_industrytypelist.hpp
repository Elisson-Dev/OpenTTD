/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_industrytypelist.hpp List all available industry types. */

#ifndef SCRIPT_INDUSTRYTYPELIST_HPP
#define SCRIPT_INDUSTRYTYPELIST_HPP

#include "script_list.hpp"

/*
 * [ESTUDO - ESPECIALIZACAO MINIMALISTA VIA HERANCA DE ScriptList]
 * Este header declara `ScriptIndustryTypeList`, um exemplo minimalista de como
 * a arquitetura de scripts do OpenTTD cria colecoes especializadas.
 * Conceitos de C++ e arquitetura presentes aqui:
 * 1) Heranca publica de `ScriptList`: sem declarar novos metodos, a subclasse
 *    herda automaticamente ordenacao, filtragem por valor, contagem e iteracao.
 * 2) Responsabilidade unica no construtor: o unico papel desta classe e definir
 *    quais IDs populam a lista na criacao, mantendo o header extremamente enxuto.
 */

/**
 * Creates a list of valid industry types.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptIndustryTypeList : public ScriptList {
public:
	ScriptIndustryTypeList();
};


#endif /* SCRIPT_INDUSTRYTYPELIST_HPP */
