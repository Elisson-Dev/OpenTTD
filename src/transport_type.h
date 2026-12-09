/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file transport_type.h Base types related to transport. */

#ifndef TRANSPORT_TYPE_H
#define TRANSPORT_TYPE_H

/* [ESTUDO - TIPOS FUNDAMENTAIS DE TRANSPORTE E ENUM CLASS TIPADO]
 * Define dois tipos basicos compartilhados por toda a arquitetura do OpenTTD:
 * - UnitID (typedef uint16_t): numero sequencial de unidade de veiculo por empresa
 *   (ex.: "Trem 1", "Onibus 4"), compacto em 16 bits para economizar memoria e rede.
 * - enum class TransportType : uint8_t: enumeracao fortemente tipada (C++11+) com
 *   tipo subjacente fixo de 1 byte (uint8_t), evitando conversoes implicitas para int
 *   e garantindo layout compacto em structs de tiles, pontes, tuneis e veiculos.
 * O valor sentinela Invalid = 0xFF permite sinalizar ausencia/erro sem usar ponteiros
 * ou std::optional, mas exige cuidado arquitetural: como o comentario original alerta,
 * a ordem numerica de Rail e Road esta acoplada ao formato binario de mapa de pontes
 * e tuneis (GetTileTrackStatus_TunnelBridge), por isso nao deve ser alterada.
 */

/** Type for the company global vehicle unit number. */
typedef uint16_t UnitID;

/** Available types of transport */
enum class TransportType : uint8_t {
	/* These constants are for now linked to the representation of bridges
	 * and tunnels, so they can be used by GetTileTrackStatus_TunnelBridge.
	 * In an ideal world, these constants would be used everywhere when
	 * accessing tunnels and bridges. For now, you should just not change
	 * the values for road and rail.
	 */
	Rail, ///< Transport by train
	Road, ///< Transport by road vehicle
	Water, ///< Transport over water
	Air, ///< Transport through air
	Invalid = 0xFF, ///< Sentinel for invalid transport types.
};

#endif /* TRANSPORT_TYPE_H */
