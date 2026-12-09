/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_badge_config.h Functions related to NewGRF badge configuration. */

#ifndef NEWGRF_BADGE_CONFIG_H
#define NEWGRF_BADGE_CONFIG_H

#include "newgrf.h"

/* [ESTUDO - CONTRATO DE CONFIGURACAO DE BADGES E DESACOPLAMENTO DE HEADERS]
 * Expoe o modelo de configuracao por classe de badge e as funcoes de carga,
 * salvamento e consulta usadas tanto pelo carregador de openttd.cfg quanto pela GUI:
 * 1. Classe de valor com defaults inline: BadgeClassConfigItem inicializa seus
 *    campos padrao (column = 0, show_icon = true, show_filter = false) na propria
 *    definicao, garantindo estado consistente em construcoes agregadas ou padrao.
 * 2. Declaracao avancada (forward declaration): const struct IniFile &ini evita
 *    incluir ini_type.h neste cabecalho, acelerando a compilacao e reduzindo
 *    dependencias transitivas.
 * 3. Interfaces modernas de C++17/20: std::span<BadgeClassConfigItem> entrega uma
 *    visao mutavel contigua para a GUI reordenar itens, enquanto std::string_view
 *    evita alocacoes temporarias nas consultas de GetBadgeClassConfigItem.
 */

class BadgeClassConfigItem {
public:
	std::string label; ///< Class label.
	uint column = 0; ///< UI column, feature-dependent.
	bool show_icon = true; ///< Set if the badge icons should be displayed for this class.
	bool show_filter = false; ///< Set if a drop down filter should be added for this class.
};

void BadgeClassLoadConfig(const struct IniFile &ini);
void BadgeClassSaveConfig(struct IniFile &ini);

std::span<BadgeClassConfigItem> GetBadgeClassConfiguration(GrfSpecFeature feature);
void AddBadgeClassesToConfiguration();
void ResetBadgeClassConfiguration(GrfSpecFeature feature);
std::pair<const BadgeClassConfigItem &, int> GetBadgeClassConfigItem(GrfSpecFeature feature, std::string_view label);

#endif /* NEWGRF_BADGE_CONFIG_H */
