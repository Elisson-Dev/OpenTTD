/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file disaster_vehicle.h All disaster vehicles. */

#ifndef DISASTER_VEHICLE_H
#define DISASTER_VEHICLE_H

/*
 * [ESTUDO - VEICULOS DE DESASTRE, ENTIDADES COMPOSTAS E CONSTRUTOR DE SAVELOAD]
 * Assim como os efeitos visuais, desastres (zepelins, OVNIs, submarinos, avioes
 * e helicopteros de ataque) herdam de `SpecializedVehicle` com `final` para
 * reutilizar pool de memoria, desenho no mapa e `Tick()`.
 *
 * Observe dois padroes classicos da engine neste arquivo:
 * 1. Entidades multi-parte: um mesmo desastre gera varios objetos independentes
 *    com subtipos proprios (ex.: `ST_HELICOPTER`, `ST_HELICOPTER_SHADOW` e
 *    `ST_HELICOPTER_ROTORS`), ou um caca (`ST_BIG_UFO_DESTROYER`) guardando o
 *    ID do alvo (`big_ufo_destroyer_target`, inicializado com o valor sentinela
 *    `VehicleID::Invalid()`).
 * 2. Sobrecarga de construtores: o primeiro recebe apenas `VehicleID index` para
 *    que o sistema de Save/Load reconstrua o objeto antes de preencher os campos;
 *    o segundo cria um desastre completo durante o jogo.
 */
#include "vehicle_base.h"
#include "aircraft.h"

/*
 * [ESTUDO - ENUM COM TIPO SUBJACENTE FIXO (: uint8_t)]
 * Especificar `: uint8_t` garante que `DisasterSubType` ocupe exatamente 1 byte
 * na memoria e no arquivo de savegame, em vez do tamanho padrao de `int` (4 bytes).
 */
/** Different sub types of disaster vehicles. */
enum DisasterSubType : uint8_t {
	ST_ZEPPELINER,               ///< Zeppelin, crashes at airports.
	ST_ZEPPELINER_SHADOW,        ///< Shadow of the zeppelin.
	ST_SMALL_UFO,                ///< Small UFO, tries to find a road vehicle to destroy.
	ST_SMALL_UFO_SHADOW,         ///< Shadow of small UFO
	ST_AIRPLANE,                 ///< Airplane destroying an oil refinery
	ST_AIRPLANE_SHADOW,          ///< Shadow of airplane
	ST_HELICOPTER,               ///< Helicopter destroying a factory.
	ST_HELICOPTER_SHADOW,        ///< Shadow of helicopter.
	ST_HELICOPTER_ROTORS,        ///< Rotors of helicopter.
	ST_BIG_UFO,                  ///< Big UFO, finds a piece of railroad to "park" on
	ST_BIG_UFO_SHADOW,           ///< Shadow of the big UFO
	ST_BIG_UFO_DESTROYER,        ///< Aircraft the will bomb the big UFO
	ST_BIG_UFO_DESTROYER_SHADOW, ///< Shadow of the aircraft.
	ST_SMALL_SUBMARINE,          ///< Small submarine, pops up in the oceans but doesn't do anything
	ST_BIG_SUBMARINE,            ///< Big submarine, pops up in the oceans but doesn't do anything
};

/**
 * Disasters, like submarines, skyrangers and their shadows, belong to this class.
 */
struct DisasterVehicle final : public SpecializedVehicle<DisasterVehicle, VehicleType::Disaster> {
	SpriteID image_override{}; ///< Override for the default disaster vehicle sprite.
	VehicleID big_ufo_destroyer_target = VehicleID::Invalid(); ///< The big UFO that this destroyer is supposed to bomb.
	VehicleAirFlags flags{}; ///< Flags about the state of the vehicle, @see VehicleAirFlags
	uint16_t state = 0; ///< Action stage of the disaster vehicle.

	/**
	 * For use by saveload.
	 * @param index The index within the vehicle pool.
	 */
	DisasterVehicle(VehicleID index) : SpecializedVehicleBase(index) {}
	DisasterVehicle(VehicleID index, int x, int y, Direction direction, DisasterSubType subtype, VehicleID big_ufo_destroyer_target = VehicleID::Invalid());
	/** We want to 'destruct' the right class. */
	~DisasterVehicle() override = default;

	void UpdatePosition(int x, int y, int z);
	void UpdateDeltaXY() override;
	void UpdateImage();
	bool Tick() override;
};

#endif /* DISASTER_VEHICLE_H */
