/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 32bpp_simple.hpp Simple 32 bpp blitter. */

#ifndef BLITTER_32BPP_SIMPLE_HPP
#define BLITTER_32BPP_SIMPLE_HPP

#include "32bpp_base.hpp"
#include "factory.hpp"

/* [ESTUDO - CLASSE BASE CONCRETA 32BPP E PADRÃO FACTORY]
 * Este cabeçalho declara `Blitter_32bppSimple` e sua fábrica `FBlitter_32bppSimple`.
 * Além de ser um blitter utilizável, serve como classe pai para blitters mais avançados
 * (como `Blitter_32bppOptimized`), que herdam `DrawColourMappingRect()` dela.
 *
 * Recursos de C++ e estruturas de dados em destaque:
 * 1. Tipo aninhado privado (`struct Pixel`): agrupa os 6 canais (`r, g, b, a, m, v`) de
 *    cada pixel codificado (AoS — Array of Structures). É simples de ler, mas ocupa 6 bytes
 *    por pixel mesmo em áreas totalmente transparentes (problema resolvido pelo RLE).
 * 2. Polimorfismo com `override`: implementa os métodos virtuais puros de `Blitter`
 *    (`Draw`, `DrawColourMappingRect`, `Encode`, `GetName`).
 * 3. Padrão Abstract Factory (`BlitterFactory`): desacopla a descoberta e criação do
 *    blitter (`std::make_unique<Blitter_32bppSimple>()`) do motor de renderização.
 */

/** The most trivial 32 bpp blitter (without palette animation). */
class Blitter_32bppSimple : public Blitter_32bppBase {
	struct Pixel {
		uint8_t r;  ///< Red-channel
		uint8_t g;  ///< Green-channel
		uint8_t b;  ///< Blue-channel
		uint8_t a;  ///< Alpha-channel
		uint8_t m;  ///< Remap-channel
		uint8_t v;  ///< Brightness-channel
	};
public:
	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	void DrawColourMappingRect(void *dst, int width, int height, PaletteID pal) override;
	Sprite *Encode(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator) override;

	std::string_view GetName() override { return "32bpp-simple"; }
};

/** Factory for the simple 32 bpp blitter. */
class FBlitter_32bppSimple : public BlitterFactory {
public:
	FBlitter_32bppSimple() : BlitterFactory("32bpp-simple", "32bpp Simple Blitter (no palette animation)") {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_32bppSimple>(); }
};

#endif /* BLITTER_32BPP_SIMPLE_HPP */
