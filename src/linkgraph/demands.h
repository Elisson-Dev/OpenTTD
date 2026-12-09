/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file demands.h Declaration of demand calculating link graph handler. */

#ifndef DEMANDS_H
#define DEMANDS_H

#include "linkgraphjob.h"
#include "linkgraphschedule.h"

/* [ESTUDO - MOTOR CARGODIST: CALCULO DE DEMANDAS E HANDLER STATELESS]
 * No sistema CargoDist (distribuicao automatica de passageiros e cargas por
 * grafos de ligacoes), esta etapa estima quanta demanda existe entre pares de
 * estacoes (nos do grafo) levando em conta a distancia e configuracoes do jogo.
 * Como os jobs do LinkGraph rodam em threads secundarias em paralelo com a
 * simulacao principal, a arquitetura separa cuidadosamente o estado mutavel:
 *
 * - `DemandCalculator` guarda o estado temporario do calculo (`base_distance`,
 *   `mod_dist`, `accuracy`) e usa o metodo template `CalcDemand<Tscaler>` para
 *   aplicar diferentes formulas de distribuicao (simetrica ou assimetrica) sem
 *   custo de despacho virtual dentro do laco critico (polimorfismo estatico).
 * - `DemandHandler` herda de `ComponentHandler` e NAO possui campos mutaveis
 *   ("stateless"): seu metodo `Run(LinkGraphJob &job) const override` apenas
 *   cria um `DemandCalculator` local na pilha (stack) a cada execucao. Isso o
 *   torna naturalmente thread-safe para varias threads rodarem jobs simultaneos.
 * - `~DemandHandler() override = default;`: declara explicitamente o destrutor
 *   virtual padrao gerado pelo compilador, garantindo destruicao polimorfica segura.
 */

/**
 * Calculate the demands. This class has a state, but is recreated for each
 * call to of DemandHandler::Run.
 */
class DemandCalculator {
public:
	DemandCalculator(LinkGraphJob &job);

private:
	int32_t base_distance; ///< Base distance for scaling purposes.
	int32_t mod_dist;      ///< Distance modifier, determines how much demands decrease with distance.
	int32_t accuracy;      ///< Accuracy of the calculation.

	template <class Tscaler>
	void CalcDemand(LinkGraphJob &job, Tscaler scaler);
};

/**
 * Stateless, thread safe demand handler. Doesn't do anything but call DemandCalculator.
 */
class DemandHandler : public ComponentHandler {
public:

	/**
	 * Call the demand calculator on the given component.
	 * @param job Component to calculate the demands for.
	 */
	void Run(LinkGraphJob &job) const override { DemandCalculator c(job); }

	/**
	 * Virtual destructor has to be defined because of virtual Run().
	 */
	~DemandHandler() override = default;
};

#endif /* DEMANDS_H */
