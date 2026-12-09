/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mcf.h Declaration of Multi-Commodity-Flow solver. */

#ifndef MCF_H
#define MCF_H

#include "linkgraphjob_base.h"

typedef std::vector<Path *> PathVector;

/* [ESTUDO - PROBLEMA MULTI-COMMODITY FLOW (MCF) E TEMPLATES EM GRAFOS]
 * O roteamento de cargas do CargoDist e modelado como um problema classico de
 * otimizacao em grafos chamado Multi-Commodity Flow (Fluxo Multicommodity):
 * diversas origens e destinos competem pela capacidade limitada das mesmas
 * linhas de trem, onibus ou navio.
 *
 * Arquitetura e C++ em `MultiCommodityFlow`:
 * - Heranca protegida/base comum: `MultiCommodityFlow` encapsula o algoritmo de
 *   `Dijkstra`, `PushFlow` e `CleanupPaths`, expondo construtor `protected` para
 *   impedir instanciacao direta — apenas as subclasses especializadas
 *   (`MCF1stPass` e `MCF2ndPass`) podem herda-lo e executa-lo.
 * - `template <class Tannotation, class Tedge_iterator> void Dijkstra(...)`:
 *   parametriza o algoritmo de menor caminho por politicas em tempo de
 *   compilacao (como calcular custo/distancia e como iterar arestas), permitindo
 *   que o compilador faca inline das funcoes criticas sem overhead de chamadas
 *   virtuais.
 * - Referencia membro (`LinkGraphJob &job`): vincula o solver ao job sem
 *   copia-lo e sem risco de ser nulo (ao contrario de um ponteiro).
 */

/**
 * Multi-commodity flow calculating base class.
 */
class MultiCommodityFlow {
protected:
	/**
	 * Constructor.
	 * @param job Link graph job being executed.
	 */
	MultiCommodityFlow(LinkGraphJob &job) : job(job),
			max_saturation(job.Settings().short_path_saturation)
	{}

	template <class Tannotation, class Tedge_iterator>
	void Dijkstra(NodeID from, PathVector &paths);

	uint PushFlow(Node &node, NodeID to, Path *path, uint accuracy, uint max_saturation);

	void CleanupPaths(NodeID source, PathVector &paths);

	LinkGraphJob &job;   ///< Job we're working with.
	uint max_saturation; ///< Maximum saturation for edges.
};

/* [ESTUDO - DOIS PASSOS DO MCF E ADAPTADOR TEMPLATE MCFHANDLER]
 * Para equilibrar qualidade das rotas e desempenho, o OpenTTD divide o solver
 * em duas fases:
 * 1. `MCF1stPass`: satura os caminhos mais curtos primeiro, cria novos caminhos
 *    e roda deteccao/eliminacao de ciclos (`EliminateCycles`, sobrecarga de
 *    funcoes com parametros diferentes) — etapa mais cara computacionalmente.
 * 2. `MCF2ndPass`: aproveita caminhos com capacidade ociosa sem criar novas
 *    arestas nem precisar eliminar ciclos, sendo bem mais leve.
 *
 * - `template <class Tpass> class MCFHandler : public ComponentHandler`:
 *   padrao Adapter combinado com C++ Templates. Em vez de duplicar duas classes
 *   handler quase identicas, um unico template gera tanto `MCFHandler<MCF1stPass>`
 *   quanto `MCFHandler<MCF2ndPass>`, que se encaixam polimorficamente na fila
 *   de etapas do `LinkGraphSchedule` e instanciam `Tpass pass(job)` na pilha.
 */

/**
 * First pass of the MCF calculation. Saturates shortest paths first, creates
 * new paths if needed, eliminates cycles. This calculation is of exponential
 * complexity in the number of nodes but the constant factors are sufficiently
 * small to make it usable for most real-life link graph components. You can
 * deal with performance problems that might occur here in multiple ways:
 * - The overall accuracy is used here to determine how much flow is assigned
 *   in each loop. The lower the accuracy, the more flow is assigned, the less
 *   loops it takes to assign all flow.
 * - The short_path_saturation setting determines when this pass stops. The
 *   lower you set it, the less flow will be assigned in this pass, the less
 *   time it will take.
 * - You can increase the recalculation interval to allow for longer running
 *   times without creating lags.
 */
class MCF1stPass : public MultiCommodityFlow {
private:
	bool EliminateCycles();
	bool EliminateCycles(PathVector &path, NodeID origin_id, NodeID next_id);
	void EliminateCycle(PathVector &path, Path *cycle_begin, uint flow);
	uint FindCycleFlow(const PathVector &path, const Path *cycle_begin);
public:
	MCF1stPass(LinkGraphJob &job);
};

/**
 * Second pass of the MCF calculation. Saturates paths with most capacity left
 * first and doesn't create any paths along edges that haven't been visited in
 * the first pass. This is why it doesn't have to do any cycle detection and
 * elimination. As cycle detection is the most intense problem in the first
 * pass this pass is cheaper. The accuracy is used here, too.
 */
class MCF2ndPass : public MultiCommodityFlow {
public:
	MCF2ndPass(LinkGraphJob &job);
};

/**
 * Link graph handler for MCF. Creates MultiCommodityFlow instance according to
 * the template parameter.
 */
template <class Tpass>
class MCFHandler : public ComponentHandler {
public:

	/**
	 * Run the calculation.
	 * @param job Component to be calculated.
	 */
	void Run(LinkGraphJob &job) const override { Tpass pass(job); }
};

#endif /* MCF_H */
