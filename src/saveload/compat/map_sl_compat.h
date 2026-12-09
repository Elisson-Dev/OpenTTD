/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file map_sl_compat.h Loading for map chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_MAP_H
#define SAVELOAD_COMPAT_MAP_H

#include "../saveload.h"

/*
 * [ESTUDO - METADADOS DO MAPA E ARQUITETURA PLANAR (STRUCTURE OF ARRAYS)]
 * Este header preserva a ordem legada do chunk `MAPS`, que contem apenas `dim_x` e `dim_y`
 * (dimensoes do mapa em tiles, sempre potencias de 2).
 * - Por que o chunk principal do mapa tem apenas dois campos? No OpenTTD, os dados dos tiles
 *   nao sao gravados como um unico array de structs intercaladas (AoS), mas divididos em varios
 *   chunks planares separados (`MAPT`, `MAPO`, `MAP2`..`MAP8` — padrao Structure of Arrays).
 *   Essa separacao agrupa bytes semelhantes em sequencia, multiplicando a taxa de compressao
 *   (zlib/lzma) dos savegames!
 * - `MAPS` precisa ser lido primeiro para alocar a memoria de `dim_x * dim_y` tiles antes que
 *   os chunks de camadas sejam decodificados. `const SaveLoadCompat` garante integracao direta
 *   com `SlCompatTableHeader()` sem custos de alocacao dinamica.
 */
/** Original field order for _map_desc. */
const SaveLoadCompat _map_sl_compat[] = {
	SLC_VAR("dim_x"),
	SLC_VAR("dim_y"),
};

#endif /* SAVELOAD_COMPAT_MAP_H */
