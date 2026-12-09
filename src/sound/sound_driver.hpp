/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file sound_driver.hpp Base for all sound drivers. */

/*
 * [ESTUDO - ARQUITETURA MULTIPLATAFORMA: `SoundDriver` e Padrão Null Object]
 * Assim como `VideoDriver` (Etapa 7 em `src/video/video_driver.hpp`), `SoundDriver`
 * herda de `Driver` (`src/driver.h`) para isolar o jogo das APIs de áudio de
 * cada sistema operacional (SDL2, Win32, CoreAudio no macOS, etc.).
 *
 * O trabalho de um `SoundDriver` concreto é simples: abrir a placa de som do SO
 * e chamar `MxMixSamples(buffer, samples)` sempre que o hardware precisar de
 * mais áudio! Já em servidores dedicados (sem placa de som), o OpenTTD usa o
 * **Padrão Null Object** (`SoundDriver_Null`), onde `HasOutput()` retorna `false`
 * e o resto do jogo continua funcionando sem `if (driver != nullptr)` espalhados.
 *
 * Observe em `GetInstance()`: `.get()` extrai o ponteiro cru `Driver *` de um
 * `std::unique_ptr<Driver>` sem transferir posse, e `static_cast<SoundDriver *>`
 * converte para a subclasse porque sabemos que `Driver::Type::Sound` garante
 * esse tipo exato.
 */

#ifndef SOUND_SOUND_DRIVER_HPP
#define SOUND_SOUND_DRIVER_HPP

#include "../driver.h"

/** Base for all sound drivers. */
class SoundDriver : public Driver {
public:
	/** Called once every tick */
	virtual void MainLoop() {}

	/**
	 * Whether the driver has an output from which the user can hear sound.
	 * Or in other words, whether we should warn the user if no soundset is
	 * loaded and that loading one would fix the sound problems.
	 * @return True for all drivers except null.
	 */
	virtual bool HasOutput() const
	{
		return true;
	}

	/**
	 * Get the currently active instance of the sound driver.
	 * @return The instance.
	 */
	static SoundDriver *GetInstance()
	{
		return static_cast<SoundDriver *>(DriverFactoryBase::GetActiveDriver(Driver::Type::Sound).get());
	}
};

extern std::string _ini_sounddriver;

#endif /* SOUND_SOUND_DRIVER_HPP */
