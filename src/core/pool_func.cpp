/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file pool_func.cpp Implementation of PoolBase methods. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Implementa os dois métodos não-template da classe base `PoolBase`:
 * - O destrutor `~PoolBase()`, que remove o pool da lista global ao encerrar o programa.
 * - `PoolBase::Clean()`, que usa polimorfismo para limpar todos os pools de determinados tipos de uma vez.
 */
#include "../stdafx.h"
#include "pool_type.hpp"

#include "../safeguards.h"

/*
 * [ESTUDO - std::ranges::find (C++20) E LIMPEZA DO VETOR GLOBAL]
 * - `std::ranges::find(*pools, this)`: algoritmo da biblioteca padrão C++20 que procura o ponteiro `this`
 *   dentro do vetor `*pools` (o asterisco `*` desreferencia o ponteiro `pools` para obter o `std::vector`).
 * - `pools->erase(...)`: remove o elemento encontrado do vetor.
 * - Quando o último pool for destruído (`pools->empty()`), deletamos o próprio vetor alocado com `new`
 *   em `PoolBase::GetPools()`, garantindo zero vazamento de memória ao encerrar o programa.
 */
/**
 * Destructor removes this object from the pool vector and
 * deletes the vector itself if this was the last item removed.
 */
/* virtual */ PoolBase::~PoolBase()
{
	PoolVector *pools = PoolBase::GetPools();
	pools->erase(std::ranges::find(*pools, this));
	if (pools->empty()) delete pools;
}

/*
 * [ESTUDO - POLIMORFISMO EM AÇÃO (CleanPool)]
 * Percorremos todos os pools registrados como ponteiros para a classe base (`PoolBase *pool`).
 * Quando chamamos `pool->CleanPool()`, como `CleanPool` é `virtual`, o C++ descobre em tempo de
 * execução qual é o pool concreto (VehiclePool, TownPool, StationPool, etc.) e executa a versão certa!
 */
/**
 * Clean all pools of given type.
 * @param pt pool types to clean.
 */
/* static */ void PoolBase::Clean(PoolTypes pt)
{
	for (PoolBase *pool : *PoolBase::GetPools()) {
		if (pt.Test(pool->type)) pool->CleanPool();
	}
}
