/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file randomizer_sl.cpp Code handling saving and loading of script randomizers. */

#include "../stdafx.h"
#include "../script/api/script_object.hpp"
#include "saveload.h"
#include "saveload_internal.h"
#include "../safeguards.h"

/* [ESTUDO - PERSISTÊNCIA DE PRNG DETERMINÍSTICO PARA SCRIPTS (CHUNK SRND)]
 * No OpenTTD, a simulação (incluindo IAs e GameScripts) precisa ser 100% determinística
 * para evitar dessincronizações (desyncs) em partidas multiplayer e permitir reloads fiéis.
 * - `_randomizer_desc` mapeia os dois inteiros de 32 bits (`state[0]`, `state[1]`) que
 *   compõem o estado interno de `Randomizer` usando `SaveLoad::Variable<VarFileType::U32>`
 *   e a macro `SLE_OBJECT_ADDRESS` para obter o endereço do membro sem ponteiros crus manuais.
 * - `SRNDChunkHandler` segue o padrão Strategy/Template Method ao herdar de `ChunkHandler`
 *   com `ChunkType::Table` e sobrescrever `Save()` e `Load()` (`const override`).
 * - Em `Save()`/`Load()`, `SlTableHeader` grava/lê o esquema da tabela no savegame,
 *   enquanto `SlSetArrayIndex`/`SlIterateArray` associam cada registro ao respectivo `Owner`.
 * - Ao final, `ChunkHandlerRef` e `extern const ChunkHandlerTable` registram o handler
 *   no catálogo global de chunks de forma estática, sem alocação dinâmica na inicialização.
 */

static const SaveLoad _randomizer_desc[] = {
	SaveLoad::Variable<VarFileType::U32>("state[0]", SLE_OBJECT_ADDRESS(Randomizer, state[0])),
	SaveLoad::Variable<VarFileType::U32>("state[1]", SLE_OBJECT_ADDRESS(Randomizer, state[1])),
};

struct SRNDChunkHandler : ChunkHandler {
	SRNDChunkHandler() : ChunkHandler("SRND", ChunkType::Table)
	{}

	void Save() const override
	{
		SlTableHeader(_randomizer_desc);

		for (Owner owner = OWNER_BEGIN; owner < OWNER_END; ++owner) {
			SlSetArrayIndex(owner);
			SlObject(&ScriptObject::GetRandomizer(owner), _randomizer_desc);
		}
	}

	void Load() const override
	{
		SlTableHeader(_randomizer_desc);

		Owner index;
		while ((index = (Owner)SlIterateArray()) != (Owner)-1) {
			SlObject(&ScriptObject::GetRandomizer(index), _randomizer_desc);
		}
	}
};

static const SRNDChunkHandler SRND;
static const ChunkHandlerRef randomizer_chunk_handlers[] = {
	SRND,
};

extern const ChunkHandlerTable _randomizer_chunk_handlers(randomizer_chunk_handlers);
