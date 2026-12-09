/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file misc_cmd.h Miscellaneous command definitions. */

#ifndef MISC_CMD_H
#define MISC_CMD_H

#include "command_type.h"
#include "economy_type.h"
#include "openttd.h"

/* [ESTUDO - REGISTRO DE COMANDOS VIA TRAITS E ENUM CLASS COMPACTO]
 * Este cabecalho declara os contratos dos comandos miscelaneos e os conecta ao
 * sistema de despacho tipado do OpenTTD em tempo de compilacao:
 * 1. enum class LoanCommand : uint8_t: enumeracao fortemente tipada com tamanho
 *    explicito de 1 byte, evitando conversoes implicitas para int e facilitando a
 *    serializacao compacta de pacotes de rede e savegames.
 * 2. Padrao Traits via macro DEF_CMD_TRAIT: especializa metadados de compilacao
 *    associando cada identificador (ex.: Commands::IncreaseLoan) a sua funcao
 *    executora (CmdIncreaseLoan), suas flags de autorizacao (Offline, Deity,
 *    Server, NoEst) e categoria (CommandType), garantindo checagem estatica de
 *    assinatura de argumentos quando comandos sao disparados via Command<...>::Post.
 */

/** Different ways to determine the amount to loan/repay. */
enum class LoanCommand : uint8_t {
	Interval, ///< Loan/repay LOAN_INTERVAL.
	Max, ///< Loan/repay the maximum amount permitting money/settings.
	Amount, ///< Loan/repay the given amount.
};

CommandCost CmdMoneyCheat(DoCommandFlags, Money amount);
CommandCost CmdChangeBankBalance(DoCommandFlags flags, TileIndex tile, Money delta, CompanyID company, ExpensesType expenses_type);
CommandCost CmdIncreaseLoan(DoCommandFlags flags, LoanCommand cmd, Money amount);
CommandCost CmdDecreaseLoan(DoCommandFlags flags, LoanCommand cmd, Money amount);
CommandCost CmdSetCompanyMaxLoan(DoCommandFlags flags, CompanyID company, Money amount);
CommandCost CmdPause(DoCommandFlags flags, PauseMode mode, bool pause);

DEF_CMD_TRAIT(Commands::MoneyCheat, CmdMoneyCheat, CommandFlags({CommandFlag::Offline, CommandFlag::NoEst}), CommandType::Cheat)
DEF_CMD_TRAIT(Commands::ChangeBankBalance, CmdChangeBankBalance, CommandFlag::Deity, CommandType::MoneyManagement)
DEF_CMD_TRAIT(Commands::IncreaseLoan, CmdIncreaseLoan, {}, CommandType::MoneyManagement)
DEF_CMD_TRAIT(Commands::DecreaseLoan, CmdDecreaseLoan, {}, CommandType::MoneyManagement)
DEF_CMD_TRAIT(Commands::SetCompanyMaxLoan, CmdSetCompanyMaxLoan, CommandFlag::Deity, CommandType::MoneyManagement)
DEF_CMD_TRAIT(Commands::Pause, CmdPause, CommandFlags({CommandFlag::Server, CommandFlag::NoEst}), CommandType::ServerSetting)

#endif /* MISC_CMD_H */
