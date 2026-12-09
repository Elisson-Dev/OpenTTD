/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file news_cmd.h Command definitions related to news messages. */

#ifndef NEWS_CMD_H
#define NEWS_CMD_H

#include "command_type.h"
#include "company_type.h"
#include "news_type.h"

/* [ESTUDO - COMANDO DE NOTICIAS E TRAITS DE COMANDO]
 * Declara o comando de jogo CmdCustomNewsItem, permitindo que scripts de cenário
 * (Game Scripts com permissão CommandFlag::Deity) criem notícias personalizadas de
 * forma determinística e replicável via rede.
 * Arquiteturalmente, o OpenTTD utiliza o padrão Command combinado com type traits
 * gerados pela macro DEF_CMD_TRAIT: ela vincula em tempo de compilação o identificador
 * Commands::CreateCustomNewsItem à assinatura da função, às flags de validação
 * (StrCtrl para códigos de controle de texto e Deity) e à categoria do comando,
 * permitindo empacotamento genérico de parâmetros (incluindo const EncodedString &).
 */
CommandCost CmdCustomNewsItem(DoCommandFlags flags, NewsType type, CompanyID company, NewsReference reference, const EncodedString &text);

DEF_CMD_TRAIT(Commands::CreateCustomNewsItem, CmdCustomNewsItem, CommandFlags({CommandFlag::StrCtrl, CommandFlag::Deity}), CommandType::OtherManagement)

#endif /* NEWS_CMD_H */
