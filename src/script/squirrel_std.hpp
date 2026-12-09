/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file squirrel_std.hpp Defines the Squirrel Standard Function class. */

#ifndef SQUIRREL_STD_HPP
#define SQUIRREL_STD_HPP

#include "squirrel.hpp"

/* [ESTUDO - PROTEÇÃO CONTRA MACROS DE PLATAFORMA (#UNDEF)]
 * Em sistemas Apple (macOS), cabeçalhos legados do SDK definem uma macro de pré-processador
 * chamada `require`. Como macros fazem substituição textual cega antes da compilação C++,
 * essa definição quebraria a assinatura do método `SquirrelStd::require` abaixo. O bloco
 * `#if defined(__APPLE__)` / `#undef require` neutraliza essa colisão de nomes de forma segura.
 */
#if defined(__APPLE__)
/* Which idiotic system makes 'require' a macro? :s Oh well.... */
#undef require
#endif /* __APPLE__ */

/* [ESTUDO - INTERFACE NATIVA C++ -> SQUIRREL E CONVENÇÃO DE PILHA]
 * `SquirrelStd` agrupa funções estáticas C++ expostas como comandos globais dentro dos scripts
 * Squirrel (`min`, `max`, `require`, `notifyallexceptions`), garantindo comportamento idêntico
 * e determinístico em todas as plataformas (essencial para multiplayer sem dessincronização).
 * Todas seguem a convenção de chamada da VM Squirrel: recebem `HSQUIRRELVM vm`, leem argumentos
 * da pilha da VM, empilham o resultado e retornam um `SQInteger` indicando quantos valores foram
 * devolvidos (ou código de erro). As funções livres no final separam o registro completo
 * (`squirrel_register_std`, durante o jogo) do registro mínimo (`squirrel_register_global_std`,
 * usado apenas na descoberta inicial de scripts).
 */
/**
 * By default we want to give a set of standard commands to a SQ script.
 * Most of them are easy wrappers around internal functions. Of course we
 *  could just as easy include things like the stdmath of SQ, but of those
 *  functions we are sure they work on all our supported targets.
 */
class SquirrelStd {
public:

	/**
	 * Get the lowest of two integers.
	 * @param vm The virtual machine to get the integers from, and write the result to.
	 * @return The number of stack spaces to pop.
	 */
	static SQInteger min(HSQUIRRELVM vm);

	/**
	 * Get the highest of two integers.
	 * @param vm The virtual machine to get the integers from, and write the result to.
	 * @return The number of stack spaces to pop.
	 */
	static SQInteger max(HSQUIRRELVM vm);

	/**
	 * Load another file on runtime.
	 * @note This is always loaded on the root-level, no matter where you call this.
	 * @note The filename is always relative from the script it is called from. Absolute calls are NOT allowed!
	 * @param vm The virtual machine to load the file into.
	 * @return \c 0 upon success, or any other integer upon failure.
	 */
	static SQInteger require(HSQUIRRELVM vm);

	/**
	 * Enable/disable stack trace showing for handled exceptions.
	 * @param vm The virtual machine to change the notifications for.
	 * @return \c 0 upon success, or any other integer upon failure.
	 */
	static SQInteger notifyallexceptions(HSQUIRRELVM vm);
};

/**
 * Register all standard functions we want to give to a script.
 * @param engine The engine to register the standard function to.
 */
void squirrel_register_std(Squirrel &engine);

/**
 * Register all standard functions that are available on first startup.
 * @note this set is very limited, and is only meant to load other scripts and things like that.
 * @param engine The engine to register the functions to.
 */
void squirrel_register_global_std(Squirrel &engine);

#endif /* SQUIRREL_STD_HPP */
