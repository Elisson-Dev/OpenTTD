/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file storage_sl_compat.h Loading of storage chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_STORAGE_H
#define SAVELOAD_COMPAT_STORAGE_H

#include "../saveload.h"

/* [ESTUDO - COMPATIBILIDADE DE SERIALIZACAO (STORAGE)]
 * Este cabecalho preserva a compatibilidade retroativa com savegames criados
 * antes da introducao de cabecalhos de tabela autodescritivos (table headers)
 * no sistema saveload do OpenTTD. Em versoes antigas, os campos eram gravados
 * apenas por ordem posicional, sem registrar seus nomes no arquivo.
 *
 * Em C++, o array constante `_storage_sl_compat[]` (de tamanho deduzido pelo
 * compilador) armazena metadados estaticos do tipo `SaveLoadCompat`. A macro
 * `SLC_VAR("nome")` associa cada posicao historica ao campo correspondente em
 * `_storage_desc` (`grfid` e `storage`, usados no armazenamento persistente de
 * NewGRFs). Essa abordagem declarativa (data-driven) desacopla o formato legado
 * em disco da organizacao atual das structs em memoria.
 */

/** Original field order for _storage_desc. */
const SaveLoadCompat _storage_sl_compat[] = {
	SLC_VAR("grfid"),
	SLC_VAR("storage"),
};

#endif /* SAVELOAD_COMPAT_STORAGE_H */
