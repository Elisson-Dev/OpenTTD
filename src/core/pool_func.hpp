/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file pool_func.hpp Some methods of Pool are placed here in order to reduce compilation time and binary size. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Em C++, métodos de classes template normalmente precisam ficar em arquivos de cabeçalho (`.hpp`).
 * Porém, se colocarmos implementações grandes dentro de `pool_type.hpp` (que é incluído em quase
 * todo o projeto), o compilador teria que compilar esse código centenas de vezes!
 *
 * Solução arquitetural do OpenTTD:
 * - `pool_type.hpp` fica leve e é incluído em todo lugar.
 * - `pool_func.hpp` (este arquivo) só é incluído no `.cpp` dono de cada pool, onde a macro
 *   `INSTANTIATE_POOL_METHODS(Nome)` no final força o compilador a gerar o código binário UMA única vez.
 */
#ifndef POOL_FUNC_HPP
#define POOL_FUNC_HPP

#include "bitmath_func.hpp"
#include "math_func.hpp"
#include "pool_type.hpp"
#include "../error_func.h"

#include "../saveload/saveload_error.hpp" // SlErrorCorruptFmt

/*
 * [ESTUDO - MACRO AUXILIAR PARA EVITAR REPETIÇÃO]
 * A barra invertida `\` no final de cada linha permite criar uma macro de múltiplas linhas.
 * Assim evitamos repetir `template <class Titem, ...> requires ...` em cada método abaixo.
 * Repare no `#undef DEFINE_POOL_METHOD` perto do fim do arquivo: boa prática para não poluir
 * o resto do código com macros internas.
 */
/**
 * Helper for defining the method's signature.
 * @param type The return type of the method.
 */
#define DEFINE_POOL_METHOD(type) \
	template <class Titem, typename Tindex, size_t Tgrowth_step, PoolType Tpool_type, bool Tcache> \
	requires std::is_base_of_v<PoolIDBase, Tindex> \
	type Pool<Titem, Tindex, Tgrowth_step, Tpool_type, Tcache>

/*
 * [ESTUDO - CRESCIMENTO SOB DEMANDA E MANIPULAÇÃO DE BITMAP]
 * O pool cresce em blocos de `Tgrowth_step` (`Align(index + 1, Tgrowth_step)`) até o teto `MAX_SIZE`.
 * Os `if` abaixo cuidam dos bits "sobrando" na última palavra do `used_bitmap` quando o tamanho
 * do pool não é múltiplo de 64 (em CPUs 64-bit):
 * - `~static_cast<BitmapStorage>(0)` gera uma palavra com TODOS os bits iguais a `1` (`0xFFFFFFFFFFFFFFFF`).
 * - Deslocando com `<<` e aplicando `&=` / `|=`, garantimos que bits além de `new_size` fiquem marcados
 *   como "ocupados" (`1`) para que `FindFirstFree()` nunca tente alocar um índice fora dos limites!
 */
/**
 * Resizes the pool so 'index' can be addressed
 * @param index index we will allocate later
 * @pre index >= this->size
 * @pre index < MAX_SIZE
 */
DEFINE_POOL_METHOD(inline void)::ResizeFor(size_t index)
{
	assert(index >= this->data.size());
	assert(index < MAX_SIZE);

	size_t old_size = this->data.size();
	size_t new_size = std::min(MAX_SIZE, Align(index + 1, Tgrowth_step));

	this->data.resize(new_size);
	this->used_bitmap.resize(Align(new_size, BITMAP_SIZE) / BITMAP_SIZE);
	if (old_size % BITMAP_SIZE != 0) {
		/* Already-allocated bits above old size are now unused. */
		this->used_bitmap[old_size / BITMAP_SIZE] &= ~((~static_cast<BitmapStorage>(0)) << (old_size % BITMAP_SIZE));
	}
	if (new_size % BITMAP_SIZE != 0) {
		/* Bits above new size are considered used. */
		this->used_bitmap[new_size / BITMAP_SIZE] |= (~static_cast<BitmapStorage>(0)) << (new_size % BITMAP_SIZE);
	}
}

