/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_common.hpp Commonly used classes and utilities for YAPF. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: POLICY-BASED DESIGN (MONTANDO O A* COMO PEÇAS DE LEGO)]
 * Em vez de escrever 10 cópias diferentes do algoritmo A* (trem até estação, trem até depósito,
 * caminhão até estação, navio até doca...), o YAPF usa **Policy-Based Design** (um padrão clássico
 * de C++ moderno popularizado por Andrei Alexandrescu):
 * cada responsabilidade é um bloco independente (política), e `CYapfT` combina os 6 blocos escolhidos
 * por herança múltipla em tempo de compilação!
 */
#ifndef YAPF_COMMON_HPP
#define YAPF_COMMON_HPP

#include "../../tile_type.h"
#include "../../track_type.h"

/** YAPF origin provider base class - used when origin is one tile / multiple trackdirs */
template <class Types>
class CYapfOriginTileT {
public:
	typedef typename Types::Tpf Tpf; ///< the pathfinder class (derived from THIS class)
	typedef typename Types::NodeList::Item Node; ///< this will be our node type
	typedef typename Node::Key Key; ///< key to hash tables

protected:
	/** @copydoc CYapfBaseT::Yapf */
	inline Tpf &Yapf()
	{
		return *static_cast<Tpf *>(this);
	}

public:
	/**
	 * Set origin tile / trackdir mask.
	 * @param tile The start tile.
	 * @param trackdirs The start track directions.
	 */
	void SetOrigin(TileIndex tile, TrackdirBits trackdirs)
	{
		bool is_choice = trackdirs.Count() > 1;
		for (Trackdir td : trackdirs) {
			Node &node = Yapf().CreateNewNode();
			node.Set(nullptr, tile, td, is_choice);
			Yapf().AddStartupNode(node);
		}
	}
};

/** YAPF origin provider base class - used when there are two tile/trackdir origins */
template <class Types>
class CYapfOriginTileTwoWayT {
public:
	typedef typename Types::Tpf Tpf; ///< the pathfinder class (derived from THIS class)
	typedef typename Types::NodeList::Item Node; ///< this will be our node type
	typedef typename Node::Key Key; ///< key to hash tables

protected:
	/** @copydoc CYapfBaseT::Yapf */
	inline Tpf &Yapf()
	{
		return *static_cast<Tpf *>(this);
	}

public:
	/**
	 * Set origin (tiles, trackdirs, etc.).
	 * @param forward_tile The start tile when going forward.
	 * @param forward_td The track direction when going forward.
	 * @param reverse_tile The start tile when going backward.
	 * @param reverse_td The track direction when going backward.
	 * @param reverse_penalty The penalty for reversing.
	 */
	void SetOrigin(TileIndex forward_tile, Trackdir forward_td, TileIndex reverse_tile = INVALID_TILE,
			Trackdir reverse_td = Trackdir::Invalid, int reverse_penalty = 0)
	{
		if (forward_tile != INVALID_TILE && forward_td != Trackdir::Invalid) {
			Node &node = Yapf().CreateNewNode();
			node.Set(nullptr, forward_tile, forward_td, false);
			Yapf().AddStartupNode(node);
		}
		if (reverse_tile != INVALID_TILE && reverse_td != Trackdir::Invalid) {
			Node &node = Yapf().CreateNewNode();
			node.Set(nullptr, reverse_tile, reverse_td, false);
			node.cost = reverse_penalty;
			Yapf().AddStartupNode(node);
		}
	}
};

/*
 * [ESTUDO - COMPOSIÇÃO DE 6 POLÍTICAS POR HERANÇA MÚLTIPLA (`CYapfT`)]
 * Olha como o corpo de `CYapfT` é completamente VAZIO `{}`!
 * Toda a inteligência nasce de combinar 6 classes base passadas dentro de `Ttypes`:
 * - `PfBase`: o motor A* (`CYapfBaseT`)
 * - `PfCost`: quanto custa andar em cada tile/curva/sinal (`g(n)`)
 * - `PfCache`: cache de trechos retos para não recalcular o tempo todo
 * - `PfOrigin`: como cadastrar os nós iniciais (1 tile ou frente + ré com penalidade)
 * - `PfDestination`: quando chegamos ao alvo + heurística `h(n)`
 * - `PfFollow`: quais tiles vizinhos existem a partir do nó atual
 * Vantagem: máxima reutilização de código + ZERO custo de chamadas virtuais!
 */
/**
 * YAPF template that uses Ttypes template argument to determine all YAPF
 *  components (base classes) from which the actual YAPF is composed.
 *  For example classes consult: CYapfRail_TypesT template and its instantiations:
 *  CYapfRail1, CYapfRail2, CYapfRail3, CYapfAnyDepotRail1, CYapfAnyDepotRail2, CYapfAnyDepotRail3
 */
template <class Ttypes>
class CYapfT
	: public Ttypes::PfBase         ///< Instance of CYapfBaseT - main YAPF loop and support base class
	, public Ttypes::PfCost         ///< Cost calculation provider base class
	, public Ttypes::PfCache        ///< Segment cost cache provider
	, public Ttypes::PfOrigin       ///< Origin (tile or two-tile origin)
	, public Ttypes::PfDestination  ///< Destination detector and distance (estimate) calculation provider
	, public Ttypes::PfFollow       ///< Node follower (stepping provider)
{
};

/*
 * [ESTUDO - HEURÍSTICA DE DISTÂNCIA OCTIL (`OctileDistanceCost`)]
 * No algoritmo A*, a heurística `h(n)` estima a menor distância possível até o destino sem obstáculos.
 * - Se só pudéssemos andar na horizontal/vertical (4 direções), usaríamos Distância de Manhattan (`dx + dy`).
 * - Como trens e navios no OpenTTD andam em 8 direções (incluindo diagonais de custo `71` por meio-tile),
 *   a distância mínima real é a **Distância Octil**: anda na diagonal pelo menor eixo (`dmin = min(dx, dy)`)
 *   e percorre o restante em linha reta (`abs(dx - dy)`).
 * Multiplicar coordenadas por 2 (`2 * TileX`) permite somar meio-tile (`-1`, `0`, `+1`) usando apenas inteiros!
 */
/**
 * Calculates the octile distance cost between a starting tile / trackdir and a destination tile.
 * @param start_tile Starting tile.
 * @param start_td Starting trackdir.
 * @param destination_tile Destination tile.
 * @return Octile distance cost between starting tile / trackdir and destination tile.
 */
inline int OctileDistanceCost(TileIndex start_tile, Trackdir start_td, TileIndex destination_tile)
{
	static constexpr int dg_dir_to_x_offs[] = {-1, 0, 1, 0};
	static constexpr int dg_dir_to_y_offs[] = {0, 1, 0, -1};

	const DiagDirection exitdir = TrackdirToExitdir(start_td);

	const int x1 = 2 * TileX(start_tile) + dg_dir_to_x_offs[static_cast<int>(exitdir)];
	const int y1 = 2 * TileY(start_tile) + dg_dir_to_y_offs[static_cast<int>(exitdir)];
	const int x2 = 2 * TileX(destination_tile);
	const int y2 = 2 * TileY(destination_tile);
	const int dx = abs(x1 - x2);
	const int dy = abs(y1 - y2);
	const int dmin = std::min(dx, dy);
	const int dxy = abs(dx - dy);

	return dmin * YAPF_TILE_CORNER_LENGTH + (dxy - 1) * (YAPF_TILE_LENGTH / 2);
}

#endif /* YAPF_COMMON_HPP */
