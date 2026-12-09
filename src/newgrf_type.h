/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_type.h Commonly used types for the NewGRF implementation. */

/*
 * [ESTUDO - ARQUITETURA: O que é um NewGRF (Sistema de Mods do OpenTTD)?]
 * **NewGRF** (*New Graphics Resource File*) é o sistema oficial de mods/plugins
 * do OpenTTD. Um único arquivo `.grf` binário pode adicionar ou substituir trens,
 * navios, aviões, estações, indústrias, tipos de carga, casas, trilhos, sons e
 * até regras de simulação — tudo rodando de forma determinística no multiplayer!
 *
 * Neste arquivo mínimo de tipos base:
 * - `GrfID` é um identificador único de 4 bytes (ex: `"OTTD"` ou `0x4454544F`)
 *   criado via `Label<struct GrfIDTag>` (um *Strong Typedef* com struct-tag):
 *   impede misturar um `GrfID` com um `CargoLabel` ou `RailTypeLabel`, mesmo
 *   que todos tenham 4 bytes internamente!
 * - `INVALID_GRFID` usa uma string literal com escapes hexadecimais `"\xFF\xFF\xFF\xFF"`
 *   como valor sentinela para "nenhum NewGRF".
 */

#ifndef NEWGRF_TYPE_H
#define NEWGRF_TYPE_H

#include "core/label_type.hpp"

struct GRFConfig;

using GrfID = Label<struct GrfIDTag>; ///< The unique identifier of a NewGRF.

static const GrfID INVALID_GRFID{"\xFF\xFF\xFF\xFF"}; ///< An invalid NewGRF.

#endif /* NEWGRF_TYPE_H */
