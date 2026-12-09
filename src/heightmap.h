/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file heightmap.h Functions related to creating heightmaps from files. */

#ifndef HEIGHTMAP_H
#define HEIGHTMAP_H

#include "fileio_type.h"

/* [ESTUDO - CONTRATO DE CARREGAMENTO DE HEIGHTMAPS E STRING_VIEW]
 * Expoe a API publica para ler dimensoes e carregar mapas de altura (PNG/BMP),
 * alem de utilitarios de geracao de terreno (FlatEmptyWorld e FixSlopes).
 * Pontos didaticos de C++ e arquitetura neste cabecalho:
 * - enum HeightmapRotation : uint8_t: define tamanho explicito de 1 byte e
 *   ilustra um contrato entre codigo e dados externos (a ordem dos valores
 *   precisa coincidir com as strings de interface em lang/english.txt).
 * - std::string_view (C++17) em GetHeightmapDimensions e LoadHeightmap: aceita
 *   tanto const char* quanto std::string sem alocar copias temporarias.
 * - Separacao de responsabilidades: oculta completamente libpng, decodificacao
 *   BMP e limites de seguranca dentro de heightmap.cpp.
 */

/**
 * Order of these enums has to be the same as in lang/english.txt
 * Otherwise you will get inconsistent behaviour.
 */
enum HeightmapRotation : uint8_t {
	HM_COUNTER_CLOCKWISE, ///< Rotate the map counter clockwise 45 degrees
	HM_CLOCKWISE,         ///< Rotate the map clockwise 45 degrees
};

bool GetHeightmapDimensions(DetailedFileType dft, std::string_view filename, uint *x, uint *y);
bool LoadHeightmap(DetailedFileType dft, std::string_view filename);
void FlatEmptyWorld(uint8_t tile_height);
void FixSlopes();

#endif /* HEIGHTMAP_H */
