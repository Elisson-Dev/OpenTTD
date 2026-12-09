/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file waypoint_func.h Functions related to waypoints. */

#ifndef WAYPOINT_FUNC_H
#define WAYPOINT_FUNC_H

#include "rail_type.h"
#include "command_type.h"
#include "station_type.h"
#include "newgrf_station.h"

/* [ESTUDO - SEPARACAO DE CABECALHOS (*_FUNC.H) E MODULARIDADE]
 * Expoe apenas a fachada enxuta de funcoes utilitarias de waypoints (remocao de boia, deducao de
 * eixo de construcao, abertura de janela e desenho de sprite), sem expor detalhes internos da
 * classe Waypoint nem implementacoes de comandos.
 * - Arquitetura de headers do OpenTTD: separar tipos (*_type.h), classes (*_base.h), comandos
 *   (*_cmd.h) e funcoes livres (*_func.h) reduz o acoplamento entre modulos, previne inclusoes
 *   circulares e diminui o tempo de recompilacao quando detalhes internos mudam.
 * - Uso de ponteiro const (const Waypoint *wp) em ShowWaypointWindow sinaliza na assinatura que
 *   a abertura da janela nao altera diretamente o objeto passado pelo chamador.
 */

CommandCost RemoveBuoy(TileIndex tile, DoCommandFlags flags);

Axis GetAxisForNewRailWaypoint(TileIndex tile);
Axis GetAxisForNewRoadWaypoint(TileIndex tile);
void ShowWaypointWindow(const Waypoint *wp);
void DrawWaypointSprite(int x, int y, StationClassID station_class, uint16_t station_type, RailType railtype);

#endif /* WAYPOINT_FUNC_H */
