/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file graph_gui.h Graph GUI functions. */

#ifndef GRAPH_GUI_H
#define GRAPH_GUI_H

#include "window_type.h"

/* [ESTUDO - FACHADA DE JANELAS DE GRAFICOS E BAIXO ACOPLAMENTO]
 * Este cabecalho declara exclusivamente as funcoes de abertura das janelas de
 * graficos economicos e estatisticos (lucro operacional, receita, carga
 * entregue, avaliacao de desempenho, producao de industrias, cidades e
 * estacoes). Arquiteturalmente, distingue graficos globais (sem parametros) de
 * graficos vinculados a uma entidade especifica (que recebem WindowNumber).
 * Ao incluir apenas window_type.h e ocultar todas as subclasses de Window e
 * logica de desenho em graph_gui.cpp, mantem o acoplamento minimo no projeto.
 */

void ShowOperatingProfitGraph();
void ShowIncomeGraph();
void ShowDeliveredCargoGraph();
void ShowPerformanceHistoryGraph();
void ShowCompanyValueGraph();
void ShowCargoPaymentRates();
void ShowPerformanceRatingDetail();
void ShowIndustryProductionGraph(WindowNumber window_number);
void ShowTownCargoGraph(WindowNumber window_number);
void ShowStationGraph(WindowNumber window_number);

#endif /* GRAPH_GUI_H */
