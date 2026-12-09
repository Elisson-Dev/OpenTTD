/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file road_internal.h Functions used internally by the roads. */

#ifndef ROAD_INTERNAL_H
#define ROAD_INTERNAL_H

#include "tile_cmd.h"
#include "road_type.h"

/* [ESTUDO - CABECALHO INTERNO DE ESTRADAS]
 * Arquivos com sufixo "_internal.h" no OpenTTD delimitam uma fronteira de
 * encapsulamento em nivel de modulo: declaram funcoes compartilhadas apenas
 * entre unidades de traducao (.cpp) do subsistema de estradas, evitando expor
 * detalhes de implementacao no cabecalho publico do restante do codigo.
 * Conceitos de C++ em destaque:
 * - Const-correctness: "const TileInfo *ti" garante que a rotina de desenho da
 *   catenaria le os dados do tile sem poder modifica-los.
 * - Argumento padrao ("bool town_check = true"): simplifica chamadas comuns
 *   sem precisar criar sobrecargas extras de CheckAllowRemoveRoad.
 * - Retorno CommandCost: encapsula tanto o custo monetario quanto eventuais
 *   erros de validacao do padrao Command usado pela simulacao deterministica.
 */

RoadBits CleanUpRoadBits(const TileIndex tile, RoadBits org_rb);

CommandCost CheckAllowRemoveRoad(TileIndex tile, RoadBits remove, Owner owner, RoadTramType rtt, DoCommandFlags flags, bool town_check = true);

void DrawRoadCatenary(const TileInfo *ti);

#endif /* ROAD_INTERNAL_H */
