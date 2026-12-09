/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file squirrel_class.hpp Defines templates for converting C++ classes to Squirrel classes. */

/*
 * [ESTUDO - METAPROGRAMAÇÃO C++: Expondo Classes C++ para Scripts (Binding / FFI)]
 * Como fazer um script escrito em Squirrel chamar um método de uma classe C++
 * real (por exemplo, `AIVehicle.BuildVehicle(depot, engine)`) sem precisar
 * escrever centenas de funções adaptadoras na mão?
 *
 * A solução está aqui: `DefSQClass<CL, ST>` é uma **classe template** que gera
 * automaticamente a "cola" (binding / FFI — *Foreign Function Interface*) em
 * tempo de compilação!
 * - `CL`: a classe C++ que estamos expondo (ex: `ScriptVehicle`);
 * - `ST`: um **parâmetro de template não-tipo** (*Non-Type Template Parameter*):
 *   recebe o valor `ScriptType::AI` ou `ScriptType::GS` já na compilação!
 *
 * O registro segue um padrão de "abertura e fechamento" na pilha da VM:
 *   1. `PreRegister(engine)` -> abre a definição da classe na VM;
 *   2. `AddConstructor` / `DefSQMethod` / `DefSQConst` -> registra membros;
 *   3. `PostRegister(engine)` -> fecha e publica a classe no escopo global.
 */

#ifndef SQUIRREL_CLASS_HPP
#define SQUIRREL_CLASS_HPP

#include "squirrel_helper.hpp"

/**
 * The template to define classes in Squirrel. It takes care of the creation
 *  and calling of such classes, to minimize the API layer.
 */
template <class CL, ScriptType ST>
class DefSQClass {
private:
	std::string_view classname;

public:
	DefSQClass(std::string_view _classname) :
		classname(_classname)
	{}

	/*
	 * [ESTUDO - C++ TEMPLATES & PONTEIROS PARA MÉTODO (`template <typename Func>`)]
	 * Quando chamamos `DefSQMethod(engine, &ScriptTile::GetHeight, "GetHeight", ...)`,
	 * o compilador deduz automaticamente o tipo exato `Func` do ponteiro para método
	 * (incluindo todos os tipos de argumentos e o tipo de retorno!).
	 *
	 * Em seguida, ele instancia o adaptador `DefSQNonStaticCallback<CL, Func, ST>`
	 * (definido em `squirrel_helper.hpp`), que sabe desempacotar cada argumento da
	 * pilha do Squirrel, chamar o método C++ e empilhar o resultado de volta.
	 *
	 * Curiosidade de baixo nível sobre `&function_proc, sizeof(function_proc)`:
	 * Em C++, um ponteiro para método de classe NÃO tem necessariamente o mesmo
	 * tamanho de um ponteiro comum (`void *`) — pode ter 8, 16 ou mais bytes!
	 * Por isso copiamos seus bytes exatos (`sizeof(function_proc)`) para dentro do
	 * `userdata` da função na VM Squirrel.
	 */
	/**
	 * This defines a method inside a class for Squirrel with defined params.
	 * @note If you define params, make sure that the first param is always 'x',
	 *  which is the 'this' inside the function. This is hidden from the rest
	 *  of the code, but without it calling your function will fail!
	 * @param engine The engine to add the function to.
	 * @param function_proc The actual function to call.
	 * @param function_name The name of the function.
	 * @param params String describing the types of the parameters.
	 * @param suspendable Whether this function can be suspended, or not.
	 */
	template <typename Func>
	void DefSQMethod(Squirrel &engine, Func function_proc, std::string_view function_name, std::string_view params = {}, bool suspendable = false)
	{
		using namespace SQConvert;
		engine.AddMethod(function_name, DefSQNonStaticCallback<CL, Func, ST>, params, &function_proc, sizeof(function_proc), suspendable);
	}

