/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file house_type.h Declaration of basic house types and enums. */

#ifndef HOUSE_TYPE_H
#define HOUSE_TYPE_H

#include "core/enum_type.hpp"

/* [ESTUDO - CABECALHOS *_type.h, FORWARD DECLARATION E ENUMBITSET]
 * No OpenTTD, arquivos terminados em `_type.h` expoem apenas tipos fundamentais, aliases e
 * enumeracoes de um subsistema (aqui, casas e edificios urbanos), minimizando dependencias
 * entre cabecalhos e reduzindo drasticamente o tempo de recompilacao do projeto.
 * Conceitos de C++ em destaque:
 * 1) Forward declaration (`struct HouseSpec;`): permite que outros cabecalhos declarem
 *    ponteiros ou referencias para `HouseSpec` sem precisar incluir sua definicao completa.
 * 2) `enum class HouseRandomTrigger : uint8_t`: enumeracao fortemente tipada (nao vaza nomes
 *    para o escopo global nem converte implicitamente para `int`) com tamanho fixo de 1 byte.
 * 3) `EnumBitSet<HouseRandomTrigger, uint8_t>`: template proprio do OpenTTD que substitui
 *    flags inteiras propensas a erro por um conjunto de bits tipado para gatilhos aleatorios
 *    do ciclo de tiles (usado inclusive por edificios NewGRF multi-tile).
 */
typedef uint16_t HouseID; ///< OpenTTD ID of house types.
typedef uint16_t HouseClassID; ///< Classes of houses.

struct HouseSpec;

/** Randomisation triggers for houses */
enum class HouseRandomTrigger : uint8_t {
	/** The tile of the house has been triggered during the tileloop. */
	TileLoop,
	/**
	 * The top tile of a (multitile) building has been triggered during and all
	 * the tileloop other tiles of the same building get the same random value.
	 */
	TileLoopNorth,
};

/** Bitset of \c HouseRandomTrigger elements. */
using HouseRandomTriggers = EnumBitSet<HouseRandomTrigger, uint8_t>;

#endif /* HOUSE_TYPE_H */
