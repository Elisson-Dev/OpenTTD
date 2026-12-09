/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_sse4.hpp SSE4 32 bpp blitter. */

#ifndef BLITTER_32BPP_SSE4_HPP
#define BLITTER_32BPP_SSE4_HPP

#ifdef WITH_SSE

#ifndef SSE_VERSION
#define SSE_VERSION 4
#endif

#ifndef SSE_TARGET
#define SSE_TARGET "sse4.1"
#endif

#ifndef FULL_ANIMATION
#define FULL_ANIMATION 0
#endif

#include "32bpp_ssse3.hpp"

/* [ESTUDO - HIERARQUIA PROGRESSIVA SSE2 -> SSSE3 -> SSE4.1]
 * Este cabeçalho declara `Blitter_32bppSSE4`, que herda de `Blitter_32bppSSSE3` e ativa
 * instruções SSE4.1 (como `_mm_insert_epi32` / PINSRD) via macros de pré-processador.
 *
 * Recursos de C++ e arquitetura em destaque:
 * 1. Configuração por macros antes da inclusão (`SSE_VERSION 4`, `SSE_TARGET "sse4.1"`,
 *    `FULL_ANIMATION 0`): guarda `#ifndef` permite que um cabeçalho derivado (como
 *    `32bpp_anim_sse4.hpp`) sobrescreva `FULL_ANIMATION` para `1` antes de incluir este arquivo.
 * 2. Herança incremental de capacidades: `Blitter_32bppSSE4` herda `Encode()` e utilitários
 *    de `Blitter_32bppSSSE3`/`Blitter_32bppSSE2`, sobrescrevendo apenas `Draw()` e `GetName()`.
 * 3. Detecção de SSE4.1 por CPUID: `HasCPUIDFlag(1, 2, 19)` verifica o bit 19 de ECX
 *    (folha 1) para registrar o blitter somente em CPUs com suporte a SSE4.1.
 */

/** The SSE4 32 bpp blitter (without palette animation). */
class Blitter_32bppSSE4 : public Blitter_32bppSSSE3 {
public:
	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	template <BlitterMode mode, Blitter_32bppSSE_Base::ReadMode read_mode, Blitter_32bppSSE_Base::BlockType bt_last, bool translucent>
	void Draw(const Blitter::BlitterParams *bp, ZoomLevel zoom);
	std::string_view GetName() override { return "32bpp-sse4"; }
};

/** Factory for the SSE4 32 bpp blitter (without palette animation). */
class FBlitter_32bppSSE4: public BlitterFactory {
public:
	FBlitter_32bppSSE4() : BlitterFactory("32bpp-sse4", "32bpp SSE4 Blitter (no palette animation)", HasCPUIDFlag(1, 2, 19)) {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_32bppSSE4>(); }
};

#endif /* WITH_SSE */
#endif /* BLITTER_32BPP_SSE4_HPP */
