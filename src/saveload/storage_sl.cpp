/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file storage_sl.cpp Code handling saving and loading of persistent storages. */

#include "../stdafx.h"

#include "saveload.h"
#include "compat/storage_sl_compat.h"

#include "../newgrf_storage.h"

#include "../safeguards.h"

/* [ESTUDO - ARRAYS DE TAMANHO FIXO VERSIONADOS E REGISTRADORES NEWGRF (CHUNK PSAC)]
 * NewGRFs (mods de indústrias, cidades e objetos) podem manter registradores persistentes
 * entre execuções da partida através da classe de pool `PersistentStorage`.
 * - `_storage_desc` demonstra `SaveLoad::Variable<VarFileType::Label>` (identificador
 *   `GrfID` de 4 bytes) e `SaveLoad::Array<VarFileType::U32, N>`, ilustrando como um
 *   array de tamanho fixo cresce de 16 para 256 elementos em `ExtendPersistentStorage`
 *   usando parâmetros de template não-tipo (`16` vs `256`) e faixas de versão.
 * - `PSACChunkHandler` (`ChunkType::Table`) instancia slots preservando índices via
 *   `PersistentStorage::CreateAtIndex(...)` e `SlCompatTableHeader`.
 * - Em `Save()`, chama `ps->ClearChanges()` antes de serializar, descartando o estado
 *   temporário de rollback/diff de transações NewGRF para persistir apenas o valor consolidado.
 */

/** Description of the data to save and load in #PersistentStorage. */
static const SaveLoad _storage_desc[] = {
	SaveLoad::Variable<VarFileType::Label>("grfid", SLE_OBJECT_ADDRESS(PersistentStorage, grfid), SaveLoadVersion::MultipleRoadStops),
	SaveLoad::Array<VarFileType::U32, 16>("storage", SLE_OBJECT_ADDRESS(PersistentStorage, storage), SaveLoadVersion::PersistentStoragePool, SaveLoadVersion::ExtendPersistentStorage),
	SaveLoad::Array<VarFileType::U32, 256>("storage", SLE_OBJECT_ADDRESS(PersistentStorage, storage), SaveLoadVersion::ExtendPersistentStorage),
};

/** Persistent storage data. */
struct PSACChunkHandler : ChunkHandler {
	PSACChunkHandler() : ChunkHandler("PSAC", ChunkType::Table) {}

	void Load() const override
	{
		const std::vector<SaveLoad> slt = SlCompatTableHeader(_storage_desc, _storage_sl_compat);

		int index;

		while ((index = SlIterateArray()) != -1) {
			assert(PersistentStorage::CanAllocateItem());
			PersistentStorage *ps = PersistentStorage::CreateAtIndex(PersistentStorageID(index), GrfID{}, GrfSpecFeature::Invalid, TileIndex{});
			SlObject(ps, slt);
		}
	}

	void Save() const override
	{
		SlTableHeader(_storage_desc);

		/* Write the industries */
		for (PersistentStorage *ps : PersistentStorage::Iterate()) {
			ps->ClearChanges();
			SlSetArrayIndex(ps->index);
			SlObject(ps, _storage_desc);
		}
	}
};

static const PSACChunkHandler PSAC;
static const ChunkHandlerRef persistent_storage_chunk_handlers[] = {
	PSAC,
};

extern const ChunkHandlerTable _persistent_storage_chunk_handlers(persistent_storage_chunk_handlers);
