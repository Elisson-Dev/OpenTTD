/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file station_func.h Functions related to stations. */

#ifndef STATION_FUNC_H
#define STATION_FUNC_H

#include "sprite.h"
#include "rail_type.h"
#include "road_type.h"
#include "vehicle_type.h"
#include "economy_func.h"
#include "rail.h"
#include "linkgraph/linkgraph_type.h"

/* [ESTUDO - API FUNCIONAL DE ESTAÇÕES E CÁLCULOS DE INFRAESTRUTURA]
 * Seguindo a convenção `*_func.h` do OpenTTD, este cabeçalho expõe apenas funções
 * livres que operam sobre estações (avaliação, área de cobertura, aceitação de
 * carga, docas, ruído de aeroportos e integração com o linkgraph), mantendo o
 * acoplamento baixo ao evitar a inclusão completa de `station_base.h`.
 * Destaques de C++ moderno e engenharia de simulação:
 * 1. `std::pair<CargoArray, CargoTypes>` em `GetAcceptanceAroundTiles`: retorna
 *    quantidades e máscara de tipos aceitos de forma coesa e legível.
 * 2. Sobrecarga de funções (`IncreaseStats`): oferece duas assinaturas distintas
 *    para atualizar estatísticas de fluxo tanto a partir de um `Vehicle` quanto
 *    diretamente por aresta do grafo de distribuição de cargas.
 * 3. `inline Money StationMaintenanceCost`: calcula o custo superlinear usando
 *    aritmética inteira determinística (`IntSqrt` e deslocamento `>> 7`), evitando
 *    ponto flutuante para não causar dessincronização entre plataformas.
 */

void ModifyStationRatingAround(TileIndex tile, Owner owner, int amount, uint radius);

void ShowStationViewWindow(StationID station);
void UpdateAllStationVirtCoords();
void ClearAllStationCachedNames();

CommandCost CheckStationSpread(TileArea area, const TileArea &new_area);

CargoArray GetProductionAroundTiles(TileIndex tile, int w, int h, int rad);
std::pair<CargoArray, CargoTypes> GetAcceptanceAroundTiles(TileIndex tile, int w, int h, int rad);

void UpdateStationAcceptance(Station *st, bool show_msg);
CargoTypes GetAcceptanceMask(const Station *st);
CargoTypes GetCargoWaitingMask(const Station *st);

void SetRailStationTileFlags(TileIndex tile, const StationSpec *statspec);
const DrawTileSprites *GetStationTileLayout(StationType st, uint8_t gfx);
void StationPickerDrawSprite(int x, int y, StationType st, RailType railtype, RoadType roadtype, int image);

bool HasStationInUse(StationID station, bool include_company, CompanyID company);

void DeleteOilRig(TileIndex t);
void UpdateStationDockingTiles(Station *st);
void RemoveDockingTile(TileIndex t);
void ClearDockingTilesCheckingNeighbours(TileIndex tile);

void UpdateAirportsNoise();

bool SplitGroundSpriteForOverlay(const TileInfo *ti, SpriteID *ground, RailTrackOffset *overlay_offset);

void IncreaseStats(Station *st, const Vehicle *v, StationID next_station_id, uint32_t time);
void IncreaseStats(Station *st, CargoType cargo, StationID next_station_id, uint capacity, uint usage, uint32_t time, EdgeUpdateModes modes);
void RerouteCargo(Station *st, CargoType cargo, StationID avoid, StationID avoid2);

/**
 * Calculates the maintenance cost of a number of station tiles.
 * @param num Number of station tiles.
 * @return Total cost.
 */
inline Money StationMaintenanceCost(uint32_t num)
{
	return (_price[Price::InfrastructureStation] * num * (1 + IntSqrt(num))) >> 7; // 7 bits scaling.
}

Money AirportMaintenanceCost(Owner owner);

#endif /* STATION_FUNC_H */
