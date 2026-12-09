/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file townname_func.h %Town name generator stuff. */

/* [ESTUDO - CABEÇALHO DE FUNÇÕES (*_FUNC.H) E PARÂMETROS PADRÃO]
 * Seguindo a convenção modular do OpenTTD, townname_func.h declara apenas as
 * operações (enquanto townname_type.h guarda os tipos), reduzindo dependências de
 * compilação em arquivos que só precisam de tipos ou só chamam funções.
 * - Sobrecarga de GetTownName(): permite gerar um nome tanto diretamente a partir
 *   de um ponteiro const Town * quanto de parâmetros + semente antes da criação.
 * - Argumentos padrão (TownNames *town_names = nullptr) tornam opcional o cache de
 *   unicidade em lote usado na geração de mundos em VerifyTownName e GenerateTownName.
 */

#ifndef TOWNNAME_FUNC_H
#define TOWNNAME_FUNC_H

#include "core/random_func.hpp"
#include "townname_type.h"

std::string GetTownName(const TownNameParams *par, uint32_t townnameparts);
std::string GetTownName(const Town *t);
bool VerifyTownName(uint32_t r, const TownNameParams *par, TownNames *town_names = nullptr);
bool GenerateTownName(Randomizer &randomizer, uint32_t *townnameparts, TownNames *town_names = nullptr);

#endif /* TOWNNAME_FUNC_H */
