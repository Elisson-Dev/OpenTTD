/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai_config.cpp Implementation of AIConfig. */

#include "../stdafx.h"
#include "../company_base.h"
#include "../settings_type.h"
#include "../string_func.h"
#include "ai.hpp"
#include "ai_config.hpp"
#include "ai_info.hpp"

#include "../safeguards.h"

/* [ESTUDO - CONFIGURACAO DE IA, POSSE UNICA (UNIQUE_PTR) E HERANCA DE SCRIPTS]
 * `AIConfig` especializa a classe base `ScriptConfig` para armazenar qual IA e quais
 * parâmetros cada slot de empresa (`CompanyID`) deve usar.
 * - Resolução contextual (`GetConfig`): escolhe a origem correta entre a empresa já
 *   ativa (`c->ai_config`), o jogo atual (`_settings_game`) ou novos jogos
 *   (`_settings_newgame`), tratando o menu principal (`GameMode::Menu`) automaticamente.
 * - Posse exclusiva com inicialização sob demanda: usa `std::make_unique<AIConfig>()`
 *   quando o slot ainda é nulo e devolve `config.get()` (ponteiro observador não
 *   proprietário), preservando o gerenciamento de memória por RAII.
 * - Polimorfismo compartilhado entre AI e GameScript: `GetInfo` e `FindInfo` fazem
 *   `static_cast` entre `ScriptInfo*` e `AIInfo*`, reaproveitando a infraestrutura
 *   genérica de scripts do OpenTTD sem duplicar lógica de parâmetros.
 */

/* static */ AIConfig *AIConfig::GetConfig(CompanyID company, ScriptSettingSource source)
{
	assert(company < MAX_COMPANIES);

	if (source == ScriptSettingSource::Default && _game_mode == GameMode::Menu) source = ScriptSettingSource::ForceNewGame;

	if (source == ScriptSettingSource::Default) {
		Company *c = Company::GetIfValid(company);
		if (c != nullptr && c->ai_config != nullptr) return c->ai_config.get();
	}

	auto &config = (source == ScriptSettingSource::ForceNewGame) ? _settings_newgame.script_config.ai[company] : _settings_game.script_config.ai[company];
	if (config == nullptr) config = std::make_unique<AIConfig>();

	return config.get();
}

class AIInfo *AIConfig::GetInfo() const
{
	return static_cast<class AIInfo *>(ScriptConfig::GetInfo());
}

ScriptInfo *AIConfig::FindInfo(const std::string &name, int version, bool force_exact_match)
{
	return static_cast<ScriptInfo *>(AI::FindInfo(name, version, force_exact_match));
}

bool AIConfig::ResetInfo(bool force_exact_match)
{
	this->info = (ScriptInfo *)AI::FindInfo(this->name, force_exact_match ? this->version : -1, force_exact_match);
	return this->info != nullptr;
}
