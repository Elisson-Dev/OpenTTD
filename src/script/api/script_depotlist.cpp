/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_depotlist.cpp Implementation of ScriptDepotList and friends. */

#include "../../stdafx.h"
#include "script_depotlist.hpp"
#include "../../depot_base.h"
#include "../../station_base.h"

#include "../../safeguards.h"

/* [ESTUDO - ITERAÇÃO DE POOLS E ASSIMETRIA ENTRE DEPÓSITOS E HANGARES]
 * O construtor de ScriptDepotList preenche a lista herdada de ScriptList com os
 * índices de ladrilho (.base()) dos depósitos pertencentes à empresa atual (ou
 * de todas as empresas, quando em modo Deity).
 *
 * Pontos interessantes de arquitetura e C++:
 * - Assimetria do modelo de dados do OpenTTD: depósitos rodoviários, ferroviários
 *   e navais ficam no pool global Depot (percorrido com Depot::Iterate()), mas
 *   hangares de aeronaves fazem parte da estrutura Airport de cada Station
 *   (percorrido com Station::Iterate()), exigindo um ramo dedicado no switch.
 * - Range-based for sobre pools do motor: evita índices manuais e pula slots
 *   vazios automaticamente.
 * - EnforceDeityOrCompanyModeValid_Void(): macro de pré-condição para funções
 *   sem retorno (como construtores), abortando a população da lista com segurança
 *   se o contexto de empresa for inválido.
 */

ScriptDepotList::ScriptDepotList(ScriptTile::TransportType transport_type)
{
	EnforceDeityOrCompanyModeValid_Void();
	::TileType tile_type;
	switch (transport_type) {
		default: return;

		case ScriptTile::TRANSPORT_ROAD:  tile_type = ::TileType::Road; break;
		case ScriptTile::TRANSPORT_RAIL:  tile_type = ::TileType::Railway; break;
		case ScriptTile::TRANSPORT_WATER: tile_type = ::TileType::Water; break;

		case ScriptTile::TRANSPORT_AIR: {
			/* Hangars are not seen as real depots by the depot code. */
			bool is_deity = ScriptCompanyMode::IsDeity();
			::CompanyID owner = ScriptObject::GetCompany();
			for (const Station *st : Station::Iterate()) {
				if (is_deity || st->owner == owner) {
					for (uint i = 0; i < st->airport.GetNumHangars(); i++) {
						this->AddItem(st->airport.GetHangarTile(i).base());
					}
				}
			}
			return;
		}
	}

	/* Handle 'standard' depots. */
	bool is_deity = ScriptCompanyMode::IsDeity();
	::CompanyID owner = ScriptObject::GetCompany();
	for (const Depot *depot : Depot::Iterate()) {
		if ((is_deity || ::GetTileOwner(depot->xy) == owner) && ::IsTileType(depot->xy, tile_type)) this->AddItem(depot->xy.base());
	}
}
