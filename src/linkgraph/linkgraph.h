/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file linkgraph.h Declaration of link graph classes used for cargo distribution. */

/*
 * [ESTUDO - ESTRUTURA DE DADOS: Representação de Grafo em C++ (`LinkGraph`)]
 * Cada instância de `LinkGraph` representa um **componente conexo** (um grupo
 * de estações ligadas entre si) para UM único tipo de carga (ex: a rede de
 * Passageiros da ilha oeste é um `LinkGraph`; a rede de Carvão é outro).
 *
 * Como guardar um grafo na memória? Existem 2 formas clássicas:
 * 1. Matriz de Adjacência (`V x V`): rápida para consultar, mas desperdiça muita
 *    memória quando existem centenas de estações e poucas ligações diretas;
 * 2. Lista de Adjacência: cada nó guarda apenas as arestas que saem dele.
 *
 * O OpenTTD usa uma versão super otimizada da Lista de Adjacência: cada
 * `BaseNode` guarda um `std::vector<BaseEdge> edges` mantido sempre **ordenado**
 * por `dest_node`. Isso junta o melhor de dois mundos:
 * - Memória contígua (excelente para o cache da CPU);
 * - Busca rápida em O(log d) via busca binária (`std::binary_search` e `std::lower_bound`).
 */

#ifndef LINKGRAPH_H
#define LINKGRAPH_H

#include "../core/pool_type.hpp"
#include "../station_base.h"
#include "../timer/timer_game_economy.h"
#include "../saveload/saveload_type.h"
#include "linkgraph_type.h"

class LinkGraph;

/**
 * Type of the pool for link graph components. Each station can be in at up to
 * 32 link graphs. So we allow for plenty of them to be created.
 */
using LinkGraphPool = Pool<LinkGraph, LinkGraphID, 32>;
/** The actual pool with link graphs. */
extern LinkGraphPool _link_graph_pool;

/*
 * [ESTUDO - C++: Classes Aninhadas (`LinkGraph::BaseEdge` e `BaseNode`)]
 * Em C++, você pode declarar uma `struct` dentro de uma `class`. Aqui,
 * `BaseEdge` e `BaseNode` vivem dentro de `LinkGraph` porque só fazem sentido
 * como partes dele (de fora da classe, escreve-se `LinkGraph::BaseEdge`).
 *
 * Observe também que `LinkGraph` herda de `LinkGraphPool::PoolItem<...>`
 * (padrão Pool da Etapa 1): todos os grafos ativos do jogo ficam armazenados
 * no pool global `_link_graph_pool`.
 */
/**
 * A connected component of a link graph. Contains a complete set of stations
 * connected by links as nodes and edges. Each component also holds a copy of
 * the link graph settings at the time of its creation. The global settings
 * might change between the creation and join time so we can't rely on them.
 */
class LinkGraph : public LinkGraphPool::PoolItem<&_link_graph_pool> {
public:
	/**
	 * An edge in the link graph. Corresponds to a link between two stations.
	 */
	struct BaseEdge {
		uint capacity = 0; ///< Capacity of the link.
		uint usage = 0; ///< Usage of the link.
		uint64_t travel_time_sum = 0; ///< Sum of the travel times of the link, in ticks.
		TimerGameEconomy::Date last_unrestricted_update{}; ///< When the unrestricted part of the link was last updated.
		TimerGameEconomy::Date last_restricted_update{}; ///< When the restricted part of the link was last updated.
		NodeID dest_node = INVALID_NODE; ///< Destination of the edge.

		BaseEdge(NodeID dest_node = INVALID_NODE);

		/**
		 * Get edge's average travel time.
		 * @return Travel time, in ticks.
		 */
		uint32_t TravelTime() const { return this->travel_time_sum / this->capacity; }

		/**
		 * Get the date of the last update to any part of the edge's capacity.
		 * @return Last update.
		 */
		TimerGameEconomy::Date LastUpdate() const { return std::max(this->last_unrestricted_update, this->last_restricted_update); }

		void Update(uint capacity, uint usage, uint32_t time, EdgeUpdateModes modes);
		void Restrict() { this->last_unrestricted_update = EconomyTime::INVALID_DATE; }
		void Release() { this->last_restricted_update = EconomyTime::INVALID_DATE; }

		/*
		 * [ESTUDO - C++20: Operador Spaceship (`operator<=>`) e Comparação Heterogênea]
		 * Em C++ antigo, para ordenar e pesquisar um `BaseEdge`, era preciso escrever
		 * 6 operadores separados (`<`, `<=`, `>`, `>=`, `==`, `!=`).
		 * Com o operador de comparação de 3 vias `<=>` ("spaceship", C++20), um único
		 * método gera automaticamente todas as comparações relacionais!
		 *
		 * Repare ainda nas 3 sobrecargas abaixo:
		 * 1. `BaseEdge <=> BaseEdge` (para ordenar o vetor);
		 * 2. `BaseEdge <=> NodeID` e 3. `friend NodeID <=> BaseEdge`:
		 * permitem que `std::binary_search(edges.begin(), edges.end(), dest)`
		 * procure diretamente por um `NodeID` sem precisar construir um `BaseEdge`
		 * temporário! O `noexcept` informa ao compilador que nunca lança exceções.
		 */
		/**
		 * Comparison operator based on \c dest_node.
		 * @param rhs The right hand side of the comparison.
		 * @return \c true iff our \c dest_node is smaller than the other's.
		 */
		auto operator<=>(const BaseEdge &rhs) const noexcept
		{
			return this->dest_node <=> rhs.dest_node;
		}

