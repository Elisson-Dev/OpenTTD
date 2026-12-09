/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file oldloader.h Declarations of structures and functions used in loader of old savegames. */

#ifndef OLDLOADER_H
#define OLDLOADER_H

/* [ESTUDO - CARREGADOR BINÁRIO DECLARATIVO DE SAVEGAMES LEGADOS (TTO/TTD)]
 * Este cabeçalho define a infraestrutura para ler savegames binários originais
 * do Transport Tycoon (TTO), Transport Tycoon Deluxe (TTD) e TTDPatch.
 * - `LoadgameState` encapsula o estado de leitura em buffer (`std::array`) e a
 *   posse opcional do arquivo (`std::optional<FileHandle>`), decodificando RLE
 *   byte a byte via `ReadByte` e montando inteiros little-endian (`ReadUint16`/`32`).
 * - `OldChunkType` usa um `enum : uint32_t` tratado como bitmask (`DECLARE_ENUM_AS_BIT_SET`)
 *   para empacotar em 32 bits: modo de operação, filtro TTD/TTO, tipo em memória
 *   (`OC_VAR_*`) e tipo no disco (`OC_FILE_*`), permitindo conversões automáticas
 *   (ex.: `OC_TILE` lê 16 bits do arquivo e grava em `uint32_t` na memória).
 * - Padrão Data-Driven / Tabela de Descritores: `OldChunks` + macros `OCL_*` descrevem
 *   o layout binário de structs. Note em `OCL_SVAR` o uso de uma lambda sem captura
 *   convertida para ponteiro de função (`OffsetProc*`) com `std::addressof` e
 *   `static_cast`, evitando `offsetof` em tipos C++ não-standard-layout.
 */

static const uint BUFFER_SIZE = 4096;
static const uint OLD_MAP_SIZE = 256;

struct LoadgameState {
	std::optional<FileHandle> file;

	uint chunk_size = 0;

	bool decoding = false;
	uint8_t decode_char = 0;

	uint buffer_count = 0;
	uint buffer_cur = 0;
	std::array<uint8_t, BUFFER_SIZE> buffer{};

	uint total_read = 0;

	uint8_t vehicle_multiplier = 1; ///< TTDPatch vehicle multiplier
	std::vector<StringID> vehicle_names;
};

/** OldChunk-Type. */
enum OldChunkType : uint32_t {
	OC_SIMPLE    = 0,
	OC_NULL      = 1,
	OC_CHUNK     = 2,
	OC_ASSERT    = 3,
	/* 4 bits allocated (16 max) */

	OC_TTD       = 1 << 4, ///< chunk is valid ONLY for TTD savegames
	OC_TTO       = 1 << 5, ///< -//- TTO (default is neither of these)
	/* 4 bits allocated */

	OC_VAR_I8    = 1 << 8,
	OC_VAR_U8    = 2 << 8,
	OC_VAR_I16   = 3 << 8,
	OC_VAR_U16   = 4 << 8,
	OC_VAR_I32   = 5 << 8,
	OC_VAR_U32   = 6 << 8,
	OC_VAR_I64   = 7 << 8,
	OC_VAR_U64   = 8 << 8,
	/* 8 bits allocated (256 max) */

	OC_FILE_I8   = 1 << 16,
	OC_FILE_U8   = 2 << 16,
	OC_FILE_I16  = 3 << 16,
	OC_FILE_U16  = 4 << 16,
	OC_FILE_I32  = 5 << 16,
	OC_FILE_U32  = 6 << 16,
	/* 8 bits allocated (256 max) */

	OC_INT8      = OC_VAR_I8   | OC_FILE_I8,
	OC_UINT8     = OC_VAR_U8   | OC_FILE_U8,
	OC_INT16     = OC_VAR_I16  | OC_FILE_I16,
	OC_UINT16    = OC_VAR_U16  | OC_FILE_U16,
	OC_INT32     = OC_VAR_I32  | OC_FILE_I32,
	OC_UINT32    = OC_VAR_U32  | OC_FILE_U32,

	OC_TILE      = OC_VAR_U32  | OC_FILE_U16,

	OC_END       = 0, ///< End of the whole chunk, all 32 bits set to zero
};

DECLARE_ENUM_AS_BIT_SET(OldChunkType)

typedef bool OldChunkProc(LoadgameState &ls, int num);
typedef void *OffsetProc(void *base);

struct OldChunks {
	OldChunkType type;   ///< Type of field
	uint32_t amount;       ///< Amount of fields

	void *ptr;           ///< Pointer where to save the data (takes precedence over #offset)
	OffsetProc *offset;  ///< Pointer to function that returns the actual memory address of a member (ignored if #ptr is not nullptr)
	OldChunkProc *proc;  ///< Pointer to function that is called with OC_CHUNK
};

extern uint _bump_assert_value;
uint8_t ReadByte(LoadgameState &ls);
bool LoadChunk(LoadgameState &ls, void *base, const OldChunks *chunks);

bool LoadTTDMain(LoadgameState &ls);
bool LoadTTOMain(LoadgameState &ls);

inline uint16_t ReadUint16(LoadgameState &ls)
{
	uint8_t x = ReadByte(ls);
	return x | ReadByte(ls) << 8;
}

inline uint32_t ReadUint32(LoadgameState &ls)
{
	uint16_t x = ReadUint16(ls);
	return x | ReadUint16(ls) << 16;
}

/** Load 'type' to offset 'offset' in a struct of type 'base', which must also be given via base in LoadChunk() as real pointer. */
#define OCL_SVAR(type, base, offset)         { type,                 1, nullptr, [] (void *b) -> void * { return std::addressof(static_cast<base *>(b)->offset); }, nullptr }
/** Load 'type' to a global var. */
#define OCL_VAR(type, amount, pointer)       { type,            amount, pointer, nullptr, nullptr }
/** Every struct must end with this. */
#define OCL_END()                            { OC_END,               0, nullptr, nullptr, nullptr }
#define OCL_CNULL(type, amount)              { OC_NULL | type,  amount, nullptr, nullptr, nullptr }
#define OCL_CCHUNK(type, amount, proc)       { OC_CHUNK | type, amount, nullptr, nullptr, proc }
/** To check if we are really at the place we expect to be.. because old savegames are too binary to be sure ;) */
#define OCL_ASSERT(type, size)               { OC_ASSERT | type,     1, (void *)(size_t)size, nullptr, nullptr }
/** Read 'amount' of bytes and send them to /dev/null or something. */
#define OCL_NULL(amount)        OCL_CNULL(OldChunkType{}, amount)
/** Load another proc to load a part of the savegame, 'amount' times. */
#define OCL_CHUNK(amount, proc) OCL_CCHUNK(OldChunkType{}, amount, proc)

#endif /* OLDLOADER_H */
