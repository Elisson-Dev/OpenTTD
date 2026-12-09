/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_execmode.cpp Implementation of ScriptExecMode. */

#include "../../stdafx.h"
#include "script_execmode.hpp"
#include "../script_instance.hpp"
#include "../script_fatalerror.hpp"

#include "../../safeguards.h"

/* [ESTUDO - RAII, PILHA IMPLICITA E CONTROLE DE EXCECOES EM MODO DE EXECUCAO]
 * Este arquivo implementa ScriptExecMode usando o padrao RAII (Scope Guard):
 * ao construir o objeto, o modo anterior (ponteiro de funcao last_mode e
 * last_instance) e salvo e substituido por &ScriptExecMode::ModeProc.
 * ModeProc() retorna true, instruindo o subsistema DoCommand a executar a acao
 * de fato no mapa (diferente do modo de teste, que apenas simula custos).
 * No destrutor (~ScriptExecMode), o estado anterior e restaurado automaticamente.
 * Repare na separacao arquitetural de FinalRelease(): validar a ordem LIFO
 * (pilha) e lancar Script_FatalError ocorre antes do destrutor, pois lancar
 * excecoes dentro de um destrutor em C++ e perigoso (pode acionar std::terminate).
 */

bool ScriptExecMode::ModeProc()
{
	/* In execution mode we only return 'true', telling the DoCommand it
	 *  should continue with the real execution of the command. */
	return true;
}

ScriptExecMode::ScriptExecMode()
{
	this->last_mode     = this->GetDoCommandMode();
	this->last_instance = this->GetDoCommandModeInstance();
	this->SetDoCommandMode(&ScriptExecMode::ModeProc, this);
}

void ScriptExecMode::FinalRelease()
{
	if (this->GetDoCommandModeInstance() != this) {
		/* Ignore this error if the script is not alive. */
		if (ScriptObject::GetActiveInstance().IsAlive()) {
			throw Script_FatalError("ScriptExecMode object was removed while it was not the latest *Mode object created.");
		}
	}
}

ScriptExecMode::~ScriptExecMode()
{
	this->SetDoCommandMode(this->last_mode, this->last_instance);
}
