/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_storage.h Functionality related to the temporary and persistent storage arrays for NewGRFs. */

/*
 * [ESTUDO - MINI-VM & ALGORITMOS INTELIGENTES: Registradores do NewGRF]
 * Mods NewGRF funcionam como pequenos programas que precisam de "memória RAM"
 * própria durante cálculos complexos (ex: uma indústria customizada guardando
 * estoques internos ou contando quantas entregas recebeu).
 *
 * Este arquivo implementa dois bancos de registradores (arrays de inteiros de
 * 32 bits) usando técnicas clássicas de otimização em C++:
 * 1. `PersistentStorageArray`: memória persistente (salva no savegame!) com
 *    **Copy-on-Write (CoW)** para desfazer alterações feitas durante testes de
 *    comando (`DoCommand` em modo teste) ou redesenho de GUI;
 * 2. `TemporaryStorageArray`: memória temporária zerada em **O(1)** (1 única
 *    instrução!) usando um **contador de geração (`init_key`)**, evitando zerar
 *    centenas de bytes a cada chamada de callback!
 */

#ifndef NEWGRF_STORAGE_H
#define NEWGRF_STORAGE_H

#include "core/pool_type.hpp"
#include "newgrf.h"
#include "tile_type.h"

/*
 * [ESTUDO - CONEXÃO COM A ETAPA 2 (Comandos em 2 Fases): Modo de Persistência]
 * Lembra que no OpenTTD todo comando roda primeiro em **modo Teste** (sem poder
 * alterar o estado do jogo) e só depois em **modo Execução**?
 * E que desenhar a tela (thread de vídeo / GUI) TAMBÉM chama callbacks NewGRF
 * e jamais pode alterar o estado da simulação (senão causaria desync!)?
 *
 * `BasePersistentStorageArray::AreChangesPersistent()` resolve isso: alterações
 * em registradores persistentes só viram definitivas dentro de `gameloop` ou
 * `command` quando `!testmode`. Fora disso, qualquer escrita é revertida!
 */
/**
 * Mode switches to the behaviour of persistent storage array.
 */
enum PersistentStorageMode : uint8_t {
	PSM_ENTER_GAMELOOP,   ///< Enter the gameloop, changes will be permanent.
	PSM_LEAVE_GAMELOOP,   ///< Leave the gameloop, changes will be temporary.
	PSM_ENTER_COMMAND,    ///< Enter command scope, changes will be permanent.
	PSM_LEAVE_COMMAND,    ///< Leave command scope, revert to previous mode.
	PSM_ENTER_TESTMODE,   ///< Enter command test mode, changes will be temporary.
	PSM_LEAVE_TESTMODE,   ///< Leave command test mode, revert to previous mode.
};

/**
 * Base class for all persistent NewGRF storage arrays. Nothing fancy, only here
 * so we have a generalised access to the virtual methods.
 */
struct BasePersistentStorageArray {
	GrfID grfid{}; ///< GRFID associated to this persistent storage. A value of zero means "default".
	GrfSpecFeature feature = GrfSpecFeature::Invalid; ///< NOSAVE: Used to identify in the owner of the array in debug output.
	TileIndex tile = INVALID_TILE; ///< NOSAVE: Used to identify in the owner of the array in debug output.

	virtual ~BasePersistentStorageArray();

	static void SwitchMode(PersistentStorageMode mode, bool ignore_prev_mode = false);

protected:
	/**
	 * Discard temporary changes.
	 */
	virtual void ClearChanges() = 0;

	/**
	 * Check whether currently changes to the storage shall be persistent or
	 * temporary till the next call to ClearChanges().
	 * @return \c true iff the changes should be persisted or not. For example, when testing commands we do not persist the changes.
	 */
	static bool AreChangesPersistent() { return (gameloop || command) && !testmode; }

private:
	static bool gameloop;
	static bool command;
	static bool testmode;
};

/*
 * [ESTUDO - ENGENHARIA DE PERFORMANCE: Copy-on-Write (Cópia Sob Escrita)]
 * Em vez de fazer backup do array de 256 inteiros ANTES de todo callback (o que
 * desperdiçaria memória e CPU porque a maioria dos callbacks apenas LÊ valores),
 * `PersistentStorageArray` adota **Copy-on-Write (CoW)**:
 * - `prev_storage` começa como `nullptr` (0 bytes extras alocados);
 * - Na PRIMEIRA chamada a `StoreValue` fora do modo persistente, ele aloca o
 *   backup (`std::make_unique<StorageType>(this->storage)`) e se registra via
 *   `AddChangedPersistentStorage(this)`;
 * - No fim do modo teste, `ClearChanges()` restaura `*this->prev_storage` e
 *   libera o backup (`prev_storage.reset()`).
 */
/**
 * Class for persistent storage of data.
 * On #ClearChanges that data is either reverted or saved.
 * @tparam TYPE the type of variable to store.
 * @tparam SIZE the size of the array.
 */
template <typename TYPE, uint SIZE>
struct PersistentStorageArray : BasePersistentStorageArray {
	using StorageType = std::array<TYPE, SIZE>;

	StorageType storage{}; ///< Memory for the storage array
	std::unique_ptr<StorageType> prev_storage{}; ///< Temporary memory to store previous state so it can be reverted, e.g. for command tests.

