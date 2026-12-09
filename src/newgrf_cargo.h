/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_cargo.h Cargo support for NewGRFs. */

#ifndef NEWGRF_CARGO_H
#define NEWGRF_CARGO_H

#include "newgrf_callbacks.h"
#include "cargo_type.h"
#include "gfx_type.h"

/* [ESTUDO - DECLARACOES ANTECIPADAS E INTERFACE DE TRADUCAO DE CARGAS NEWGRF]
 * Este header expoe a API publica para resolver sprites/callbacks de cargas NewGRF e traduzir
 * indices locais de carga definidos por GRFs em tipos de carga globais do jogo.
 *
 * Conceitos de C++ em destaque:
 * 1. Forward declarations (struct CargoSpec; struct GRFFile;): evitam incluir headers pesados
 *    quando a assinatura das funcoes precisa apenas de ponteiros (const CargoSpec *, const GRFFile *),
 *    reduzindo o acoplamento e acelerando o tempo de compilacao.
 * 2. Argumentos padrao (regs100 = {}, usebit = false) e std::span (C++20): permitem chamadas
 *    concisas sem alocacoes e expoem tabelas de traducao somente-leitura (dependentes ou
 *    independentes de clima) com tamanho embutido na propria visao.
 */

/* Forward declarations of structs used */
struct CargoSpec;
struct GRFFile;

SpriteID GetCustomCargoSprite(const CargoSpec *cs);
uint16_t GetCargoCallback(CallbackID callback, uint32_t param1, uint32_t param2, const CargoSpec *cs, std::span<int32_t> regs100 = {});
CargoType GetCargoTranslation(uint8_t cargo, const GRFFile *grffile, bool usebit = false);

std::span<const CargoLabel> GetClimateDependentCargoTranslationTable();
std::span<const CargoLabel> GetClimateIndependentCargoTranslationTable();

#endif /* NEWGRF_CARGO_H */
