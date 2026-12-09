/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file framerate_widget.h Types related to the framerate windows widgets. */

#ifndef WIDGETS_FRAMERATE_WIDGET_H
#define WIDGETS_FRAMERATE_WIDGET_H

/* [ESTUDO - CONTRATOS DE TELEMETRIA E PROFILING EM TEMPO REAL]
 * Este cabeçalho agrupa dois contratos complementares de diagnóstico de
 * desempenho: `FramerateWindowWidgets` (tabela textual de métricas) e
 * `FrametimeGraphWindowWidgets` (gráfico temporal de duração de quadros).
 *
 * Ambos utilizam `enum ... : WidgetID` com enumeradores sequenciais densos
 * iniciados em 0, permitindo acesso O(1) aos nós da árvore de widgets e
 * prefixos distintos (`WID_FRW_*` e `WID_FGW_*`) para evitar colisão de nomes
 * no escopo global.
 *
 * Arquiteturalmente, os IDs refletem a separação interna do motor do OpenTTD:
 * taxa do loop de simulação (`GAMELOOP`), taxa de desenho (`DRAWING`), fator
 * de aceleração, tempos correntes/médios por subsistema e memória alocada
 * (`ALLOCSIZE`), facilitando identificar gargalos de CPU ou renderização.
 */

/** Widgets of the #FramerateWindow class. */
enum FramerateWindowWidgets : WidgetID {
	WID_FRW_CAPTION,
	WID_FRW_RATE_GAMELOOP,
	WID_FRW_RATE_DRAWING,
	WID_FRW_RATE_FACTOR,
	WID_FRW_INFO_DATA_POINTS,
	WID_FRW_TIMES_NAMES,
	WID_FRW_TIMES_CURRENT,
	WID_FRW_TIMES_AVERAGE,
	WID_FRW_ALLOCSIZE,
	WID_FRW_SCROLLBAR,
};

/** Widgets of the #FrametimeGraphWindow class. */
enum FrametimeGraphWindowWidgets : WidgetID {
	WID_FGW_CAPTION,
	WID_FGW_GRAPH,
};

#endif /* WIDGETS_FRAMERATE_WIDGET_H */
