/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file vehiclelist_cmd.h Functions and type for serializing vehicle lists. */

#ifndef VEHICLELIST_CMD_H
#define VEHICLELIST_CMD_H

#include "misc/endian_buffer.hpp"
#include "vehiclelist.h"

/* [ESTUDO - SERIALIZACAO BINARIA DE IDENTIFICADORES DE LISTA VIA OPERADORES << E >>]
 * Cabecalho dedicado a serializacao e desserializacao de VehicleListIdentifier para
 * transporte em comandos de rede (como CmdSendVehicleToDepot e CmdMassStartStopVehicle).
 * Do ponto de vista de C++ e arquitetura multiplayer:
 * - Sobrecarga dos operadores inline de fluxo binario operator<< (template sobre o
 *   container/iterador de escrita EndianBufferWriter<Tcont, Titer>) e operator>>
 *   (EndianBufferReader), encadeando os campos na mesma ordem exata (type, vtype,
 *   company, index) para garantir simetria total entre remetente e receptor.
 * - Manter a serializacao em um header separado (*_cmd.h) evita que arquivos que so
 *   usam VehicleListIdentifier na GUI precisem incluir a pilha de rede/endian_buffer.
 */

template <typename Tcont, typename Titer>
inline EndianBufferWriter<Tcont, Titer> &operator <<(EndianBufferWriter<Tcont, Titer> &buffer, const VehicleListIdentifier &vli)
{
	return buffer << vli.type << vli.vtype << vli.company << vli.index;
}

inline EndianBufferReader &operator >>(EndianBufferReader &buffer, VehicleListIdentifier &vli)
{
	return buffer >> vli.type >> vli.vtype >> vli.company >> vli.index;
}

#endif /* VEHICLELIST_CMD_H */
