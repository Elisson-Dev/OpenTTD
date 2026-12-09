/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cocoa_s.h Base for Cocoa sound handling. */

#ifndef SOUND_COCOA_H
#define SOUND_COCOA_H

#include "sound_driver.hpp"

/* [ESTUDO - CONTRATO DO DRIVER COCOA E PRIORIDADE NA FABRICA]
 * Papel arquitetural: expoe a interface do driver de audio nativo do macOS e
 * sua fabrica para o gerenciador generico de drivers do OpenTTD.
 * - Ausencia de `MainLoop()`: diferentemente do driver Allegro, `SoundDriver_Cocoa`
 *   nao sobrescreve `MainLoop()` porque o CoreAudio puxa amostras via callback
 *   assincrono, dispensando polling no laco principal do jogo.
 * - Prioridade de selecao: `DriverFactoryBase(..., 10, ...)` atribui prioridade
 *   alta (10), fazendo o OpenTTD preferir o backend nativo no macOS antes de
 *   alternativas portaveis de menor prioridade.
 * - C++ moderno: combina `override`, `std::optional<std::string_view>`,
 *   `std::string_view` sem copia e `std::make_unique` para ownership seguro.
 */

class SoundDriver_Cocoa : public SoundDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;
	std::string_view GetName() const override { return "cocoa"; }
};

class FSoundDriver_Cocoa : public DriverFactoryBase {
public:
	FSoundDriver_Cocoa() : DriverFactoryBase(Driver::Type::Sound, 10, "cocoa", "Cocoa Sound Driver (param hz)") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<SoundDriver_Cocoa>(); }
};

#endif /* SOUND_COCOA_H */