		/**
		 * Compare with a NodeID.
		 * @param rhs The right hand side of the comparison.
		 * @return The std::strong_ordering of the comparison.
		 */
		auto operator<=>(NodeID rhs) const noexcept
		{
			return this->dest_node <=> rhs;
		}

		/**
		 * Compare a NodeID with a BaseEdge
		 * @param lhs The left hand side of the comparison.
		 * @param rhs The right hand side of the comparison.
		 * @return The std::strong_ordering of the comparison.
		 */
		friend inline auto operator<=>(NodeID lhs, const LinkGraph::BaseEdge &rhs) noexcept
		{
			return lhs <=> rhs.dest_node;
		}
	};

	/**
	 * Node of the link graph. contains all relevant information from the associated
	 * station. It's copied so that the link graph job can work on its own data set
	 * in a separate thread.
	 */
	struct BaseNode {
		uint supply = 0; ///< Supply at the station.
		uint demand = 0; ///< Acceptance at the station.
		StationID station = StationID::Invalid(); ///< Station ID.
		TileIndex xy = INVALID_TILE; ///< Location of the station referred to by the node.
		TimerGameEconomy::Date last_update{}; ///< When the supply was last updated.

		std::vector<BaseEdge> edges; ///< Sorted list of outgoing edges from this node.

		BaseNode(TileIndex xy = INVALID_TILE, StationID st = StationID::Invalid(), uint demand = 0);

		/**
		 * Update the node's supply and set last_update to the current date.
		 * @param supply Supply to be added.
		 */
		void UpdateSupply(uint supply)
		{
			this->supply += supply;
			this->last_update = TimerGameEconomy::date;
		}

		/**
		 * Update the node's location on the map.
		 * @param xy New location.
		 */
		void UpdateLocation(TileIndex xy)
		{
			this->xy = xy;
		}

		/**
		 * Set the node's demand.
		 * @param demand New demand for the node.
		 */
		void SetDemand(uint demand)
		{
			this->demand = demand;
		}

		void AddEdge(NodeID to, uint capacity, uint usage, uint32_t time, EdgeUpdateModes modes);
		void UpdateEdge(NodeID to, uint capacity, uint usage, uint32_t time, EdgeUpdateModes modes);
		void RemoveEdge(NodeID to);

		/*
		 * [ESTUDO - C++: Busca Binária na STL e Sobrecarga `const` vs não-`const`]
		 * Como `this->edges` é mantido ordenado por `dest_node`:
		 * - `std::binary_search` responde em tempo O(log n) se a aresta existe;
		 * - `std::lower_bound` retorna um iterador apontando para a posição exata
		 *   da aresta procurada.
		 *
		 * Por que `operator[]` e `GetEdge` aparecem DUPLICADOS (um normal e outro
		 * com `const` no final)? Em C++, objetos somente-leitura (`const BaseNode &`)
		 * só podem chamar métodos marcados como `const` (que devolvem `const BaseEdge &`,
		 * impedindo alterações acidentais). Objetos mutáveis chamam a versão sem `const`.
		 */
		/**
		 * Check if an edge to a destination is present.
		 * @param dest Wanted edge destination.
		 * @return True if an edge is present.
		 */
		bool HasEdgeTo(NodeID dest) const
		{
			return std::binary_search(this->edges.begin(), this->edges.end(), dest);
		}

		BaseEdge &operator[](NodeID to)
		{
			assert(this->HasEdgeTo(to));
			return *GetEdge(to);
		}

		const BaseEdge &operator[](NodeID to) const
		{
			assert(this->HasEdgeTo(to));
			return *GetEdge(to);
		}

	private:
		std::vector<BaseEdge>::iterator GetEdge(NodeID dest)
		{
			return std::lower_bound(this->edges.begin(), this->edges.end(), dest);
		}

		std::vector<BaseEdge>::const_iterator GetEdge(NodeID dest) const
		{
			return std::lower_bound(this->edges.begin(), this->edges.end(), dest);
		}
	};

	typedef std::vector<BaseNode> NodeVector;

	/** Minimum effective distance for timeout calculation. */
	static const uint MIN_TIMEOUT_DISTANCE = 32;

	/** Number of days before deleting links served only by vehicles stopped in depot. */
	static constexpr TimerGameEconomy::Date STALE_LINK_DEPOT_TIMEOUT{1024};

