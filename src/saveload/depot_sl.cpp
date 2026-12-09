/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot_sl.cpp Code handling saving and loading of depots. */

#include "../stdafx.h"

#include "saveload.h"
#include "compat/depot_sl_compat.h"

#include "../depot_base.h"
#include "../town.h"

#include "../safeguards.h"

static TownID _town_index;

/* [ESTUDO - VERSIONAMENTO DE TIPOS E REFERÊNCIAS ENTRE ENTIDADES]
 * Esta tabela de descritores ilustra duas técnicas essenciais de evolução de formato binário:
 * 1. Mudança de largura de tipo: o campo `xy` (coordenada no mapa) era salvo como `U16`
 *    (mapas pequenos) até `MultipleRoadStops` e passou a `U32` a partir dessa versão.
 * 2. Migração de índice para referência tipada: saves antigos gravavam `town_index` em uma
 *    variável global temporária (`SLE_GLOBAL_ADDRESS(_town_index)`), enquanto saves modernos
 *    usam `SaveLoad::Reference<SLRefType::Town>`, que serializa automaticamente o ponteiro
 *    `Depot::town` convertendo-o entre ID persistente e endereço de memória.
 */
static const SaveLoad _depot_desc[] = {
	SaveLoad::Variable<VarFileType::U16>("xy", SLE_OBJECT_ADDRESS(Depot, xy), SaveLoadVersion::MinVersion, SaveLoadVersion::MultipleRoadStops),
	SaveLoad::Variable<VarFileType::U32>("xy", SLE_OBJECT_ADDRESS(Depot, xy), SaveLoadVersion::MultipleRoadStops),
	SaveLoad::Variable<VarFileType::U16>("town_index", SLE_GLOBAL_ADDRESS(_town_index), SaveLoadVersion::MinVersion, SaveLoadVersion::UniqueDepotNames),
	SaveLoad::Reference<SLRefType::Town>("town", SLE_OBJECT_ADDRESS(Depot, town), SaveLoadVersion::UniqueDepotNames),
	SaveLoad::Variable<VarFileType::U16>("town_cn", SLE_OBJECT_ADDRESS(Depot, town_cn), SaveLoadVersion::UniqueDepotNames),
	SaveLoad::String("name", SLE_OBJECT_ADDRESS(Depot, name), {}, SaveLoadVersion::UniqueDepotNames),
	SaveLoad::Variable<VarFileType::I32>("build_date", SLE_OBJECT_ADDRESS(Depot, build_date), SaveLoadVersion::NewGRFDepotBuildDate),
};

struct DEPTChunkHandler : ChunkHandler {
	DEPTChunkHandler() : ChunkHandler("DEPT", ChunkType::Table) {}

	void Save() const override
	{
		SlTableHeader(_depot_desc);

		for (Depot *depot : Depot::Iterate()) {
			SlSetArrayIndex(depot->index);
			SlObject(depot, _depot_desc);
		}
	}

	void Load() const override
	{
		const std::vector<SaveLoad> slt = SlCompatTableHeader(_depot_desc, _depot_sl_compat);

		int index;

		while ((index = SlIterateArray()) != -1) {
			Depot *depot = Depot::CreateAtIndex(DepotID(index));
			SlObject(depot, slt);

			/* Set the town 'pointer' so we can restore it later. */
			if (IsSavegameVersionBefore(SaveLoadVersion::UniqueDepotNames)) depot->town = reinterpret_cast<Town *>(static_cast<size_t>(_town_index.base()));
		}
	}

	/* [ESTUDO - POOL DE ENTIDADES E RECONSTRUÇÃO DE PONTEIROS EM DUAS FASES]
	 * Depósitos vivem em um Pool indexado por `DepotID`: em `Save()`, iteramos com `Depot::Iterate()`
	 * salvando o índice de cada objeto; em `Load()`, recriamos cada instância na mesma posição via
	 * `Depot::CreateAtIndex(DepotID(index))`. Como os chunks do save podem ser carregados fora de
	 * ordem (ex.: depósitos antes das cidades), ponteiros para outras entidades só são resolvidos
	 * depois, em `FixPointers()`. Em saves antigos, `Load()` guarda temporariamente o inteiro
	 * `_town_index` dentro do ponteiro `depot->town` usando `reinterpret_cast` (conversão de bits
	 * de baixo nível), e `FixPointers()` converte esse ID de volta no ponteiro real via `Town::Get()`.
	 */
	void FixPointers() const override
	{
		for (Depot *depot : Depot::Iterate()) {
			SlObject(depot, _depot_desc);
			if (IsSavegameVersionBefore(SaveLoadVersion::UniqueDepotNames)) depot->town = Town::Get((size_t)depot->town);
		}
	}
};

static const DEPTChunkHandler DEPT;
static const ChunkHandlerRef depot_chunk_handlers[] = {
	DEPT,
};

extern const ChunkHandlerTable _depot_chunk_handlers(depot_chunk_handlers);