/*
 * [ESTUDO - BUSCA RÁPIDA DE SLOT LIVRE COM INVERSÃO DE BITS (~)]
 * No `used_bitmap`, bit `1` = ocupado e bit `0` = livre.
 * - `BitmapStorage available = ~(*it);` inverte TODOS os 64 bits de uma vez! Agora bit `1` = LIVRE!
 * - Se `available == 0`, todos os 64 slots daquela palavra estão ocupados — pulamos 64 itens em 1 ciclo!
 * - Caso contrário, `FindFirstBit(available)` encontra instantaneamente a posição do primeiro bit `1`.
 * - Se não achou nenhum livre até o final, redimensiona o pool (`ResizeFor`) se ainda não chegou em `MAX_SIZE`.
 */
/**
 * Searches for first free index
 * @return first free index, NO_FREE_ITEM on failure
 */
DEFINE_POOL_METHOD(inline size_t)::FindFirstFree()
{
	for (auto it = std::next(std::begin(this->used_bitmap), this->first_free / BITMAP_SIZE); it != std::end(this->used_bitmap); ++it) {
		BitmapStorage available = ~(*it);
		if (available == 0) continue;
		return std::distance(std::begin(this->used_bitmap), it) * BITMAP_SIZE + FindFirstBit(available);
	}

	assert(this->first_unused == this->data.size());

	if (this->first_unused < MAX_SIZE) {
		this->ResizeFor(this->first_unused);
		return this->first_unused;
	}

	assert(this->first_unused == MAX_SIZE);

	return NO_FREE_ITEM;
}

/*
 * [ESTUDO - REUSO DE CACHE (Tcache) E reinterpret_cast]
 * - Se `Tcache` estiver ativo e houver um bloco na lista `alloc_cache`, pegamos o primeiro nó da lista
 *   (como um `pop` em uma pilha — tempo O(1), sem chamar o alocador do sistema!).
 * - Caso contrário, pedimos `size` bytes brutos ao `this->allocator.allocate(size)`.
 * - `reinterpret_cast<Titem *>(...)`: conversão de baixo nível que reinterpreta um ponteiro bruto
 *   (ex: `uint8_t *` ou `AllocCache *`) como ponteiro para `Titem *`. Só deve ser usado em código
 *   de infraestrutura de memória onde garantimos o tamanho e o alinhamento corretos!
 */
/**
 * Makes given index valid
 * @param size size of item
 * @param index index of item
 * @pre index < this->size
 * @pre this->Get(index) == nullptr
 * @return The resulting allocation and pool-type index.
 */
DEFINE_POOL_METHOD(inline AllocationResult<Tindex>)::AllocateItem(size_t size, size_t index)
{
	assert(this->data[index] == nullptr);

	this->first_unused = std::max(this->first_unused, index + 1);
	this->items++;

	Titem *item;
	if (Tcache && this->alloc_cache != nullptr) {
		assert(sizeof(Titem) == size);
		item = reinterpret_cast<Titem *>(this->alloc_cache);
		this->alloc_cache = this->alloc_cache->next;
	} else {
		item = reinterpret_cast<Titem *>(this->allocator.allocate(size));
	}
	this->data[index] = item;
	SetBit(this->used_bitmap[index / BITMAP_SIZE], index % BITMAP_SIZE);
	/* MSVC complains about casting to narrower type, so first cast to the base type... then to the strong type. */
	return {item, static_cast<Tindex>(static_cast<Tindex::BaseType>(index))};
}

/**
 * Allocates new item
 * @param size size of item
 * @return The resulting allocation and pool-type index.
 * @note FatalError() on failure! (no free item)
 */
DEFINE_POOL_METHOD(AllocationResult<Tindex>)::GetNew(size_t size)
{
	size_t index = this->FindFirstFree();

#ifdef WITH_ASSERT
	assert(this->checked != 0);
	this->checked--;
#endif /* WITH_ASSERT */
	if (index == NO_FREE_ITEM) {
		FatalError("{}: no more free items", this->name);
	}

	this->first_free = index + 1;
	return this->AllocateItem(size, index);
}

/**
 * Allocates new item with given index
 * @param size size of item
 * @param index index of item
 * @return The resulting allocation and pool-type index.
 * @note SlErrorCorruptFmt() on failure! (index out of range or already used)
 */
