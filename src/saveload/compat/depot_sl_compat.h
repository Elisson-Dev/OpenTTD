/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot_sl_compat.h Loading for depot chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_DEPOT_H
#define SAVELOAD_COMPAT_DEPOT_H

#include "../saveload.h"

/*
 * [ESTUDO - ARRAYS DE TAMANHO DEDUZIDO, `std::span` E MIGRACAO DE REFERENCIAS]
 * Esta tabela registra a sequencia exata em que os atributos de `Depot` (depositos de trens,
 * veiculos rodoviarios e navios) eram serializados antes da introducao de tabelas autodescritivas.
 * - Deducao de tamanho de array C++: `const SaveLoadCompat _depot_sl_compat[]` deixa o
 *   compilador calcular a extensao exata; ao ser passado para `SaveLoadCompatTable`
 *   (`std::span<const SaveLoadCompat>`, C++20), o array decai com seguranca preservando
 *   ponteiro e tamanho sem copiar elementos nem depender de sentinela nula ao final.
 * - Coexistencia de versoes: note `town_index` (indice antigo) ao lado de `town` (referencia
 *   moderna de pool). O descritor `_depot_desc` usa intervalos de versao para ativar apenas o
 *   campo valido para o savegame carregado, evitando codigo condicional espalhado no parser.
 */
/** Original field order for _depot_desc. */
const SaveLoadCompat _depot_sl_compat[] = {
	SLC_VAR("xy"),
	SLC_VAR("town_index"),
	SLC_VAR("town"),
	SLC_VAR("town_cn"),
	SLC_VAR("name"),
	SLC_VAR("build_date"),
};

#endif /* SAVELOAD_COMPAT_DEPOT_H */
