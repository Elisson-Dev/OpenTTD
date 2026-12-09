/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file allegro_s.h Base for playing sound via Allegro. */

#ifndef SOUND_ALLEGRO_H
#define SOUND_ALLEGRO_H

#include "sound_driver.hpp"

/* [ESTUDO - INTERFACE DE DRIVER E PADRAO FACTORY EM C++ MODERNO]
 * Papel arquitetural: declara o driver concreto `SoundDriver_Allegro` e sua
 * fabrica `FSoundDriver_Allegro`, desacoplando a selecao do backend de som da
 * logica central do jogo.
 * - Polimorfismo seguro: `override` faz o compilador verificar se `Start`,
 *   `Stop`, `MainLoop` e `GetName` correspondem exatamente a metodos virtuais
 *   da classe base `SoundDriver`.
 * - Note a presenca de `MainLoop()`: indica que este backend usa polling no
 *   laco principal, diferente de drivers guiados por callback assincrono.
 * - Padrao Factory + RAII: `FSoundDriver_Allegro` registra nome, prioridade (4)
 *   e cria instancias sob demanda com `std::make_unique<SoundDriver_Allegro>()`,
 *   garantindo propriedade exclusiva (`std::unique_ptr`) e destruicao automatica.
 * - `std::string_view` em `GetName()` evita alocacao ao retornar literais.
 */

/** Implementation of the allegro sound driver. */
class SoundDriver_Allegro : public SoundDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;

	void MainLoop() override;
	std::string_view GetName() const override { return "allegro"; }
};

/** Factory for the allegro sound driver. */
class FSoundDriver_Allegro : public DriverFactoryBase {
public:
	FSoundDriver_Allegro() : DriverFactoryBase(Driver::Type::Sound, 4, "allegro", "Allegro Sound Driver (param hz,samples)") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<SoundDriver_Allegro>(); }
};

#endif /* SOUND_ALLEGRO_H */
