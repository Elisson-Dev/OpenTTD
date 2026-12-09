/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai_controller.sq.hpp Controller of Squirrel instances for AI scripts. */

#include "../script_controller.hpp"

/*
 * [ESTUDO - BINDING C++ -> SQUIRREL E ESPECIALIZACAO DE TEMPLATE (AI)]
 * Este arquivo registra a classe C++ `ScriptController` na maquina virtual
 * Squirrel sob o nome `AIController` para uso em scripts de Inteligencia Artificial.
 * Conceitos de C++ e arquitetura presentes aqui:
 * 1) Especializacao explicita de template (`template <>`): personaliza
 *    `PushClassName<ScriptController, ScriptType::AI>` para empilhar `"AIController"`
 *    na VM Squirrel, reaproveitando a mesma classe C++ entre AI e GameScript.
 * 2) Ponteiros para metodos estaticos e mascaras de tipo: `DefSQStaticMethod`
 *    vincula funcoes como `&ScriptController::Sleep` com assinaturas de validacao
 *    da VM (ex.: `".i"` exige inteiro, `".bs"` exige booleano e string).
 * 3) Escopo de registro: metodos entre `PreRegister` e `PostRegister` entram na
 *    classe; `import` e registrado apos `PostRegister` diretamente no escopo global.
 */

template <> SQInteger PushClassName<ScriptController, ScriptType::AI>(HSQUIRRELVM vm) { sq_pushstring(vm, "AIController"); return 1; }

void SQAIController_Register(Squirrel &engine)
{
	DefSQClass<ScriptController, ScriptType::AI> SQAIController("AIController");
	SQAIController.PreRegister(engine);

	SQAIController.DefSQStaticMethod(engine, &ScriptController::GetTick,           "GetTick",           ".");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::GetOpsTillSuspend, "GetOpsTillSuspend", ".");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::SetCommandDelay,   "SetCommandDelay",   ".i");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::Sleep,             "Sleep",             ".i");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::Break,             "Break",             ".s");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::GetSetting,        "GetSetting",        ".s");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::GetVersion,        "GetVersion",        ".");
	SQAIController.DefSQStaticMethod(engine, &ScriptController::Print,             "Print",             ".bs");

	SQAIController.PostRegister(engine);

	/* Register the import statement to the global scope */
	SQAIController.DefSQStaticMethod(engine, &ScriptController::Import,            "import",            ".ssi");
}
