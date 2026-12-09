/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signs_type.h Types related to signs. */

#ifndef SIGNS_TYPE_H
#define SIGNS_TYPE_H

#include "core/pool_type.hpp"

/* [ESTUDO - TIPAGEM FORTE (STRONG TYPING) COM POOLID E TAG STRUCT]
 * Este cabecalho leve define os tipos basicos do subsistema de placas sem expor a
 * definicao completa de `struct Sign` (apenas forward declaration).
 *
 * Conceitos de C++ moderno em destaque:
 * - Type alias com `using` + Phantom/Tag Type (`struct SignIDTag`): `PoolID` encapsula
 *   um `uint16_t` com capacidade maxima (`64000`) e sentinela invalido (`0xFFFF`).
 *   A tag `SignIDTag` cria um tipo distinto em tempo de compilacao, impedindo que um
 *   `SignID` seja passado por engano onde se espera `TownID` ou `VehicleID` — sem
 *   nenhum custo extra de memoria ou CPU (zero-cost abstraction).
 */

/** The type of the IDs of signs. */
using SignID = PoolID<uint16_t, struct SignIDTag, 64000, 0xFFFF>;

struct Sign;

static const uint MAX_LENGTH_SIGN_NAME_CHARS = 32; ///< The maximum length of a sign name in characters including '\0'

#endif /* SIGNS_TYPE_H */
