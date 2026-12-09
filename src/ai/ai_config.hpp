/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai_config.hpp AIConfig stores the configuration settings of every AI. */

#ifndef AI_CONFIG_HPP
#define AI_CONFIG_HPP

#include "../script/script_config.hpp"
#include "../company_type.h"

/* [ESTUDO - ESPECIALIZAÇÃO POR HERANÇA E PARÂMETRO DEFAULT]
 * `AIConfig` especializa a classe base `ScriptConfig` para o domínio de Inteligência Artificial.
 * Como cada empresa controlada por computador pode ter sua própria IA, o método estático
 * `GetConfig` recebe um `CompanyID` além de um argumento com valor padrão
 * (`source = ScriptSettingSource::Default`). Note também como os construtores delegam toda a
 * inicialização à classe base via lista de inicialização (`: ScriptConfig(config)`), evitando
 * duplicação de código na cópia das configurações.
 */
/** AI instantion of script configuration. */
class AIConfig : public ScriptConfig {
public:
	/**
	 * Get the AI configuration of specific company.
	 * @param company The company to get the configuration for.
	 * @param source The context, i.e. current / new game mode.
	 * @return The configuration.
	 */
	static AIConfig *GetConfig(CompanyID company, ScriptSettingSource source = ScriptSettingSource::Default);

	AIConfig() :
		ScriptConfig()
	{}

	/**
	 * Copy constructor.
	 * @param config The configuration to copy.
	 */
	AIConfig(const AIConfig &config) :
		ScriptConfig(config)
	{}

	/** @copydoc ScriptConfig::GetInfo. */
	class AIInfo *GetInfo() const;

	/**
	 * When ever the AI Scanner is reloaded, all infos become invalid. This
	 *  function tells AIConfig about this.
	 * @param force_exact_match If true try to find the exact same version
	 *   as specified. If false any version is ok.
	 * @return \c true if the reset was successful, \c false if the AI was no longer
	 *  found.
	 */
	bool ResetInfo(bool force_exact_match);

	/* [ESTUDO - RETORNO ESPECÍFICO E PROTEÇÃO CONTRA PONTEIRO PENDENTE]
	 * `GetInfo()` especializa o acesso devolvendo `AIInfo *` (mais específico que `ScriptInfo *`).
	 * Já `ResetInfo()` resolve um problema clássico de ciclo de vida em C++: quando o scanner de
	 * IAs recarrega os scripts do disco, os antigos objetos `AIInfo` são destruídos e o ponteiro
	 * interno ficaria inválido ("dangling pointer"); `ResetInfo()` reencontra o novo `AIInfo`
	 * através do método sobrescrito `FindInfo(...) override` que consulta o scanner de IAs.
	 */
protected:
	ScriptInfo *FindInfo(const std::string &name, int version, bool force_exact_match) override;
};

#endif /* AI_CONFIG_HPP */
