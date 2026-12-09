/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signs_cmd.h Command definitions related to signs. */

#ifndef SIGNS_CMD_H
#define SIGNS_CMD_H

#include "command_type.h"
#include "signs_type.h"
#include "gfx_type.h"

/* [ESTUDO - COMANDOS DE PLACAS, STD::TUPLE E CALLBACKS ASSINCRONOS]
 * Este cabecalho declara os comandos sincronizados em rede para criar, renomear e mover
 * placas no mapa (`CmdPlaceSign`, `CmdRenameSign` e `CmdMoveSign`).
 *
 * Recursos de C++ moderno e arquitetura do OpenTTD:
 * - `std::tuple<CommandCost, SignID>` (C++11): permite que `CmdPlaceSign` devolva
 *   multiplos valores (custo/erro da acao + ID da placa criada) sem precisar de parametros
 *   de saida por ponteiro.
 * - `DEF_CMD_TRAIT` com `CommandFlag::Deity`: registra os metadados do comando em tempo
 *   de compilacao e autoriza tanto jogadores quanto Game Scripts (`OWNER_DEITY`) a usa-lo.
 * - Callback de conclusao (`CcPlaceSign`): invocado automaticamente pelo sistema de
 *   comandos apos a execucao, recebendo os valores desempacotados da tupla (`SignID`).
 */

std::tuple<CommandCost, SignID> CmdPlaceSign(DoCommandFlags flags, TileIndex tile, const std::string &text);
CommandCost CmdRenameSign(DoCommandFlags flags, SignID sign_id, const std::string &text, Colours text_colour);
CommandCost CmdMoveSign(DoCommandFlags flags, SignID sign_id, TileIndex tile);

DEF_CMD_TRAIT(Commands::PlaceSign, CmdPlaceSign, CommandFlag::Deity, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::RenameSign, CmdRenameSign, CommandFlag::Deity, CommandType::OtherManagement)
DEF_CMD_TRAIT(Commands::MoveSign, CmdMoveSign, CommandFlag::Deity, CommandType::OtherManagement)

void CcPlaceSign(Commands, const CommandCost &result, SignID new_sign);

#endif /* SIGNS_CMD_H */
