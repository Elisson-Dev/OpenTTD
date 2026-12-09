/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file airport_sl.cpp Code handling saving and loading airport ids. */

#include "../stdafx.h"

#include "saveload.h"
#include "newgrf_sl.h"

#include "../safeguards.h"

/* [ESTUDO - REUTILIZAÇÃO DE CHUNK HANDLERS PARA NEWGRF]
 * Este arquivo demonstra como o subsistema de saveload evita duplicação de código
 * ao salvar e carregar mapeamentos de IDs de NewGRFs de aeroportos (APID) e tiles
 * de aeroporto (ATID).
 * - Herança especializada: APIDChunkHandler e ATIDChunkHandler herdam de
 *   NewGRFMappingChunkHandler, precisando apenas informar o código de 4 caracteres
 *   do chunk e a referência ao gerenciador correspondente (_airport_mngr / _airporttile_mngr).
 * - Encapsulamento e registro: as instâncias concretas (ATID, APID) são static const
 *   (visíveis apenas nesta unidade de tradução) e expostas ao motor central somente por
 *   meio da tabela imutável extern const ChunkHandlerTable _airport_chunk_handlers.
 */

struct APIDChunkHandler : NewGRFMappingChunkHandler {
	APIDChunkHandler() : NewGRFMappingChunkHandler("APID", _airport_mngr) {}
};

struct ATIDChunkHandler : NewGRFMappingChunkHandler {
	ATIDChunkHandler() : NewGRFMappingChunkHandler("ATID", _airporttile_mngr) {}
};

static const ATIDChunkHandler ATID;
static const APIDChunkHandler APID;
static const ChunkHandlerRef airport_chunk_handlers[] = {
	ATID,
	APID,
};

extern const ChunkHandlerTable _airport_chunk_handlers(airport_chunk_handlers);
