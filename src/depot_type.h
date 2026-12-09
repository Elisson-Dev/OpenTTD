/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file depot_type.h Header files for depots (not hangars). */

#ifndef DEPOT_TYPE_H
#define DEPOT_TYPE_H

#include "core/pool_type.hpp"

/* [ESTUDO - STRONG TYPEDEF COM PHANTOM TYPE E FORWARD DECLARATION]
 * Este cabeçalho leve (`*_type.h`) define a identidade e constantes básicas de `Depot`
 * sem expor a definição completa da classe, usando *forward declaration* (`struct Depot;`)
 * para evitar dependências circulares e acelerar a compilação.
 * O destaque de C++ moderno é `using DepotID = PoolID<uint16_t, struct DepotIDTag, 64000, 0xFFFF>;`:
 * - O parâmetro incompleto `struct DepotIDTag` aplica o idioma *Phantom Type* (tipo-tag),
 *   tornando `DepotID` um tipo distinto incompatível com `StationID` ou `uint16_t` puro,
 *   prevenindo trocas acidentais de índices em tempo de compilação.
 * - Os parâmetros não-tipo do template codificam o limite máximo do pool (`64000`) e o
 *   valor sentinela inválido (`0xFFFF`) com custo zero em execução.
 */

using DepotID = PoolID<uint16_t, struct DepotIDTag, 64000, 0xFFFF>; ///< Type for the unique identifier of depots.
struct Depot;

static const uint MAX_LENGTH_DEPOT_NAME_CHARS = 32; ///< The maximum length of a depot name in characters including '\0'

/** Minimal height for a bridge above any depot tile. */
static constexpr uint8_t MINIMAL_DEPOT_BRIDGE_HEIGHT = 3;

#endif /* DEPOT_TYPE_H */
