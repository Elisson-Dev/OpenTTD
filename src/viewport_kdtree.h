/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file viewport_kdtree.h Declarations for accessing the k-d tree of viewports. */

#ifndef VIEWPORT_KDTREE_H
#define VIEWPORT_KDTREE_H

#include "core/kdtree.hpp"
#include "viewport_type.h"
#include "station_base.h"
#include "town_type.h"
#include "signs_base.h"

/* [ESTUDO - ARVORE K-D ESPACIAL, STD::VARIANT E OPERADOR SPACESHIP (C++20)]
 * Especializa o container generico Kdtree para indexar bidimensionalmente (center, top) todos os
 * rotulos desenhados no mapa (estacoes, waypoints, cidades e placas), acelerando consultas por
 * retangulo visivel durante a renderizacao dos viewports.
 * - Seguranca de tipos com std::variant (C++17): o campo 'id' substitui unions cruas de C,
 *   armazenando StationID, TownID ou SignID com verificacao de tipo em conjunto com 'ItemType'.
 * - Comparacao de tres vias (C++20): 'constexpr auto operator<=> const noexcept' gera ordenacao
 *   forte (std::strong_ordering) lexicografica por tipo e identificador com custo minimo.
 * - Functor e metodos fabrica: Kdtree_ViewportSignXYFunc atua como politica de extracao de eixos
 *   (dim 0 = center, dim 1 = top) para o template Kdtree, enquanto MakeStation/MakeTown/etc.
 *   encapsulam a construcao consistente de cada item indexado.
 */

struct ViewportSignKdtreeItem {
	enum ItemType : uint16_t {
		VKI_STATION,
		VKI_WAYPOINT,
		VKI_TOWN,
		VKI_SIGN,
	};
	ItemType type;
	std::variant<StationID, TownID, SignID> id;
	int32_t center;
	int32_t top;

	/**
	 * Compare with another instance of this class.
	 * @param other The other instance.
	 * @return \c true iff the other instance matches this value.
	 */
	constexpr bool operator==(const ViewportSignKdtreeItem &other) const noexcept
	{
		if (this->type != other.type) return false;
		return this->id == other.id;
	}

	/**
	 * Compare with another instance of this class.
	 * @param other The other instance.
	 * @return The std::strong_ordering of the comparison.
	 */
	constexpr auto operator<=>(const ViewportSignKdtreeItem &other) const noexcept
	{
		if (this->type != other.type) return this->type <=> other.type;
		return this->id <=> other.id;
	}

	static ViewportSignKdtreeItem MakeStation(StationID id);
	static ViewportSignKdtreeItem MakeWaypoint(StationID id);
	static ViewportSignKdtreeItem MakeTown(TownID id);
	static ViewportSignKdtreeItem MakeSign(SignID id);
};

struct Kdtree_ViewportSignXYFunc {
	inline int32_t operator()(const ViewportSignKdtreeItem &item, int dim)
	{
		return (dim == 0) ? item.center : item.top;
	}
};

using ViewportSignKdtree = Kdtree<ViewportSignKdtreeItem, Kdtree_ViewportSignXYFunc, int32_t, int32_t>;
extern ViewportSignKdtree _viewport_sign_kdtree;

void RebuildViewportKdtree();

#endif
