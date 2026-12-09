/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file squirrel_helper_type.hpp Helper structs for converting Squirrel data structures to C++. */

#ifndef SQUIRREL_HELPER_TYPE_HPP
#define SQUIRREL_HELPER_TYPE_HPP

#include "script_object.hpp"

/* [ESTUDO - TEMPLATE ALIAS E ALOCADOR CUSTOMIZADO NA STL]
 * Este cabecalho conciso define o alias template `Array<Titem>` usado na ponte
 * entre arrays do Squirrel e a API C++ do OpenTTD. Em C++11+, `using` com
 * template (alias template) permite criar sinonimos parametrizados inclusive
 * com tipo padrao (`typename Titem = int32_t`).
 *
 * O detalhe arquitetural crucial esta no segundo parametro de `std::vector`:
 * `ScriptStdAllocator<Titem>`. Ao injetar esse alocador customizado compativel
 * com a STL, qualquer vetor criado para converter um array vindo de um script
 * tem sua memoria contabilizada dentro do limite (sandbox) daquele script,
 * impedindo que um script malicioso contorne o limite de RAM via API C++.
 */

/** Definition of a simple array. */
template <typename Titem = int32_t>
using Array = std::vector<Titem, ScriptStdAllocator<Titem>>;

#endif /* SQUIRREL_HELPER_TYPE_HPP */