DEFINE_POOL_METHOD(AllocationResult<Tindex>)::GetNew(size_t size, size_t index)
{
	if (index >= MAX_SIZE) {
		SlErrorCorruptFmt("{} index {} out of range ({})", this->name, index, MAX_SIZE);
	}

	if (index >= this->data.size()) this->ResizeFor(index);

	if (this->data[index] != nullptr) {
		SlErrorCorruptFmt("{} index {} already in use", this->name, index);
	}

	return this->AllocateItem(size, index);
}

/*
 * [ESTUDO - LIBERAÇÃO NO POOL E DESTRUIÇÃO COMPLETA (FreeItem / CleanPool)]
 * - Em `FreeItem`: se `Tcache` estiver ativo, devolve o endereço à cabeça da lista `alloc_cache`
 *   (operação `push` em O(1)); senão devolve ao alocador. Marca `data[index] = nullptr`, atualiza
 *   `first_free` para o menor índice livre conhecido e zera o bit no `used_bitmap` com `ClrBit`.
 * - Em `CleanPool`: percorre todos os slots chamando `delete this->Get(i);`. Em C++, executar `delete`
 *   em um ponteiro nulo (`nullptr`) é 100% seguro e simplesmente não faz nada!
 *   Por fim, `.clear()` + `.shrink_to_fit()` esvazia os vetores e devolve a memória ao sistema operacional.
 */
/**
 * Deallocates memory used by this index and marks item as free
 * @param size the size of the freed object
 * @param index item to deallocate
 * @pre unit is allocated (non-nullptr)
 * @note 'delete nullptr' doesn't cause call of this function, so it is safe
 */
DEFINE_POOL_METHOD(void)::FreeItem(size_t size, size_t index)
{
	assert(index < this->data.size());
	assert(this->data[index] != nullptr);
	if (Tcache) {
		AllocCache *ac = reinterpret_cast<AllocCache *>(this->data[index]);
		ac->next = this->alloc_cache;
		this->alloc_cache = ac;
	} else {
		this->allocator.deallocate(reinterpret_cast<uint8_t*>(this->data[index]), size);
	}
	this->data[index] = nullptr;
	this->first_free = std::min(this->first_free, index);
	this->items--;
	if (!this->cleaning) {
		ClrBit(this->used_bitmap[index / BITMAP_SIZE], index % BITMAP_SIZE);
		Titem::PostDestructor(index);
	}
}

/** Destroys all items in the pool and resets all member variables. */
DEFINE_POOL_METHOD(void)::CleanPool()
{
	this->cleaning = true;
	for (size_t i = 0; i < this->first_unused; i++) {
		delete this->Get(i); // 'delete nullptr;' is very valid
	}
	assert(this->items == 0);
	this->data.clear();
	this->data.shrink_to_fit();
	this->used_bitmap.clear();
	this->used_bitmap.shrink_to_fit();
	this->first_unused = this->first_free = 0;
	this->cleaning = false;

	if (Tcache) {
		while (this->alloc_cache != nullptr) {
			AllocCache *ac = this->alloc_cache;
			this->alloc_cache = ac->next;
			this->allocator.deallocate(reinterpret_cast<uint8_t*>(ac), sizeof(Titem));
		}
	}
}

#undef DEFINE_POOL_METHOD

/*
 * [ESTUDO - INSTANCIAÇÃO EXPLÍCITA DE TEMPLATE E OPERADOR ## EM MACROS]
 * - O operador `##` dentro de uma macro concatena tokens: se passarmos `Vehicle`, `name ## Pool` vira `VehiclePool`.
 * - `template void VehiclePool::CleanPool();` (sem `<>`) é uma **instanciação explícita**: ordena que o
 *   compilador gere o código de máquina daquele método template neste arquivo `.cpp`, para que todos os
 *   outros arquivos do projeto possam ligá-lo (link) sem precisar recompilar o template inteiro.
 */
/**
 * Force instantiation of pool methods so we don't get linker errors.
 * Only methods accessed from methods defined in pool.hpp need to be
 * forcefully instantiated.
 */
#define INSTANTIATE_POOL_METHODS(name) \
	template AllocationResult<name ## Pool::IndexType> name ## Pool::GetNew(size_t size); \
	template AllocationResult<name ## Pool::IndexType> name ## Pool::GetNew(size_t size, size_t index); \
	template void name ## Pool::FreeItem(size_t size, size_t index); \
	template void name ## Pool::CleanPool();

#endif /* POOL_FUNC_HPP */
