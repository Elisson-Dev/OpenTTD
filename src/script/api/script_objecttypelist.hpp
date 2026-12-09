/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_objecttypelist.hpp List all available object types. */

#ifndef SCRIPT_OBJECTTYPELIST_HPP
#define SCRIPT_OBJECTTYPELIST_HPP

#include "script_list.hpp"

/* [ESTUDO - ESPECIALIZACAO DE SCRIPTLIST E DESACOPLAMENTO DE CABECALHOS]
 * ScriptObjectTypeList segue o padrao de colecoes da API Squirrel do OpenTTD: herda
 * publicamente de ScriptList e define apenas um construtor que popula a lista com
 * todos os tipos de objetos validos. Toda a logica de filtragem, ordenacao e iteracao
 * e reutilizada da classe base sem duplicacao de codigo.
 * Note tambem o desacoplamento de compilacao: este header inclui apenas script_list.hpp,
 * deixando a dependencia pesada de newgrf_object.h restrita ao arquivo .cpp.
 */

/**
 * Creates a list of valid object types.
 * @api ai game
 * @ingroup ScriptList
 */
class ScriptObjectTypeList : public ScriptList {
public:
	ScriptObjectTypeList();
};


#endif /* SCRIPT_OBJECTTYPELIST_HPP */
