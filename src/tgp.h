/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file tgp.h Functions for the Perlin noise enhanced map generator. */

/*
 * [ESTUDO - ARQUITETURA: Encapsulamento via Header Minimalista]
 * Compare o tamanho deste header (apenas 2 funções declaradas!) com o tamanho
 * da implementação em `src/tgp.cpp` (mais de 1.000 linhas de matemática,
 * tabelas de amplitudes, histogramas, ondas senoidais e ruído de Perlin).
 *
 * Isso é uma excelente prática de engenharia em C++:
 * - O arquivo `.h` (interface pública) expõe SOMENTE o que outros módulos
 *   precisam chamar: gerar o terreno (`GenerateTerrainPerlin`) e estimar a
 *   altura máxima esperada (`GetEstimationTGPMapHeight`).
 * - Todos os detalhes internos ficam escondidos como `static` dentro de
 *   `src/tgp.cpp`, impedindo que o resto do projeto dependa de detalhes que
 *   podem mudar no futuro.
 */

#ifndef TGP_H
#define TGP_H

void GenerateTerrainPerlin();
uint GetEstimationTGPMapHeight();

#endif /* TGP_H */
