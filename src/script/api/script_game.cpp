/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_game.cpp Implementation of ScriptGame. */

#include "../../stdafx.h"
#include "script_game.hpp"
#include "../../command_type.h"
#include "../../settings_type.h"
#include "../../network/network.h"
#include "../../misc_cmd.h"

#include "../../safeguards.h"

/* [ESTUDO - DESPACHO DE COMANDOS POR TEMPLATE E ESTADO GLOBAL DO MOTOR]
 * ScriptGame implementa metodos estaticos que conectam Game Scripts ao nucleo
 * do OpenTTD sem manter estado proprio na classe.
 * Pause() e Unpause() delegam ao template ScriptObject::Command<Commands::Pause>::Do,
 * que usa um parametro de template nao-tipo (enum Commands::Pause) para despachar
 * comandos deterministas e seguros em rede, marcando a origem como PauseMode::GameScript.
 * Ja IsPaused(), GetLandscape() e IsMultiplayer() realizam leituras diretas de
 * variaveis globais do motor: _pause_mode.Any() verifica qualquer bit de pausa ativo,
 * _settings_game.game_creation.landscape le o clima atual e _network_server indica
 * partida multiplayer (pois Game Scripts executam exclusivamente no servidor).
 */

/* static */ bool ScriptGame::Pause()
{
	return ScriptObject::Command<Commands::Pause>::Do(PauseMode::GameScript, true);
}

/* static */ bool ScriptGame::Unpause()
{
	return ScriptObject::Command<Commands::Pause>::Do(PauseMode::GameScript, false);
}

/* static */ bool ScriptGame::IsPaused()
{
	return _pause_mode.Any();
}

/* static */ ScriptGame::LandscapeType ScriptGame::GetLandscape()
{
	return (ScriptGame::LandscapeType)_settings_game.game_creation.landscape;
}

/* static */ bool ScriptGame::IsMultiplayer()
{
	return _network_server;
}
