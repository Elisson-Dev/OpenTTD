/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cheat_sl_compat.h Loading for cheat chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_CHEAT_H
#define SAVELOAD_COMPAT_CHEAT_H

#include "../saveload.h"

/*
 * [ESTUDO - ACHATAMENTO DE STRUCTS E ESPACAMENTO BINARIO EM CHEATS]
 * No OpenTTD, cada trapaca (`Cheat`) possui dois campos (`been_used` e `value`). Para manter
 * compatibilidade com savegames anteriores a `SaveLoadVersion::TableChunks`, esta tabela
 * lista os campos aninhados de forma achatada com notacao pontuada (ex.: `"money.value"`).
 * - Por que pares de `SLC_NULL(1, ...)`? Trapacas removidas ao longo da historia do jogo
 *   ocupavam dois campos no fluxo binario antigo; manter dois registros nulos garante que
 *   o parser (`Load_CHTS()`) avance exatamente o mesmo numero de entradas na leitura legada.
 * - Ligacao interna (`const` em escopo de namespace): em C++, arrays `const` sem `extern`
 *   possuem ligacao interna por padrao, permitindo declarar tabelas de metadados em headers
 *   especificos de compatibilidade incluidos apenas pelo respectivo `*_sl.cpp`.
 */
/** Original field order for _cheats_desc. */
const SaveLoadCompat _cheats_sl_compat[] = {
	SLC_VAR("magic_bulldozer.been_used"),
	SLC_VAR("magic_bulldozer.value"),
	SLC_VAR("switch_company.been_used"),
	SLC_VAR("switch_company.value"),
	SLC_VAR("money.been_used"),
	SLC_VAR("money.value"),
	SLC_VAR("crossing_tunnels.been_used"),
	SLC_VAR("crossing_tunnels.value"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks), // Need to be two NULL fields. See Load_CHTS().
	SLC_VAR("no_jetcrash.been_used"),
	SLC_VAR("no_jetcrash.value"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks), // Need to be two NULL fields. See Load_CHTS().
	SLC_VAR("change_date.been_used"),
	SLC_VAR("change_date.value"),
	SLC_VAR("setup_prod.been_used"),
	SLC_VAR("setup_prod.value"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::TableChunks), // Need to be two NULL fields. See Load_CHTS().
	SLC_VAR("edit_max_hl.been_used"),
	SLC_VAR("edit_max_hl.value"),
};

#endif /* SAVELOAD_COMPAT_CHEAT_H */
