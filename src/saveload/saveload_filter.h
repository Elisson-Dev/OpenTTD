/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file saveload_filter.h Declaration of filters used for saving and loading savegames. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO: PADRÃO DECORATOR E std::shared_ptr]
 * Como o OpenTTD suporta salvar/carregar em múltiplos formatos de compressão (sem compressão, zlib,
 * LZMA, LZO) E também enviar um save inteiro pela rede para um novo jogador no multiplayer sem
 * duplicar código de serialização?
 *
 * Usando o padrão **Decorator / Cadeia de Filtros**:
 * - `LoadFilter` (leitura) e `SaveFilter` (escrita) são interfaces abstratas (`= 0`).
 * - Cada filtro guarda um ponteiro `chain` para o próximo filtro da cadeia.
 *   Exemplo ao salvar: `Motor SaveLoad -> LZMASaveFilter (comprime) -> FileWriter (grava no disco)`
 *   Exemplo na rede:   `Motor SaveLoad -> LZMASaveFilter (comprime) -> PacketWriter (envia via TCP)`!
 *
 * [ESTUDO - std::shared_ptr vs std::unique_ptr]
 * Diferente do `std::unique_ptr` (1 único dono), `std::shared_ptr<T>` permite posse COMPARTILHADA
 * usando um contador de referências interno: o objeto só é destruído automaticamente quando o ÚLTIMO
 * `shared_ptr` que aponta para ele sair de escopo. `std::make_shared<T>(...)` cria objeto + contador
 * em uma única alocação de memória!
 */
#ifndef SAVELOAD_FILTER_H
#define SAVELOAD_FILTER_H

/** Interface for filtering a savegame till it is loaded. */
struct LoadFilter {
	/** Chained to the (savegame) filters. */
	std::shared_ptr<LoadFilter> chain;

	/**
	 * Initialise this filter.
	 * @param chain The next filter in this chain.
	 */
	LoadFilter(std::shared_ptr<LoadFilter> chain) : chain(std::move(chain))
	{
	}

	/** Ensure the destructor of the sub classes are called as well. */
	virtual ~LoadFilter() = default;

	/**
	 * Read a given number of bytes from the savegame.
	 * @param buf The bytes to read.
	 * @param len The number of bytes to read.
	 * @return The number of actually read bytes.
	 */
	virtual size_t Read(uint8_t *buf, size_t len) = 0;

	/**
	 * Reset this filter to read from the beginning of the file.
	 */
	virtual void Reset()
	{
		this->chain->Reset();
	}
};

/**
 * Instantiator for a load filter.
 * @param chain The next filter in this chain.
 * @tparam T    The type of load filter to create.
 * @return The created load filter.
 */
template <typename T> std::shared_ptr<LoadFilter> CreateLoadFilter(std::shared_ptr<LoadFilter> chain)
{
	return std::make_shared<T>(chain);
}

/** Interface for filtering a savegame till it is written. */
struct SaveFilter {
	/** Chained to the (savegame) filters. */
	std::shared_ptr<SaveFilter> chain;

	/**
	 * Initialise this filter.
	 * @param chain The next filter in this chain.
	 */
	SaveFilter(std::shared_ptr<SaveFilter> chain) : chain(std::move(chain))
	{
	}

	/** Ensure the destructor of the sub classes are called as well. */
	virtual ~SaveFilter() = default;

	/**
	 * Write a given number of bytes into the savegame.
	 * @param buf The bytes to write.
	 * @param len The number of bytes to write.
	 */
	virtual void Write(const uint8_t *buf, size_t len) = 0;

	/**
	 * Prepare everything to finish writing the savegame.
	 */
	virtual void Finish()
	{
		if (this->chain != nullptr) this->chain->Finish();
	}
};

/**
 * Instantiator for a save filter.
 * @param chain             The next filter in this chain.
 * @param compression_level The requested level of compression.
 * @tparam T                The type of save filter to create.
 * @return The created save filter.
 */
template <typename T> std::shared_ptr<SaveFilter> CreateSaveFilter(std::shared_ptr<SaveFilter> chain, uint8_t compression_level)
{
	return std::make_shared<T>(chain, compression_level);
}

#endif /* SAVELOAD_FILTER_H */
