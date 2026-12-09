/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_optimized.hpp Optimized 32 bpp blitter. */

#ifndef BLITTER_32BPP_OPTIMIZED_HPP
#define BLITTER_32BPP_OPTIMIZED_HPP

#include "32bpp_simple.hpp"

/* [ESTUDO - LAYOUT DE SPRITE COM FLEXIBLE ARRAY MEMBER (32BPP OPTIMIZED)]
 * Este cabeçalho define `Blitter_32bppOptimized`, que herda de `Blitter_32bppSimple` e
 * substitui o formato bruto de pixels por um layout compactado em memória contígua.
 *
 * Recursos de C++ e estruturas de dados em destaque:
 * 1. Flexible Array Member (`uint8_t data[]` em `SpriteData`): técnica herdada do C onde
 *    o cabeçalho (`offset[2]`) e os bytes de todos os níveis de zoom são alocados em um
 *    único bloco contíguo de memória via `SpriteAllocator`, reduzindo indireções e falhas
 *    de cache (cache misses).
 * 2. Indexação por nível de zoom (`SpriteCollMap<uint32_t> offset[2]`): guarda os
 *    deslocamentos em bytes dentro de `data[]` para os dois fluxos (cores RGBA e canal de
 *    remapeamento/RLE) em cada `ZoomLevel`.
 * 3. Encapsulamento `protected` com templates (`EncodeInternal<Tpal_to_rgb>` e `Draw`):
 *    permite que subclasses como `Blitter_32bppAnim` reutilizem o mesmo núcleo genérico
 *    mudando apenas o parâmetro booleano em tempo de compilação.
 */

/** The optimised 32 bpp blitter (without palette animation). */
class Blitter_32bppOptimized : public Blitter_32bppSimple {
public:
	/** Data stored about a (single) sprite. */
	struct SpriteData {
		SpriteCollMap<uint32_t> offset[2]; ///< Offsets (from .data) to streams for different zoom levels, and the normal and remap image information.
		uint8_t data[];                      ///< Data, all zoomlevels.
	};

	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	Sprite *Encode(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator) override;

	std::string_view GetName() override { return "32bpp-optimized"; }

	template <BlitterMode mode, bool Tpal_to_rgb = false> void Draw(const Blitter::BlitterParams *bp, ZoomLevel zoom);

protected:
	template <bool Tpal_to_rgb> void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom);
	template <bool Tpal_to_rgb> Sprite *EncodeInternal(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator);
};

/** Factory for the optimised 32 bpp blitter (without palette animation). */
class FBlitter_32bppOptimized : public BlitterFactory {
public:
	FBlitter_32bppOptimized() : BlitterFactory("32bpp-optimized", "32bpp Optimized Blitter (no palette animation)") {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_32bppOptimized>(); }
};

#endif /* BLITTER_32BPP_OPTIMIZED_HPP */
