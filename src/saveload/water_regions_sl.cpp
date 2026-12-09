/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file water_regions_sl.cpp Handles saving and loading of water region data. */

#include "../stdafx.h"

#include "saveload.h"

#include "../safeguards.h"

/* [ESTUDO - PADRÃO TOMBSTONE (DEPRECAÇÃO SEGURA DE CHUNK EM SAVEGAMES)]
 * Quando uma estrutura passa a ser calculada sob demanda em memória em vez de salva
 * em disco (caso das Water Regions usadas no pathfinding naval), não basta apagar
 * seu chunk handler — savegames antigos ainda contêm o bloco `"WRGN"` no arquivo.
 * - `WaterRegionChunkHandler` adota o padrão Tombstone / No-Op Reader: registra-se
 *   com `ChunkType::ReadOnly` (nunca grava nada em novos saves) e sobrescreve apenas
 *   `Load()`, que lê o cabeçalho vazio (`SlTableHeader({})`) e descarta todo o corpo
 *   do array via `SlSkipArray()`.
 * - Arquiteturalmente, isso preserva 100% de retrocompatibilidade de leitura mantendo
 *   o código mínimo e completamente desacoplado da implementação atual de Water Regions.
 */

extern void SlSkipArray();

/** Water Region savegame data is no longer used, but still needed for old savegames to load without errors. */
struct WaterRegionChunkHandler : ChunkHandler {
	WaterRegionChunkHandler() : ChunkHandler("WRGN", ChunkType::ReadOnly)
	{}

	void Load() const override
	{
		SlTableHeader({});
		SlSkipArray();
	};
};

static const WaterRegionChunkHandler WRGN;
static const ChunkHandlerRef water_region_chunk_handlers[] = { WRGN };
extern const ChunkHandlerTable _water_region_chunk_handlers(water_region_chunk_handlers);
