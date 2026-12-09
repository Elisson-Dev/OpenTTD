/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file sdl_s.h Base for playing sound via SDL. */

#ifndef SOUND_SDL_H
#define SOUND_SDL_H

#include "sound_driver.hpp"

/* [ESTUDO - DRIVER DE SOM SDL E DESACOPLAMENTO POR INTERFACE]
 * `SoundDriver_SDL` declara o driver de audio multiplataforma baseado na
 * biblioteca SDL (Simple DirectMedia Layer), usado amplamente em Linux e
 * outros sistemas operacionais para reproduzir efeitos sonoros do jogo.
 *
 * Arquitetura e conceitos de C++ presentes:
 * - Separacao entre declaracao (`.h`) e implementacao (`.cpp`): `Start` e
 *   `Stop` apenas sao declarados aqui e definidos em `sdl_s.cpp`, evitando
 *   que todo arquivo que inclua `sdl_s.h` precise arrastar os cabecalhos da
 *   biblioteca SDL (reduz tempo de compilacao e acoplamento).
 * - `GetName() const override`: o qualificador `const` promete que o metodo
 *   nao altera o estado interno do objeto, permitindo chama-lo em referencias
 *   ou ponteiros constantes.
 * - Prioridade na Fabrica (`DriverFactoryBase`): `FSoundDriver_SDL` registra-se
 *   com prioridade `5` (maior que a prioridade `1` do driver `null`). Quando o
 *   OpenTTD escolhe automaticamente o driver de som na inicializacao, ele tenta
 *   primeiro as fabricas de maior prioridade e cai para `null` se falharem.
 * - `std::unique_ptr<Driver>` (RAII): o polimorfismo dinamico usa ponteiro
 *   inteligente para garantir liberacao automatica do driver ao encerrar o jogo.
 */

/** Implementation of the SDL sound driver. */
class SoundDriver_SDL : public SoundDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;
	std::string_view GetName() const override { return "sdl"; }
};

/** Factory for the SDL sound driver. */
class FSoundDriver_SDL : public DriverFactoryBase {
public:
	/** Create the factory. */
	FSoundDriver_SDL() : DriverFactoryBase(Driver::Type::Sound, 5, "sdl", "SDL Sound Driver (param hz,samples)") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<SoundDriver_SDL>(); }
};

#endif /* SOUND_SDL_H */
