/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file order_cmd.h Command definitions related to orders. */

#ifndef ORDER_CMD_H
#define ORDER_CMD_H

#include "command_type.h"
#include "order_base.h"
#include "misc/endian_buffer.hpp"

/* [ESTUDO - COMANDOS DE ORDENS E SERIALIZACAO COM OPERATOR<</>>]
 * Declara os comandos de gerenciamento de rotas (inserir, modificar, mover, pular,
 * excluir, refit, clonar/compartilhar ordens e limpar backup) e registra seus traits.
 * Em C++, além do padrão Command (DEF_CMD_TRAIT diferenciando CommandFlag::Location
 * para rotas e CommandFlag::ClientID para backups por jogador), observe a serialização
 * de rede customizada para o tipo composto Order:
 * - operator<< (template em EndianBufferWriter) e operator>> (EndianBufferReader)
 *   empacotam e desempacotam cada campo na mesma ordem exata, abstraindo a endianness
 *   da arquitetura para permitir passagem direta de "const Order &" em comandos de rede.
 */
CommandCost CmdModifyOrder(DoCommandFlags flags, VehicleID veh, VehicleOrderID sel_ord, ModifyOrderFlags mof, uint16_t data);
CommandCost CmdSkipToOrder(DoCommandFlags flags, VehicleID veh_id, VehicleOrderID sel_ord);
CommandCost CmdDeleteOrder(DoCommandFlags flags, VehicleID veh_id, VehicleOrderID sel_ord);
CommandCost CmdInsertOrder(DoCommandFlags flags, VehicleID veh, VehicleOrderID sel_ord, const Order &new_order);
CommandCost CmdOrderRefit(DoCommandFlags flags, VehicleID veh, VehicleOrderID order_number, CargoType cargo);
CommandCost CmdCloneOrder(DoCommandFlags flags, CloneOptions action, VehicleID veh_dst, VehicleID veh_src);
CommandCost CmdMoveOrder(DoCommandFlags flags, VehicleID veh, VehicleOrderID moving_order, VehicleOrderID target_order);
CommandCost CmdClearOrderBackup(DoCommandFlags flags, TileIndex tile, ClientID user_id);

DEF_CMD_TRAIT(Commands::ModifyOrder, CmdModifyOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::SkipToOrder, CmdSkipToOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::DeleteOrder, CmdDeleteOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::InsertOrder, CmdInsertOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::OrderRefit, CmdOrderRefit, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::CloneOrder, CmdCloneOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::MoveOrder, CmdMoveOrder, CommandFlag::Location, CommandType::RouteManagement)
DEF_CMD_TRAIT(Commands::ClearOrderBackup, CmdClearOrderBackup, CommandFlag::ClientID, CommandType::ServerSetting)

template <typename Tcont, typename Titer>
inline EndianBufferWriter<Tcont, Titer> &operator <<(EndianBufferWriter<Tcont, Titer> &buffer, const Order &order)
{
	return buffer << order.type << order.flags << order.dest.value << order.refit_cargo << order.wait_time << order.travel_time << order.max_speed;
}

inline EndianBufferReader &operator >>(EndianBufferReader &buffer, Order &order)
{
	return buffer >> order.type >> order.flags >> order.dest.value >> order.refit_cargo >> order.wait_time >> order.travel_time >> order.max_speed;
}

#endif /* ORDER_CMD_H */
