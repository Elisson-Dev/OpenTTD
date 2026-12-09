/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_suspend.hpp The Script_Suspend tracks the suspension of a script. */

/*
 * [ESTUDO - CONCORRÊNCIA COOPERATIVA: Pausando um Script com `throw Script_Suspend`]
 * Como uma IA pode escrever código sequencial simples como:
 *     AIRoad.BuildRoad(tileA, tileB);
 *     AIController.Sleep(50);
 * sem congelar o OpenTTD inteiro durante 50 ticks ou enquanto o comando viaja
 * pela rede no multiplayer?
 *
 * Resposta: **Multitarefa Cooperativa** (estilo corrotinas)!
 * 1. Quando o script chama `BuildRoad` ou `Sleep`, a função C++ dispara
 *    `throw Script_Suspend(ticks, callback)`.
 * 2. A Máquina Virtual Squirrel intercepta essa exceção e **congela** a pilha
 *    de execução do script exatamente naquela linha, devolvendo o controle ao
 *    loop principal do jogo.
 * 3. Quando os `ticks` passam (ou o comando termina na rede), o OpenTTD executa
 *    o `callback` (para injetar o resultado na pilha da VM) e retoma o script
 *    como se nada tivesse acontecido!
 */

#ifndef SCRIPT_SUSPEND_HPP
#define SCRIPT_SUSPEND_HPP

/*
 * [ESTUDO - C++: Declaração Antecipada Inline e Ponteiro para Função]
 * Repare na palavra `class` dentro do parâmetro: `(class ScriptInstance &instance)`.
 * Em C++, isso funciona como uma *forward declaration* inline — avisa ao
 * compilador que `ScriptInstance` é uma classe sem precisar dar `#include` no
 * arquivo inteiro dela aqui (evitando dependências circulares entre headers!).
 */
/**
 * The callback function when a script suspends.
 */
typedef void (Script_SuspendCallbackProc)(class ScriptInstance &instance);

/**
 * A throw-class that is given when the script wants to suspend.
 */
class Script_Suspend {
public:
	/**
	 * Create the suspend exception.
	 * @param time The amount of ticks to suspend.
	 * @param callback The callback to call when the script may resume again.
	 */
	Script_Suspend(int time, Script_SuspendCallbackProc *callback) :
		time(time),
		callback(callback)
	{}

	/**
	 * Get the amount of ticks the script should be suspended.
	 * @return The amount of ticks to suspend the script.
	 */
	int GetSuspendTime() { return time; }

	/**
	 * Get the callback to call when the script can run again.
	 * @return The callback function to run.
	 */
	Script_SuspendCallbackProc *GetSuspendCallback() { return callback; }

private:
	int time;                             ///< Amount of ticks to suspend the script.
	Script_SuspendCallbackProc *callback; ///< Callback function to call when the script can run again.
};

#endif /* SCRIPT_SUSPEND_HPP */