	/** Minimum number of days between subsequent compressions of a LG. */
	static constexpr TimerGameEconomy::Date COMPRESSION_INTERVAL{256};

	/**
	 * Scale a value from a link graph of age orig_age for usage in one of age
	 * target_age. Make sure that the value stays > 0 if it was > 0 before.
	 * @param val Value to be scaled.
	 * @param target_age Age of the target link graph.
	 * @param orig_age Age of the original link graph.
	 * @return scaled value.
	 */
	static inline uint Scale(uint val, TimerGameEconomy::Date target_age, TimerGameEconomy::Date orig_age)
	{
		return val > 0 ? std::max(1U, val * target_age.base() / orig_age.base()) : 0;
	}

	/**
	 * Real constructor.
	 * @param index Unique identifier of this graph.
	 * @param cargo Cargo the link graph is about.
	 */
	LinkGraph(LinkGraphID index, CargoType cargo = INVALID_CARGO) :
		LinkGraphPool::PoolItem<&_link_graph_pool>(index), cargo(cargo), last_compression(TimerGameEconomy::date) {}

	/*
	 * [ESTUDO - ENGENHARIA DE SOFTWARE: Decisões de Projeto e `Compress()`]
	 * - `Compress()`: como `supply` e `capacity` vão acumulando ao longo dos meses,
	 *   periodicamente (a cada `COMPRESSION_INTERVAL = 256` dias) o grafo divide
	 *   esses valores acumulados pela metade. Isso evita estouro de inteiros
	 *   (*overflow*) e faz com que o tráfego recente pese mais que o antigo!
	 * - `Merge(LinkGraph *other)`: quando você constrói uma linha ligando duas
	 *   redes antes isoladas, os dois grafos são fundidos em um só.
	 * - Leia o comentário original logo abaixo: os autores documentam POR QUE
	 *   decidiram NÃO implementar a divisão (*splitting*) de grafos — um ótimo
	 *   exemplo real de análise de custo-benefício (performance vs complexidade).
	 */
	void Init(uint size);
	void ShiftDates(TimerGameEconomy::Date interval);
	void Compress();
	void Merge(LinkGraph *other);

	/* Splitting link graphs is intentionally not implemented.
	 * The overhead in determining connectedness would probably outweigh the
	 * benefit of having to deal with smaller graphs. In real world examples
	 * networks generally grow. Only rarely a network is permanently split.
	 * Reacting to temporary splits here would obviously create performance
	 * problems and detecting the temporary or permanent nature of splits isn't
	 * trivial. */

	/**
	 * Get a node with the specified id.
	 * @param num ID of the node.
	 * @return the Requested node.
	 */
	inline BaseNode &operator[](NodeID num) { return this->nodes[num]; }

	/**
	 * Get a const reference to a node with the specified id.
	 * @param num ID of the node.
	 * @return the Requested node.
	 */
	inline const BaseNode &operator[](NodeID num) const { return this->nodes[num]; }

	/**
	 * Get the current size of the component.
	 * @return Size.
	 */
	inline NodeID Size() const { return (NodeID)this->nodes.size(); }

	/**
	 * Get date of last compression.
	 * @return Date of last compression.
	 */
	inline TimerGameEconomy::Date LastCompression() const { return this->last_compression; }

	/**
	 * Get the cargo type this component's link graph refers to.
	 * @return Cargo type.
	 */
	inline CargoType Cargo() const { return this->cargo; }

	/**
	 * Scale a value to its monthly equivalent, based on last compression.
	 * @param base Value to be scaled.
	 * @return Scaled value.
	 */
	inline uint Monthly(uint base) const
	{
		return base * 30 / (TimerGameEconomy::date - this->last_compression + 1).base();
	}

	NodeID AddNode(const Station *st);
	void RemoveNode(NodeID id);

/*
 * [ESTUDO - C++: Encapsulamento `protected` e Acesso Seletivo com `friend`]
 * Os campos internos (`cargo`, `last_compression`, `nodes`) ficam em `protected`
 * para que o restante do jogo não corrompa o grafo diretamente.
 * As declarações `friend` abrem uma "porta controlada" apenas para quem precisa
 * inspecionar esses campos internamente: o sistema de Save/Load e a classe
 * `LinkGraphJob` (que faz a cópia do grafo para processar em outra thread).
 */
protected:
	friend SaveLoadTable GetLinkGraphDesc();
	friend SaveLoadTable GetLinkGraphJobDesc();
	friend class SlLinkgraphNode;
	friend class SlLinkgraphEdge;
	friend class LinkGraphJob;

	CargoType cargo = INVALID_CARGO; ///< Cargo of this component's link graph.
	TimerGameEconomy::Date last_compression{}; ///< Last time the capacities and supplies were compressed.
	NodeVector nodes{}; ///< Nodes in the component.
};

#endif /* LINKGRAPH_H */
