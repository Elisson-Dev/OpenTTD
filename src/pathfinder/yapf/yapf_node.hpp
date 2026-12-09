/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_node.hpp Node in the pathfinder's graph. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: O GRAFO DO ALGORITMO A*]
 * Em um algoritmo A* simples de labirinto, cada nó (vértice) é só uma coordenada `(x, y)`.
 * Em um simulador de transportes como o OpenTTD, isso NÃO basta: um trem chegando a um cruzamento
 * vindo do Norte tem saídas completamente diferentes de um trem chegando ao MESMO tile vindo do Leste!
 *
 * Por isso cada nó do grafo é identificado por uma **Chave** (`Key`) combinando tile + direção:
 * - `CYapfNodeKeyExitDir`: `(tile, exitdir)` — suficiente para estradas e navios.
 * - `CYapfNodeKeyTrackDir`: `(tile, Trackdir)` — necessário quando a pista exata dentro do tile importa.
 *
 * E cada nó (`CYapfNodeT`) armazena os dois valores clássicos da fórmula do A*:
 *   `f(n) = g(n) + h(n)`
 * - `cost`     -> `g(n)`: custo real percorrido desde o início até este nó.
 * - `estimate` -> `f(n)`: `g(n) + h(n)` (custo real + estimativa heurística até o destino).
 * - `parent`   -> ponteiro para o nó anterior, usado para reconstruir a rota quando chegamos ao destino!
 */
#ifndef YAPF_NODE_HPP
#define YAPF_NODE_HPP

#include "../../track_func.h"
#include "../../misc/dbg_helpers.h"

/*
 * [ESTUDO - FUNÇÃO HASH COMPACTA COM DESLOCAMENTO DE BITS (<< E |)]
 * `CalcHash()` empacota o índice do tile e a direção em um único inteiro para a tabela hash:
 * - Existem 4 `DiagDirection` (cabem em 2 bits: 0..3) -> `(tile << 2) | exitdir`.
 * - Existem até 14 `Trackdir` (cabem em 4 bits: 0..15) -> `(tile << 4) | td`.
 * Isso gera chaves praticamente livres de colisão em apenas 2 instruções de CPU!
 */
/** Yapf Node Key that evaluates hash from (and compares) tile & exit dir. */
struct CYapfNodeKeyExitDir {
	TileIndex tile;
	Trackdir td;
	DiagDirection exitdir;

	inline void Set(TileIndex tile, Trackdir td)
	{
		this->tile = tile;
		this->td = td;
		this->exitdir = (this->td == Trackdir::Invalid) ? DiagDirection::Invalid : TrackdirToExitdir(this->td);
	}

	inline int CalcHash() const
	{
		return to_underlying(this->exitdir) | (this->tile.base() << 2);
	}

	inline bool operator==(const CYapfNodeKeyExitDir &other) const
	{
		return this->tile == other.tile && this->exitdir == other.exitdir;
	}

	void Dump(DumpTarget &dmp) const
	{
		dmp.WriteTile("tile", this->tile);
		dmp.WriteEnumT("td", this->td);
		dmp.WriteEnumT("exitdir", this->exitdir);
	}
};

struct CYapfNodeKeyTrackDir : public CYapfNodeKeyExitDir {
	inline int CalcHash() const
	{
		return to_underlying(this->td) | (this->tile.base() << 4);
	}

	inline bool operator==(const CYapfNodeKeyTrackDir &other) const
	{
		return this->tile == other.tile && this->td == other.td;
	}
};

/** Yapf Node base */
template <class Tkey_, class Tnode>
struct CYapfNodeT {
	typedef Tkey_ Key;
	typedef Tnode Node;

	Tkey_ key;
	Node *hash_next;
	Node *parent;
	int cost;
	int estimate;
	bool is_choice;

	inline void Set(Node *parent, TileIndex tile, Trackdir td, bool is_choice)
	{
		this->key.Set(tile, td);
		this->hash_next = nullptr;
		this->parent = parent;
		this->cost = 0;
		this->estimate = 0;
		this->is_choice = is_choice;
	}

	inline Node *GetHashNext()
	{
		return this->hash_next;
	}

	inline void SetHashNext(Node *pNext)
	{
		this->hash_next = pNext;
	}

	inline TileIndex GetTile() const
	{
		return this->key.tile;
	}

	inline Trackdir GetTrackdir() const
	{
		return this->key.td;
	}

	inline const Tkey_ &GetKey() const
	{
		return this->key;
	}

	inline int GetCost() const
	{
		return this->cost;
	}

	inline int GetCostEstimate() const
	{
		return this->estimate;
	}

	inline bool GetIsChoice() const
	{
		return this->is_choice;
	}

	/* [ESTUDO - ORDENAÇÃO NA FILA DE PRIORIDADE]
	 * O `operator<=>` compara apenas `this->estimate` (`f(n)`). É este operador que a fila de
	 * prioridade (`CBinaryHeapT`) usa para sempre manter no topo o nó mais promissor (menor `f(n)`)! */
	/**
	 * Compare with another instance of this class.
	 * @param other The other instance.
	 * @return The std::strong_ordering of the comparison.
	 */
	inline auto operator<=>(const CYapfNodeT &other) const noexcept
	{
		return this->estimate <=> other.estimate;
	}

	void Dump(DumpTarget &dmp) const
	{
		dmp.WriteStructT("key", &this->key);
		dmp.WriteStructT("parent", this->parent);
		dmp.WriteValue("cost", this->cost);
		dmp.WriteValue("estimate", this->estimate);
	}
};

#endif /* YAPF_NODE_HPP */
