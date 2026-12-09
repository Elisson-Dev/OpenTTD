/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file economy_cmd.h Command definitions related to the economy. */

#ifndef ECONOMY_CMD_H
#define ECONOMY_CMD_H

#include "command_type.h"
#include "company_type.h"

/* [ESTUDO - COMANDO ECONOMICO DETERMINISTICO E CATEGORIZACAO POR TRAIT]
 * Este cabeçalho `*_cmd.h` declara o comando de compra/aquisição de empresas
 * (`CmdBuyCompany`), incluindo o modo de aquisição hostil (`bool hostile_takeover`),
 * operando sobre o strong typedef `CompanyID`.
 * Como todas as mutações econômicas do OpenTTD, a operação segue o padrão Command:
 * - Recebe `DoCommandFlags` (permitindo simular o custo antes de executar) e retorna
 *   `CommandCost` com o valor da transação ou código de erro.
 * - `DEF_CMD_TRAIT(Commands::BuyCompany, CmdBuyCompany, {}, CommandType::MoneyManagement)`
 *   registra a assinatura e a categoria `MoneyManagement` em tempo de compilação,
 *   garantindo despacho tipado, sincronização em multiplayer e controle de permissões.
 */

CommandCost CmdBuyCompany(DoCommandFlags flags, CompanyID target_company, bool hostile_takeover);

DEF_CMD_TRAIT(Commands::BuyCompany, CmdBuyCompany, {}, CommandType::MoneyManagement)

#endif /* ECONOMY_CMD_H */
