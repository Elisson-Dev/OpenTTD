/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_sse4.cpp Implementation of the SSE4 32 bpp blitter. */

#ifdef WITH_SSE

#include "../stdafx.h"
#include "../zoom_func.h"
#include "../settings_type.h"
#include "32bpp_sse4.hpp"
#include "32bpp_sse_func.hpp"

#include "../safeguards.h"

/* [ESTUDO - UNIDADE DE TRADUÇÃO MÍNIMA PARA INSTANCIAÇÃO SSE4]
 * Este arquivo `.cpp` é intencionalmente enxuto: sua única responsabilidade visível é
 * incluir `32bpp_sse4.hpp` (que configura `SSE_VERSION 4` e `SSE_TARGET "sse4.1"`) e
 * instanciar a fábrica estática `FBlitter_32bppSSE4`.
 *
 * Recursos de C++ e arquitetura de compilação em destaque:
 * 1. Reúso de código via cabeçalho parametrizado por macros: toda a implementação SIMD
 *    de `Draw()` vive em templates/métodos inline nos cabeçalhos `32bpp_sse_type.h`,
 *    `32bpp_sse_func.hpp` e `32bpp_sse4.hpp`, compilados separadamente para cada nível
 *    de instruções (SSE2, SSSE3, SSE4.1) em unidades de tradução independentes.
 * 2. Auto-registro estático (`static FBlitter_32bppSSE4`): garante que a fábrica seja
 *    construída na inicialização do programa e registrada no catálogo global de blitters
 *    (com guarda `#ifdef WITH_SSE` para arquiteturas sem x86 SSE).
 */

/** Instantiation of the SSE4 32bpp blitter factory. */
static FBlitter_32bppSSE4 iFBlitter_32bppSSE4;

#endif /* WITH_SSE */
