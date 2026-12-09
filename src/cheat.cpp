/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cheat.cpp Handling (loading/saving/initializing) of cheats. */

#include "stdafx.h"
#include "cheat_type.h"

#include "safeguards.h"

/* [ESTUDO - INICIALIZACAO AGREGADA E SEPARACAO DE ESTADO GLOBAL]
 * Este arquivo minimalista define a instancia global `_cheats` (estrutura `Cheats`
 * declarada em `cheat_type.h`) e sua rotina de reinicializacao ao iniciar/carregar
 * uma partida.
 *
 * Em C++ moderno, `_cheats = {};` faz atribuicao por lista vazia (value-initialization),
 * zerando ou aplicando os inicializadores padrao de cada membro com seguranca de tipos —
 * uma pratica muito superior ao antigo `memset(&_cheats, 0, sizeof(_cheats))` do C, que
 * e propenso a erros com tipos nao-triviais. Arquiteturalmente, separar o estado puro
 * aqui desacopla a persistencia (save/load) da interface grafica (`cheat_gui.cpp`).
 */

/** All the cheats. */
Cheats _cheats;

/** Reinitialise all the cheats. */
void InitializeCheats()
{
	_cheats = {};
}
