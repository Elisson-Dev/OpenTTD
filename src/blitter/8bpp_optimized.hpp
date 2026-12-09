/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 8bpp_optimized.hpp An optimized 8 bpp blitter. */

#ifndef BLITTER_8BPP_OPTIMIZED_HPP
#define BLITTER_8BPP_OPTIMIZED_HPP

#include "8bpp_base.hpp"
#include "factory.hpp"

/* [ESTUDO - CABECALHO DO BLITTER 8BPP OTIMIZADO E FLEXIBLE ARRAY MEMBER]
 * Declara Blitter_8bppOptimized (marcado com final para impedir heranca e
 * permitir desvirtualizacao pelo compilador) e sua fabrica FBlitter_8bppOptimized.
 * Destaque em C/C++:
 * - SpriteData usa um membro de array flexivel (uint8_t data[]) combinado com
 *   SpriteCollMap<uint32_t> offset, permitindo alocar cabecalho e payload RLE
 *   de todos os niveis de zoom em um unico bloco contiguo de memoria (localidade de cache).
 * - Padrao Factory Method: FBlitter_8bppOptimized herda de BlitterFactory e
 *   retorna std::unique_ptr<Blitter> via std::make_unique, garantindo posse exclusiva
 *   e liberacao automatica (RAII) sem ponteiros brutos proprietarios.
 * - GetName() retorna std::string_view (C++17), evitando copias de string.
 */

/** 8bpp blitter optimised for speed. */
class Blitter_8bppOptimized final : public Blitter_8bppBase {
public:
	/** Data stored about a (single) sprite. */
	struct SpriteData {
		SpriteCollMap<uint32_t> offset; ///< Offsets (from .data) to streams for different zoom levels.
		uint8_t data[];                   ///< Data, all zoomlevels.
	};

	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	Sprite *Encode(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator) override;

	std::string_view GetName() override { return "8bpp-optimized"; }
};

/** Factory for the 8bpp blitter optimised for speed. */
class FBlitter_8bppOptimized : public BlitterFactory {
public:
	FBlitter_8bppOptimized() : BlitterFactory("8bpp-optimized", "8bpp Optimized Blitter (compression + all-ZoomLevel cache)") {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_8bppOptimized>(); }
};

#endif /* BLITTER_8BPP_OPTIMIZED_HPP */