	/**
	 * This defines a method inside a class for Squirrel, which has access to the 'engine' (experts only!).
	 * @param engine The engine to add the function to.
	 * @param function_proc The actual function to call.
	 * @param function_name The name of the function.
	 * @param suspendable Whether this function can be suspended, or not.
	 */
	template <typename Func>
	void DefSQAdvancedMethod(Squirrel &engine, Func function_proc, std::string_view function_name, bool suspendable = false)
	{
		using namespace SQConvert;
		engine.AddMethod(function_name, DefSQAdvancedNonStaticCallback<CL, Func, ST>, {}, &function_proc, sizeof(function_proc), suspendable);
	}

	/**
	 * This defines a static method inside a class for Squirrel with defined params.
	 * @note If you define params, make sure that the first param is always 'x',
	 *  which is the 'this' inside the function. This is hidden from the rest
	 *  of the code, but without it calling your function will fail!
	 * @param engine The engine to add the function to.
	 * @param function_proc The actual function to call.
	 * @param function_name The name of the function.
	 * @param params String describing the types of the parameters.
	 * @param suspendable Whether this function can be suspended, or not.
	 */
	template <typename Func>
	void DefSQStaticMethod(Squirrel &engine, Func function_proc, std::string_view function_name, std::string_view params = {}, bool suspendable = false)
	{
		using namespace SQConvert;
		engine.AddMethod(function_name, DefSQStaticCallback<CL, Func>, params, &function_proc, sizeof(function_proc), suspendable);
	}

	/**
	 * This defines a static method inside a class for Squirrel, which has access to the 'engine' (experts only!).
	 * @param engine The engine to add the function to.
	 * @param function_proc The actual function to call.
	 * @param function_name The name of the function.
	 * @param suspendable Whether this function can be suspended, or not.
	 */
	template <typename Func>
	void DefSQAdvancedStaticMethod(Squirrel &engine, Func function_proc, std::string_view function_name, bool suspendable = false)
	{
		using namespace SQConvert;
		engine.AddMethod(function_name, DefSQAdvancedStaticCallback<CL, Func>, {}, &function_proc, sizeof(function_proc), suspendable);
	}

	template <typename Var>
	void DefSQConst(Squirrel &engine, Var value, std::string_view var_name)
	{
		engine.AddConst(var_name, value);
	}

	/*
	 * [ESTUDO - C++: Sobrecarga de Métodos (`PreRegister` com e sem herança)]
	 * Duas versões de `PreRegister`: a primeira cria uma classe independente;
	 * a segunda recebe `parent_class` para registrar herança dentro da própria
	 * linguagem Squirrel (espelhando a hierarquia de classes C++!).
	 */
	void PreRegister(Squirrel &engine)
	{
		engine.AddClassBegin(this->classname);
	}

	void PreRegister(Squirrel &engine, std::string_view parent_class)
	{
		engine.AddClassBegin(this->classname, parent_class);
	}

	template <typename Func>
	void AddConstructor(Squirrel &engine, std::string_view params)
	{
		using namespace SQConvert;
		engine.AddMethod("constructor", DefSQConstructorCallback<CL, Func>, params);
	}

	void AddSQAdvancedConstructor(Squirrel &engine)
	{
		using namespace SQConvert;
		engine.AddMethod("constructor", DefSQAdvancedConstructorCallback<CL>);
	}

	void PostRegister(Squirrel &engine)
	{
		engine.AddClassEnd();
	}

	/**
	 * Helper to start a scoped enumeration. Make sure to call #AddScopedEnumEnd when the enumeration is done.
	 * @param engine The engine to add the enumeration to.
	 * @param enum_name The name of the enumeration.
	 */
	void AddScopedEnumBegin(Squirrel &engine, std::string_view enum_name)
	{
		engine.AddScopedEnumBegin(enum_name);
	}

	/**
	 * Helper to end a scoped enumeration.
	 * @param engine The engine to end the enumeration in.
	 */
	void AddScopedEnumEnd(Squirrel &engine)
	{
		engine.AddScopedEnumEnd();
	}
};

#endif /* SQUIRREL_CLASS_HPP */
