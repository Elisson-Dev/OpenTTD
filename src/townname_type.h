/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file townname_type.h Definition of structures used for generating town names. */

/* [ESTUDO - TIPOS DE PARÂMETROS E CONJUNTO DE UNICIDADE (STD::SET)]
 * Este cabeçalho (*_type.h) isola os tipos de dados da geração de nomes de cidades:
 * - TownNames (alias para std::set<std::string>) oferece busca e inserção ordenadas
 *   em O(log N) para garantir nomes únicos durante a geração inicial do mapa.
 * - TownNameParams encapsula grfid e type, pré-calculando uma única vez se o estilo
 *   escolhido é embutido (< BUILTIN_TOWNNAME_GENERATOR_COUNT) ou vem de um NewGRF.
 * - Construtores sobrecarregados aceitam tanto o ID de idioma (inline) quanto um
 *   const Town * (implementado em townname.cpp para evitar incluir town.h aqui).
 */

#ifndef TOWNNAME_TYPE_H
#define TOWNNAME_TYPE_H

#include "newgrf_townname.h"
#include "town_type.h"

typedef std::set<std::string> TownNames;

/**
 * Struct holding parameters used to generate town name.
 * Speeds things up a bit because these values are computed only once per name generation.
 */
struct TownNameParams {
	GrfID grfid; ///< newgrf ID (0 if not used)
	uint16_t type;  ///< town name style

	/**
	 * Initializes this struct from language ID
	 * @param town_name town name 'language' ID
	 */
	TownNameParams(uint8_t town_name)
	{
		bool grf = town_name >= BUILTIN_TOWNNAME_GENERATOR_COUNT;
		this->grfid = grf ? GetGRFTownNameId(town_name - BUILTIN_TOWNNAME_GENERATOR_COUNT) : GrfID{};
		this->type = grf ? GetGRFTownNameType(town_name - BUILTIN_TOWNNAME_GENERATOR_COUNT) : SPECSTR_TOWNNAME_START + town_name;
	}

	TownNameParams(const Town *t);
};

#endif /* TOWNNAME_TYPE_H */
