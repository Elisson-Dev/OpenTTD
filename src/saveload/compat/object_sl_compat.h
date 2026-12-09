/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file object_sl_compat.h Loading of object chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_OBJECT_H
#define SAVELOAD_COMPAT_OBJECT_H

#include "../saveload.h"

/*
 * [ESTUDO - ACHATAMENTO DE VALUE OBJECT (`TileArea`) EM OBJETOS DO MAPA]
 * Objetos (`Object`) representam estruturas nao-transportadoras espalhadas pelo mapa, como
 * farois, antenas de transmissao, sedes de empresas e construcoes decorativas NewGRF.
 * - Value Object achatado: o retangulo de ocupacao (`TileArea location`) e serializado em tres
 *   campos consecutivos com notacao pontuada (`"location.tile"`, `"location.w"`, `"location.h"`),
 *   reconstruindo o sub-objeto em memoria sem exigir um handler aninhado separado.
 * - Sem `SLC_NULL`: o sistema de `Object` substituiu os antigos "unmovables" ja com um modelo
 *   de dados consolidado, mantendo a ordem fixa de 8 campos ate `SaveLoadVersion::TableChunks`.
 * - Como nas demais tabelas `compat`, o array `const SaveLoadCompat[]` e convertido em
 *   `std::span<const SaveLoadCompat>` (C++20) ao montar a tabela de leitura retroativa.
 */
/** Original field order for _object_desc. */
const SaveLoadCompat _object_sl_compat[] = {
	SLC_VAR("location.tile"),
	SLC_VAR("location.w"),
	SLC_VAR("location.h"),
	SLC_VAR("town"),
	SLC_VAR("build_date"),
	SLC_VAR("colour"),
	SLC_VAR("view"),
	SLC_VAR("type"),
};

#endif /* SAVELOAD_COMPAT_OBJECT_H */
