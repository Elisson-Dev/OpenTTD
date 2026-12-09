/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mock_spritecache.h Mock sprite cache definition. */

#ifndef MOCK_SPRITECACHE_H
#define MOCK_SPRITECACHE_H

/* [ESTUDO - INTERFACE MINIMA DE TEST HELPER E ISOLAMENTO DE DEPENDENCIAS]
 * Este cabecalho expoe apenas um unico ponto de entrada (MockGfxLoadSprites)
 * protegido por include guards (#ifndef / #define / #endif). Na arquitetura de
 * testes do OpenTTD, manter a fronteira do mock reduzida a uma unica funcao
 * esconde detalhes internos de spritecache_internal.h e do BlitterFactory dos
 * arquivos de teste, reduzindo tempo de compilacao e acoplamento.
 */

void MockGfxLoadSprites();

#endif /* MOCK_SPRITECACHE_H */
