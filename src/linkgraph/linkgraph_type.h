/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file linkgraph_type.h Declaration of link graph types used for cargo distribution. */

/*
 * [ESTUDO - ARQUITETURA: O que é o LinkGraph (CargoDist)?]
 * No Transport Tycoon original, a carga não tinha destino: bastava pegar carvão
 * ou passageiros na estação A e descarregar em QUALQUER estação B que aceitasse.
 *
 * O subsistema **LinkGraph (CargoDist — Cargo Distribution)** transforma a rede
 * de transporte do jogador em um **Grafo Direcionado** (uma estrutura clássica
 * de Ciência da Computação formada por Nós/Vértices e Arestas/Ligações):
 * - **Nó (`NodeID`)**: uma estação;
 * - **Aresta (`Edge`)**: uma rota direta operada por veículos entre duas estações,
 *   com capacidade, uso e tempo médio de viagem.
 *
 * A partir desse grafo, o jogo calcula automaticamente *para onde* passageiros e
 * cargas querem viajar — inclusive fazendo baldeações entre trens, ônibus,
 * navios e aviões! Os fluxos planejados são entregues aos `FlowStatMap` das
 * estações (vistos na Etapa 9 em `src/station_base.h`).
 */

#ifndef LINKGRAPH_TYPE_H
#define LINKGRAPH_TYPE_H

#include "../core/pool_type.hpp"

/*
 * [ESTUDO - C++: Strong IDs de Pool e Sentinela de Nó]
 * `LinkGraphID` e `LinkGraphJobID` usam `PoolID` (Etapa 1): são inteiros de
 * 16 bits encapsulados em tipos distintos para impedir que o programador passe
 * por engano o ID de um Job onde se esperava o ID de um Grafo.
 * Já `NodeID` é um índice simples (`uint16_t`) dentro do vetor de nós de UM
 * grafo específico, com `INVALID_NODE = UINT16_MAX` (65535) como valor inválido.
 */
using LinkGraphID = PoolID<uint16_t, struct LinkGraphIDTag, 0xFFFF, 0xFFFF>;
using LinkGraphJobID = PoolID<uint16_t, struct LinkGraphJobIDTag, 0xFFFF, 0xFFFF>;

typedef uint16_t NodeID;
static const NodeID INVALID_NODE = UINT16_MAX;

/*
 * [ESTUDO - DOMÍNIO: Modos de Distribuição de Carga (`DistributionType`)]
 * Define como o CargoDist calcula a demanda entre estações:
 * - `Manual`: desliga o CargoDist para aquela carga (comportamento clássico);
 * - `Asymmetric`: fluxo de mão única — ideal para matérias-primas (ex: carvão
 *   vai da mina para a usina, nunca volta);
 * - `Symmetric`: fluxo equilibrado de ida e volta — ideal para passageiros e
 *   correio (quem viaja da cidade A para a B tende a querer voltar de B para A).
 */
/**
 * Distribution types.
 */
enum class DistributionType : uint8_t {
	Min = 0, ///< Minimal value of Distribution type.
	Manual = 0, ///< Manual distribution. No link graph calculations are run.
	Asymmetric = 1, ///< Asymmetric distribution. Usually cargo will only travel in one direction.
	MaxNonSymmetric = 1, ///< Maximum non-symmetric distribution.
	Symmetric = 2, ///< Symmetric distribution. The same amount of cargo travels in each direction between each pair of nodes.
	Max = 2, ///< Maximal value of Distribution type.
};

/**
 * Special modes for updating links. 'Restricted' means that vehicles with
 * 'no loading' orders are serving the link. If a link is only served by
 * such vehicles it's 'fully restricted'. This means the link can be used
 * by cargo arriving in such vehicles, but not by cargo generated or
 * transferring at the source station of the link. In order to find out
 * about this condition we keep two update timestamps in each link, one for
 * the restricted and one for the unrestricted part of it. If either one
 * times out while the other is still valid the link becomes fully
 * restricted or fully unrestricted, respectively.
 * Refreshing a link makes just sure a minimum capacity is kept. Increasing
 * actually adds the given capacity.
 */
enum class EdgeUpdateMode : uint8_t {
	Increase, ///< Increase capacity.
	Refresh, ///< Refresh capacity.
	Restricted, ///< Use restricted link.
	Unrestricted, ///< Use unrestricted link.
};

/*
 * [ESTUDO - C++: Conjunto de Flags Tipado (`EnumBitSet`)]
 * `EdgeUpdateModes` combina várias opções de `EdgeUpdateMode` dentro de um
 * único byte (`uint8_t`) usando bits (ex: `Increase | Unrestricted`), com
 * segurança de tipos em tempo de compilação (muito mais seguro que macros `#define`).
 */
/** Bitset of \c EdgeUpdateMode elements. */
using EdgeUpdateModes = EnumBitSet<EdgeUpdateMode, uint8_t>;

#endif /* LINKGRAPH_TYPE_H */
