/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file null_s.h Base for the sound of silence. */

#ifndef SOUND_NULL_H
#define SOUND_NULL_H

#include "sound_driver.hpp"

/* [ESTUDO - PADRAO NULL OBJECT E DRIVERS DE SOM]
 * Este cabecalho implementa o padrao de projeto "Null Object" (Objeto Nulo)
 * para efeitos sonoros no OpenTTD. Em vez de espalhar verificacoes como
 * `if (sound_driver != nullptr)` por todo o motor do jogo (por exemplo, em
 * servidores dedicados sem placa de som ou quando o jogador desativa o audio),
 * o jogo instancia `SoundDriver_Null`, que respeita a mesma interface abstrata
 * `SoundDriver`, mas executa operacoes vazias (no-op) de forma segura.
 *
 * Recursos de C++ em destaque:
 * - Heranca publica e `override`: garante em tempo de compilacao que metodos
 *   como `Start`, `Stop`, `GetName` e `HasOutput` sobrescrevem exatamente os
 *   metodos virtuais da classe base `SoundDriver`.
 * - `std::optional<std::string_view>` (C++17): modela um retorno que pode ser
 *   uma mensagem de erro (sem alocar memoria na heap, pois `string_view` e
 *   apenas uma visao nao-proprietaria de texto) ou `std::nullopt` indicando
 *   sucesso na inicializacao.
 * - Parametro anonimo `(const StringList &)`: omitir o nome do parametro evita
 *   avisos do compilador sobre variaveis nao utilizadas em metodos vazios.
 * - `FSoundDriver_Null` implementa o padrao Factory Method com prioridade `1`
 *   (baixa, servindo como fallback) e retorna `std::unique_ptr<Driver>` via
 *   `std::make_unique`, transferindo posse exclusiva sem vazamentos de memoria.
 */

/** Implementation of the null sound driver. */
class SoundDriver_Null : public SoundDriver {
public:
	std::optional<std::string_view> Start(const StringList &) override { return std::nullopt; }

	void Stop() override { }
	std::string_view GetName() const override { return "null"; }
	bool HasOutput() const override { return false; }
};

/** Factory for the null sound driver. */
class FSoundDriver_Null : public DriverFactoryBase {
public:
	FSoundDriver_Null() : DriverFactoryBase(Driver::Type::Sound, 1, "null", "Null Sound Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<SoundDriver_Null>(); }
};

#endif /* SOUND_NULL_H */