	/**
	 * Stores some value at a given position.
	 * If there is no backup of the data that backup is made and then
	 * we write the data.
	 * @param pos   the position to write at
	 * @param value the value to write
	 */
	void StoreValue(uint pos, int32_t value)
	{
		/* Out of the scope of the array */
		if (pos >= SIZE) return;

		/* The value hasn't changed, so we pretend nothing happened.
		 * Saves a few cycles and such and it's pretty easy to check. */
		if (this->storage[pos] == value) return;

		/* We do not have made a backup; lets do so */
		if (AreChangesPersistent()) {
			assert(!this->prev_storage);
		} else if (!this->prev_storage) {
			this->prev_storage = std::make_unique<StorageType>(this->storage);

			/* We only need to register ourselves when we made the backup
			 * as that is the only time something will have changed */
			AddChangedPersistentStorage(this);
		}

		this->storage[pos] = value;
	}

	/**
	 * Gets the value from a given position.
	 * @param pos the position to get the data from
	 * @return the data from that position
	 */
	TYPE GetValue(uint pos) const
	{
		/* Out of the scope of the array */
		if (pos >= SIZE) return 0;

		return this->storage[pos];
	}

	void ClearChanges() override
	{
		if (this->prev_storage) {
			this->storage = *this->prev_storage;
			this->prev_storage.reset();
		}
	}
};


/*
 * [ESTUDO - ALGORITMO CLÁSSICO: Limpeza de Array em O(1) com Contador de Geração]
 * Um callback NewGRF pode rodar dezenas de milhares de vezes por segundo, e os
 * 256 registradores temporários precisam começar sempre em `0`. Fazer `memset`
 * de 1 KB toda vez custaria caro!
 *
 * Truque genial da computação (**Generation Counter / Timestamped Array**):
 * - Cada posição `pos` guarda em `init[pos]` o número da geração (`init_key`)
 *   em que foi escrita;
 * - Ao ler (`GetValue`), se `init[pos] != init_key`, o valor pertence a uma
 *   execução antiga -> retorna `0` sem precisar ter zerado a memória!
 * - Para limpar o array inteiro em `ClearChanges()`, basta incrementar
 *   `this->init_key++` em tempo O(1)! Só quando `uint16_t` dá a volta completa
 *   (após 65.535 usos, voltando a `0`) é que o vetor `init` é realmente zerado.
 */
/**
 * Class for temporary storage of data.
 * On #ClearChanges that data is always zero-ed.
 * @tparam TYPE the type of variable to store.
 * @tparam SIZE the size of the array.
 */
template <typename TYPE, uint SIZE>
struct TemporaryStorageArray {
	using StorageType = std::array<TYPE, SIZE>;
	using StorageInitType = std::array<uint16_t, SIZE>;

	StorageType storage{}; ///< Memory for the storage array
	StorageInitType init{}; ///< Storage has been assigned, if this equals 'init_key'.
	uint16_t init_key = 1; ///< Magic key to 'init'.

	/**
	 * Stores some value at a given position.
	 * @param pos   the position to write at
	 * @param value the value to write
	 */
	void StoreValue(uint pos, int32_t value)
	{
		/* Out of the scope of the array */
		if (pos >= SIZE) return;

		this->storage[pos] = value;
		this->init[pos] = this->init_key;
	}

	/**
	 * Gets the value from a given position.
	 * @param pos the position to get the data from
	 * @return the data from that position
	 */
	TYPE GetValue(uint pos) const
	{
		/* Out of the scope of the array */
		if (pos >= SIZE) return 0;

		if (this->init[pos] != this->init_key) {
			/* Unassigned since last call to ClearChanges */
			return 0;
		}

		return this->storage[pos];
	}

	void ClearChanges()
	{
		/* Increment init_key to invalidate all storage */
		this->init_key++;
		if (this->init_key == 0) {
			/* When init_key wraps around, we need to reset everything */
			this->init = {};
			this->init_key = 1;
		}
	}
};

void AddChangedPersistentStorage(BasePersistentStorageArray *storage);

typedef PersistentStorageArray<int32_t, 16> OldPersistentStorage;

using PersistentStorageID = PoolID<uint32_t, struct PersistentStorageIDTag, 0xFF000, 0xFFFFF>;

struct PersistentStorage;
using PersistentStoragePool = Pool<PersistentStorage, PersistentStorageID, 1>;

extern PersistentStoragePool _persistent_storage_pool;

/**
 * Class for pooled persistent storage of data.
 */
struct PersistentStorage : PersistentStorageArray<int32_t, 256>, PersistentStoragePool::PoolItem<&_persistent_storage_pool> {
	/**
	 * Create the pooled storage.
	 * @param index The unique identifier of the pool item.
	 * @param grfid The NewGRF this storage is of.
	 * @param feature The feature associated with this storage.
	 * @param tile The tile associated with this storage.
	 */
	PersistentStorage(PersistentStorageID index, GrfID grfid, GrfSpecFeature feature, TileIndex tile) : PersistentStoragePool::PoolItem<&_persistent_storage_pool>(index)
	{
		this->grfid = grfid;
		this->feature = feature;
		this->tile = tile;
	}
};

/*
 * [ESTUDO - C++17: `static_assert` com `decltype` e `std::tuple_size_v`]
 * Esta linha é verificada pelo compilador ANTES mesmo de gerar o executável:
 * garante que o formato atual (`PersistentStorage`, 256 posições) é sempre
 * maior ou igual ao formato antigo de savegames (`OldPersistentStorage`, 16
 * posições), evitando estouro de buffer ao carregar saves antigos.
 * - `decltype(...)` descobre o tipo exato do campo `storage` (`std::array`);
 * - `std::tuple_size_v<...>` extrai o tamanho fixo desse `std::array` na compilação.
 */
static_assert(std::tuple_size_v<decltype(OldPersistentStorage::storage)> <= std::tuple_size_v<decltype(PersistentStorage::storage)>);

#endif /* NEWGRF_STORAGE_H */
