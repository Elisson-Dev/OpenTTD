/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file gfxinit.h Functions related to the graphics initialization. */

#ifndef GFXINIT_H
#define GFXINIT_H

/* [ESTUDO - INTERFACE MINIMA E ENCAPSULAMENTO DE MODULO]
 * Este cabecalho exemplifica o principio de menor exposicao (information hiding)
 * em C/C++: toda a logica complexa de leitura de arquivos GRF, checagem de MD5,
 * remapeamento de paleta e ordenacao de sprites fica oculta em gfxinit.cpp.
 * Para o restante do motor do jogo, basta conhecer uma unica declaracao de
 * funcao livre (GfxLoadSprites), reduzindo dependencias de compilacao (#include)
 * e evitando acoplamento desnecessario. O par #ifndef/#define atua como
 * include guard, impedindo declaracoes duplicadas na mesma unidade de traducao.
 */

void GfxLoadSprites();

#endif /* GFXINIT_H */
