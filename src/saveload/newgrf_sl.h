/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_sl.h Code handling saving and loading of NewGRF mappings. */

#ifndef SAVELOAD_NEWGRF_SL_H
#define SAVELOAD_NEWGRF_SL_H

#include "../newgrf_commons.h"
#include "saveload.h"

/* [ESTUDO - CLASSE BASE REUTILIZÁVEL COM REFERÊNCIA NÃO-PROPRIETÁRIA]
 * Este cabeçalho define NewGRFMappingChunkHandler, uma classe base intermediária
 * entre ChunkHandler e os handlers específicos de mapeamento NewGRF (como aeroportos
 * em airport_sl.cpp e objetos em object_sl.cpp).
 * - Injeção de dependência por referência: o membro OverrideManagerBase &mapping é
 *   vinculado na lista de inicialização do construtor (sem cópia e sem posse de
 *   memória), pois o gerenciador já vive durante toda a execução do programa.
 * - Redução de boilerplate: subclasses concretas fornecem apenas o ChunkId de 4
 *   caracteres e a referência ao seu OverrideManagerBase, herdando Save() e Load().
 */

/** Chunk handler for data of the OverrideManagerBase. */
struct NewGRFMappingChunkHandler : ChunkHandler {
	OverrideManagerBase &mapping; ///< The override manager to save/load.

	/**
	 * Create the handler.
	 * @param id The identifier of the chunk
	 * @param mapping The override manager to save/load.
	 */
	NewGRFMappingChunkHandler(ChunkId id, OverrideManagerBase &mapping) : ChunkHandler(id, ChunkType::Table), mapping(mapping) {}
	void Save() const override;
	void Load() const override;
};

#endif /* SAVELOAD_NEWGRF_SL_H */
