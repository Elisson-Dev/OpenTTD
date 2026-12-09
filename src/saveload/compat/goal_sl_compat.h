/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file goal_sl_compat.h Loading of goal chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_GOAL_H
#define SAVELOAD_COMPAT_GOAL_H

#include "../saveload.h"

/*
 * [ESTUDO - REFERENCIA POLIMORFICA LEVE (`type` + `dst`) E TABELA SEM LACUNAS]
 * Este header descreve o layout legado do chunk de metas (`Goal`) criadas por Game Scripts,
 * vinculadas a uma empresa especifica ou globais (`"company"`), com texto, progresso e conclusao.
 * - Polimorfismo sem heranca virtual: o par `"type"` + `"dst"` implementa uma referencia
 *   etiquetada (tagged ID) — dependendo de `type`, o inteiro `dst` identifica uma cidade,
 *   industria, estacao, empresa ou tile, evitando ponteiros polimorficos e vtables no pool.
 * - Ausencia de `SLC_NULL`: diferentemente de chunks herdados do Transport Tycoon Deluxe original,
 *   `Goal` nasceu em uma fase madura do OpenTTD e manteve seu conjunto de campos estavel ate
 *   `SaveLoadVersion::TableChunks`, preservando esta tabela enxuta com 6 entradas `SLC_VAR`.
 * - Include guards tradicionais (`#ifndef`/`#define`) garantem inclusao idempotente em C++.
 */
/** Original field order for _goals_desc. */
const SaveLoadCompat _goals_sl_compat[] = {
	SLC_VAR("company"),
	SLC_VAR("type"),
	SLC_VAR("dst"),
	SLC_VAR("text"),
	SLC_VAR("progress"),
	SLC_VAR("completed"),
};

#endif /* SAVELOAD_COMPAT_GOAL_H */
