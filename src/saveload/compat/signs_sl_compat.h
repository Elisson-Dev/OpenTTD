/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signs_sl_compat.h Loading of signs chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_SIGNS_H
#define SAVELOAD_COMPAT_SIGNS_H

#include "../saveload.h"

/*
 * [ESTUDO - EVOLUCAO APPEND-ONLY EM FORMATOS BINARIOS POSICIONAIS (SINAIS)]
 * Placas de texto colocadas no mapa (`Sign`) possuem apenas cinco atributos serializados, mas
 * a ordem dos campos revela uma licao classica de evolucao de formatos binarios:
 * - Por que `"z"` (altitude) aparece DEPOIS de `"owner"`, separado de `"x"` e `"y"`?
 *   Em versoes antigas, placas guardavam apenas coordenadas 2D e dono. Quando a coordenada
 *   vertical `"z"` foi adicionada em um formato posicional (pre-`TableChunks`), anexa-la ao
 *   final do registro (padrao append-only) evitou deslocar os offsets de todos os campos
 *   anteriores, simplificando a leitura retroativa.
 * - Com `SaveLoadVersion::TableChunks`, a ordem em disco tornou-se irrelevante; este array
 *   `const SaveLoadCompat` existe unicamente para traduzir savegames pre-cabecalho.
 */
/** Original field order for _sign_desc. */
const SaveLoadCompat _sign_sl_compat[] = {
	SLC_VAR("name"),
	SLC_VAR("x"),
	SLC_VAR("y"),
	SLC_VAR("owner"),
	SLC_VAR("z"),
};

#endif /* SAVELOAD_COMPAT_SIGNS_H */
