/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file game_config.cpp Implementation of GameConfig. */

#include "../stdafx.h"
#include "../settings_type.h"
#include "game.hpp"
#include "game_config.hpp"
#include "game_info.hpp"

#include "../safeguards.h"

/* [ESTUDO - CONFIGURACAO SINGLETON DE GAMESCRIPT E REUSO DE SCRIPTCONFIG]
 * `GameConfig` especializa `ScriptConfig` para armazenar qual GameScript (GS) e quais
 * parâmetros estão selecionados. Diferente de `AIConfig` (um slot por empresa), existe
 * apenas um GameScript global por partida.
 * - Seleção de origem e lazy init (`GetConfig`): escolhe entre `_settings_newgame`
 *   (no menu principal ou `ForceNewGame`) e `_settings_game`, alocando o objeto sob
 *   demanda com `std::make_unique<GameConfig>()` e devolvendo `config.get()` sem
 *   transferir a posse do `std::unique_ptr`.
 * - Reaproveitamento polimórfico: `GetInfo` e `FindInfo` fazem `static_cast` entre
 *   `ScriptInfo*` e `GameInfo*`, compartilhando toda a infraestrutura de parâmetros
 *   entre IAs e GameScripts sem duplicação de código.
 */

/* static */ GameConfig *GameConfig::GetConfig(ScriptSettingSource source)
{
	if (source == ScriptSettingSource::Default && _game_mode == GameMode::Menu) source = ScriptSettingSource::ForceNewGame;

	auto &config = (source == ScriptSettingSource::ForceNewGame) ? _settings_newgame.script_config.game : _settings_game.script_config.game;
	if (config == nullptr) config = std::make_unique<GameConfig>();

	return config.get();
}

class GameInfo *GameConfig::GetInfo() const
{
	return static_cast<class GameInfo *>(ScriptConfig::GetInfo());
}

ScriptInfo *GameConfig::FindInfo(const std::string &name, int version, bool force_exact_match)
{
	return static_cast<ScriptInfo *>(Game::FindInfo(name, version, force_exact_match));
}

bool GameConfig::ResetInfo(bool force_exact_match)
{
	this->info = (ScriptInfo *)Game::FindInfo(this->name, force_exact_match ? this->version : -1, force_exact_match);
	return this->info != nullptr;
}
