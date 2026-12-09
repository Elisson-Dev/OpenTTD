/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai_sl_compat.h Loading for ai chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_AI_H
#define SAVELOAD_COMPAT_AI_H

#include "../saveload.h"

/* [ESTUDO - TABELA DE COMPATIBILIDADE POSICIONAL PARA CHUNKS DE IA]
 * Antes da introdução dos cabeçalhos tabulares autodescritivos (`TableChunks`),
 * o OpenTTD gravava os campos de cada struct em ordem posicional fixa, sem nomes
 * ou tipos embutidos no arquivo.
 * - Este cabeçalho congela a ordem histórica exata de `_ai_company_desc`
 *   (`name`, `settings`, `version`, `is_random`) usando a macro `SLC_VAR`, para
 *   que `SlCompatTableHeader` reconheça os campos ao abrir savegames antigos,
 *   permitindo que a ordem atual no `.cpp` evolua livremente.
 * - Em C++, variáveis `const` no escopo global possuem ligação interna (internal
 *   linkage) por padrão, evitando conflitos de símbolo ao incluir este arquivo.
 */

/** Original field order for _ai_company_desc. */
const SaveLoadCompat _ai_company_sl_compat[] = {
	SLC_VAR("name"),
	SLC_VAR("settings"),
	SLC_VAR("version"),
	SLC_VAR("is_random"),
};

#endif /* SAVELOAD_COMPAT_AI_H */
