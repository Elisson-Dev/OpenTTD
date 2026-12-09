/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file object.h Functions related to objects. */

#ifndef OBJECT_H
#define OBJECT_H

#include "tile_type.h"
#include "company_type.h"
#include "object_type.h"

/* [ESTUDO - INTERFACE PUBLICA DO SUBSISTEMA DE OBJETOS]
 * Reúne os pontos de entrada públicos para objetos do mapa (sedes de empresa/HQ,
 * faróis, transmissores e objetos personalizados por NewGRFs): evolução da HQ por
 * pontuação, criação direta de um objeto no mapa e abertura da janela seletora.
 * Recursos de C++ voltados a baixo acoplamento neste cabeçalho:
 * - Inclui apenas cabeçalhos *_type.h e usa forward declaration inline (struct Town *)
 *   para evitar arrastar a definição completa de Town ou Window para quem o inclui.
 * - BuildObject emprega argumentos padrão (owner, town e view) para simplificar
 *   chamadas comuns (como geração de mapa) sem precisar de múltiplas sobrecargas.
 */
void UpdateCompanyHQ(TileIndex tile, uint score);

void BuildObject(ObjectType type, TileIndex tile, CompanyID owner = OWNER_NONE, struct Town *town = nullptr, uint8_t view = 0);

Window *ShowBuildObjectPicker();

#endif /* OBJECT_H */
