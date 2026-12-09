/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file soundloader_func.h Functions related to sound loaders. */

#ifndef SOUNDLOADER_FUNC_H
#define SOUNDLOADER_FUNC_H

#include "sound_type.h"

/* [ESTUDO - CABECALHO DE FUNCOES (*_func.h) E SEPARACAO DE INTERFACES]
 * Seguindo a convencao modular do OpenTTD (`*_type.h` para tipos, `*_func.h`
 * para operacoes), este cabecalho declara os dois pontos de entrada para carga
 * de efeitos sonoros: `LoadSound` (despacho por origem: baseset ou NewGRF) e
 * `LoadSoundData` (decodificacao e reamostragem de um fluxo ja posicionado).
 *
 * Destaques de C++ e Arquitetura:
 * - Parametros por referencia (`SoundEntry &` e `const std::string &`): evita
 *   copias desnecessarias e deixa claro qual objeto e preenchido (saida) e qual
 *   e apenas leitura (`const`).
 * - Fronteira desacoplada: chamadores nao precisam conhecer codecs especificos
 *   nem o `ProviderManager`, apenas os tipos definidos em `sound_type.h`.
 */

bool LoadSound(SoundEntry &sound, SoundID sound_id);
bool LoadSoundData(SoundEntry &sound, bool new_format, SoundID sound_id, const std::string &name);

#endif /* SOUNDLOADER_FUNC_H */
