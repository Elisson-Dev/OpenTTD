/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file group_sl_compat.h Loading of group chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_GROUP_H
#define SAVELOAD_COMPAT_GROUP_H

#include "../saveload.h"

/*
 * [ESTUDO - HIERARQUIA POR `parent` E ELIMINACAO DE DADOS DERIVADOS EM GRUPOS]
 * Grupos de veiculos (`Group`) permitem organizar frotas em arvore (grupos e subgrupos) e
 * aplicar esquemas de pintura proprios (`livery.in_use`, `livery.colour1`, `livery.colour2`).
 * - Arvore achatada em pool: em vez de serializar nos recursivamente, cada grupo grava apenas
 *   o identificador do pai (`"parent"`). Isso evita estouro de pilha na serializacao e simplifica
 *   a reconstrucao da hierarquia na fase pos-carregamento.
 * - `SLC_NULL(2, MinVersion, VehicleCentreAndZPos)`: pula 2 bytes de uma antiga contagem de
 *   veiculos armazenada em disco. Como dados derivados (redundantes) tendem a dessincronizar,
 *   o OpenTTD moderno recalcula esses contadores a partir dos veiculos carregados.
 * - Struct composta achatada: os membros de `Livery` aparecem com notacao pontuada no mesmo
 *   array `const SaveLoadCompat`, resolvidos por nome em `SlCompatTableHeader()`.
 */
/** Original field order for _group_desc. */
const SaveLoadCompat _group_sl_compat[] = {
	SLC_VAR("name"),
	SLC_NULL(2, SaveLoadVersion::MinVersion, SaveLoadVersion::VehicleCentreAndZPos),
	SLC_VAR("owner"),
	SLC_VAR("vehicle_type"),
	SLC_VAR("flags"),
	SLC_VAR("livery.in_use"),
	SLC_VAR("livery.colour1"),
	SLC_VAR("livery.colour2"),
	SLC_VAR("parent"),
};

#endif /* SAVELOAD_COMPAT_GROUP_H */
