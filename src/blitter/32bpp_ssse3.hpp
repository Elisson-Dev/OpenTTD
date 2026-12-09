/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_ssse3.hpp SSSE3 32 bpp blitter. */

#ifndef BLITTER_32BPP_SSSE3_HPP
#define BLITTER_32BPP_SSSE3_HPP

#ifdef WITH_SSE

#ifndef SSE_VERSION
#define SSE_VERSION 3
#endif

#ifndef SSE_TARGET
#define SSE_TARGET "ssse3"
#endif

#ifndef FULL_ANIMATION
#define FULL_ANIMATION 0
#endif

#include "32bpp_sse2.hpp"

/* [ESTUDO - BLITTER 32BPP-SSSE3 E DETECÇÃO VIA CPUID]
 * Este cabeçalho define `Blitter_32bppSSSE3` como camada intermediária entre SSE2 e SSE4.1,
 * aproveitando a instrução SSSE3 `PSHUFB` (`_mm_shuffle_epi8`) para acelerar embaralhamento
 * de bytes no alpha blending e no empacotamento de pixels.
 *
 * Recursos de C++ e arquitetura em destaque:
 * 1. Cadeia de configuração por macros (`SSE_VERSION 3`, `SSE_TARGET "ssse3"`): envoltas
 *    em `#ifndef` para que `32bpp_sse4.hpp` possa incluir este cabeçalho preservando seus
 *    próprios defines (`SSE_VERSION 4`).
 * 2. Sobrecarga de método virtual e template com o mesmo nome (`Draw`): o `Draw` virtual
 *    (`override`) recebe parâmetros dinâmicos e despacha para o `Draw<...>` templated.
 * 3. Verificação de CPUID para SSSE3: `HasCPUIDFlag(1, 2, 9)` testa o bit 9 de ECX
 *    (folha 1 do CPUID), garantindo que a fábrica só ative o blitter se a CPU suportar SSSE3.
 */

/** The SSSE3 32 bpp blitter (without palette animation). */
class Blitter_32bppSSSE3 : public Blitter_32bppSSE2 {
public:
	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	template <BlitterMode mode, Blitter_32bppSSE_Base::ReadMode read_mode, Blitter_32bppSSE_Base::BlockType bt_last, bool translucent>
	void Draw(const Blitter::BlitterParams *bp, ZoomLevel zoom);
	std::string_view GetName() override { return "32bpp-ssse3"; }
};

/** Factory for the SSSE3 32 bpp blitter (without palette animation). */
class FBlitter_32bppSSSE3: public BlitterFactory {
public:
	FBlitter_32bppSSSE3() : BlitterFactory("32bpp-ssse3", "32bpp SSSE3 Blitter (no palette animation)", HasCPUIDFlag(1, 2, 9)) {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_32bppSSSE3>(); }
};

#endif /* WITH_SSE */
#endif /* BLITTER_32BPP_SSSE3_HPP */
