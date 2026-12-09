/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_railtypelist.hpp List all available railtypes. */

#ifndef SCRIPT_RAILTYPELIST_HPP
#define SCRIPT_RAILTYPELIST_HPP

#include "script_list.hpp"

/* [ESTUDO - REUSO POR HERANCA EM LISTAS DE TIPOS DA API SQUIRREL]
 * Assim como outras listas especializadas do OpenTTD, ScriptRailTypeList herda de
 * ScriptList para reutilizar todo o motor de ordenacao, filtragem e avaliacao
 * (Valuate) ja exposto ao Squirrel, fornecendo apenas o construtor que descobre
 * os tipos de trilho disponiveis para a empresa atual ou no modo Deity.
 * Essa separacao mantem o cabecalho minimo e isola a dependencia de rail.h no .cpp.
 */

/**
 * Creates a list of all available railtypes.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptRailTypeList : public ScriptList {
public:
	ScriptRailTypeList();
};

#endif /* SCRIPT_RAILTYPELIST_HPP */
