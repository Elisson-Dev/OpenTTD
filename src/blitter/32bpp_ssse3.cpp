/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_ssse3.cpp Implementation of the SSSE3 32 bpp blitter. */

#ifdef WITH_SSE

#include "../stdafx.h"
#include "../zoom_func.h"
#include "../settings_type.h"
#include "32bpp_ssse3.hpp"
#include "32bpp_sse_func.hpp"

#include "../safeguards.h"

/* [ESTUDO - UNIDADE DE TRADUÇÃO DO BLITTER 32BPP-SSSE3]
 * Assim como `32bpp_sse4.cpp`, esta unidade de tradução instancia a fábrica estática
 * `FBlitter_32bppSSSE3` e dispara a compilação das versões SSSE3 de `Draw()` definidas
 * em `32bpp_sse_func.hpp` com `SSE_VERSION 3` e `SSE_TARGET "ssse3"`.
 *
 * Por que um `.cpp` separado para cada nível SSE?
 * 1. Compilação multi-alvo segura: cada unidade `.cpp` gera código de máquina isolado
 *    para sua extensão SIMD (aqui SSSE3, destacando-se a instrução `PSHUFB` / `_mm_shuffle_epi8`),
 *    evitando que o compilador vaze instruções incompatíveis para outras partes do executável.
 * 2. Registro automático desacoplado: basta linkar este objeto para o blitter `32bpp-ssse3`
 *    aparecer disponível em CPUs compatíveis, sem alterar um `switch` central de blitters.
 */

/** Instantiation of the SSSE3 32bpp blitter factory. */
static FBlitter_32bppSSSE3 iFBlitter_32bppSSSE3;

#endif /* WITH_SSE */
