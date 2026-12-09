/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_bytereader.cpp NewGRF byte buffer reader implementation. */

#include "../stdafx.h"
#include "../string_func.h"
#include "newgrf_bytereader.h"

#include "../safeguards.h"

/*
 * [ESTUDO - LEITURA BINÁRIA DE LARGURA VARIÁVEL E INVARIANTES COM NOT_REACHED()]
 * Embora a maioria dos métodos curtos de ByteReader fique inline em newgrf_bytereader.h
 * para eliminar sobrecarga de chamada em laços intensivos, ReadVarSize() fica separada
 * nesta unidade de tradução para centralizar o despacho dinâmico de largura (1, 2 ou 4 bytes).
 *
 * O protocolo NewGRF (como em VarAction2 e Action 0x0D) frequentemente codifica o tamanho
 * do operando em um campo do próprio stream:
 * - O switch delega para ReadByte(), ReadWord() ou ReadDWord() (todos little-endian) e
 *   promove o valor lido sem sinal (zero-extension) para uint32_t;
 * - Qualquer tamanho fora de {1, 2, 4} viola o contrato da função e aciona NOT_REACHED(),
 *   macro de asserção/invariante do OpenTTD que aborta em debug e orienta o otimizador.
 */

/**
 * Read a value of the given number of bytes.
 * @param size Number of bytes to read; must be 1, 2 or 4.
 * @returns Value read from buffer.
 */
uint32_t ByteReader::ReadVarSize(uint8_t size)
{
	switch (size) {
		case 1: return this->ReadByte();
		case 2: return this->ReadWord();
		case 4: return this->ReadDWord();
		default:
			NOT_REACHED();
			return 0;
	}
}
