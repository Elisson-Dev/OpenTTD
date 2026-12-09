/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file subsidy_sl.cpp Code handling saving and loading of subsidies. */

#include "../stdafx.h"

#include "saveload.h"
#include "compat/subsidy_sl_compat.h"

#include "../subsidy_base.h"

#include "../safeguards.h"

/* [ESTUDO - SERIALIZAÇÃO DE SUB-STRUCTS E AMPLIAÇÃO DE TIPOS POR VERSÃO (CHUNK SUBS)]
 * Subsídios econômicos (`Subsidy`) conectam uma origem e um destino para incentivar
 * rotas de carga; este módulo implementa sua persistência completa no chunk `SUBS`:
 * - `_subsidies_desc` evidencia que `SLE_OBJECT_ADDRESS` funciona também com campos
 *   aninhados de sub-estruturas (`src.type`, `src.id`, `dst.type`, `dst.id`), preservando
 *   a composição limpa em memória sem achatação artificial na classe `Subsidy`.
 * - O esquema acomoda duas evoluções de largura inteira sem quebrar saves antigos:
 *   `remaining` cresceu de `U8` para `U16` (`CustomSubsidyDuration`) e `src`/`dst`
 *   de `U8` para `U16` (`BigMap`), além de novos campos (`awarded`, `src_type`, `dst_type`).
 * - `SUBSChunkHandler` (`ChunkType::Table`) exemplifica o padrão mínimo idiomático de
 *   um pool tabular: `SlTableHeader` + `Subsidy::Iterate()` em `Save()`, e
 *   `SlCompatTableHeader` + `Subsidy::CreateAtIndex(SubsidyID(index))` em `Load()`.
 */

static const SaveLoad _subsidies_desc[] = {
	SaveLoad::Variable<VarFileType::U8>("cargo_type", SLE_OBJECT_ADDRESS(Subsidy, cargo_type)),
	SaveLoad::Variable<VarFileType::U8>("remaining", SLE_OBJECT_ADDRESS(Subsidy, remaining), SaveLoadVersion::MinVersion, SaveLoadVersion::CustomSubsidyDuration),
	SaveLoad::Variable<VarFileType::U16>("remaining", SLE_OBJECT_ADDRESS(Subsidy, remaining), SaveLoadVersion::CustomSubsidyDuration),
	SaveLoad::Variable<VarFileType::U8>("awarded", SLE_OBJECT_ADDRESS(Subsidy, awarded), SaveLoadVersion::RemoveSubsidyStationBinding),
	SaveLoad::Variable<VarFileType::U8>("src_type", SLE_OBJECT_ADDRESS(Subsidy, src.type), SaveLoadVersion::RemoveSubsidyStationBinding),
	SaveLoad::Variable<VarFileType::U8>("dst_type", SLE_OBJECT_ADDRESS(Subsidy, dst.type), SaveLoadVersion::RemoveSubsidyStationBinding),
	SaveLoad::Variable<VarFileType::U8>("src", SLE_OBJECT_ADDRESS(Subsidy, src.id), SaveLoadVersion::MinVersion, SaveLoadVersion::BigMap),
	SaveLoad::Variable<VarFileType::U16>("src", SLE_OBJECT_ADDRESS(Subsidy, src.id), SaveLoadVersion::BigMap),
	SaveLoad::Variable<VarFileType::U8>("dst", SLE_OBJECT_ADDRESS(Subsidy, dst.id), SaveLoadVersion::MinVersion, SaveLoadVersion::BigMap),
	SaveLoad::Variable<VarFileType::U16>("dst", SLE_OBJECT_ADDRESS(Subsidy, dst.id), SaveLoadVersion::BigMap),
};

struct SUBSChunkHandler : ChunkHandler {
	SUBSChunkHandler() : ChunkHandler("SUBS", ChunkType::Table) {}

	void Save() const override
	{
		SlTableHeader(_subsidies_desc);

		for (Subsidy *s : Subsidy::Iterate()) {
			SlSetArrayIndex(s->index);
			SlObject(s, _subsidies_desc);
		}
	}

	void Load() const override
	{
		const std::vector<SaveLoad> slt = SlCompatTableHeader(_subsidies_desc, _subsidies_sl_compat);

		int index;
		while ((index = SlIterateArray()) != -1) {
			Subsidy *s = Subsidy::CreateAtIndex(SubsidyID(index));
			SlObject(s, slt);
		}
	}
};

static const SUBSChunkHandler SUBS;
static const ChunkHandlerRef subsidy_chunk_handlers[] = {
	SUBS,
};

extern const ChunkHandlerTable _subsidy_chunk_handlers(subsidy_chunk_handlers);
