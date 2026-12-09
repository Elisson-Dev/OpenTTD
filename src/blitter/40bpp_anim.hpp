/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 40bpp_anim.hpp Animated 40 bpp blitter. */

#ifndef BLITTER_40BPP_OPTIMIZED_HPP
#define BLITTER_40BPP_OPTIMIZED_HPP


#include "32bpp_optimized.hpp"
#include "../video/video_driver.hpp"

/* [ESTUDO - INTERFACE 40BPP-ANIM E CAPACIDADE NEGOCIADA COM O DRIVER DE VÍDEO]
 * Este cabeçalho declara `Blitter_40bppAnim` (derivado de `Blitter_32bppOptimized`) e sua
 * fábrica `FBlitter_40bppAnim`, integrando o sistema de blitters ao `VideoDriver`.
 *
 * Recursos de C++ e padrões de projeto em destaque:
 * 1. Negociação dinâmica de suporte (`IsUsable() const override`): a fábrica sobrescreve
 *    `IsUsable()` consultando `VideoDriver::GetInstance()->SupportsAnimationBuffer()`,
 *    impedindo que este blitter seja escolhido por drivers sem suporte a buffer de 8 bits.
 * 2. Sincronização de dois buffers: além de `Draw()` e `Encode()`, sobrescreve todas as
 *    operações de framebuffer (`SetPixel`, `DrawRect`, `DrawLine`, `Copy*`, `ScrollBuffer`,
 *    `BufferSize`) para manter o buffer de 8bpp alinhado ao de 32bpp e sinaliza isso via
 *    `NeedsAnimationBuffer()`.
 * 3. Helper `static inline` protegido (`RealizeBlendedColour`): materializa a cor final de
 *    um pixel animado combinando `LookupColourInPalette(anim)` com o brilho extraído da
 *    cor RGBA já armazenada, usado ao misturar pixels semitransparentes ou ao copiar buffers.
 */

/** The optimized 40 bpp blitter (for OpenGL video driver). */
class Blitter_40bppAnim : public Blitter_32bppOptimized {
public:

	void SetPixel(void *video, int x, int y, PixelColour colour) override;
	void DrawRect(void *video, int width, int height, PixelColour colour) override;
	void DrawLine(void *video, int x, int y, int x2, int y2, int screen_width, int screen_height, PixelColour colour, int width, int dash) override;
	void CopyFromBuffer(void *video, const void *src, int width, int height) override;
	void CopyToBuffer(const void *video, void *dst, int width, int height) override;
	void CopyImageToBuffer(const void *video, void *dst, int width, int height, int dst_pitch) override;
	void ScrollBuffer(void *video, int &left, int &top, int &width, int &height, int scroll_x, int scroll_y) override;
	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	void DrawColourMappingRect(void *dst, int width, int height, PaletteID pal) override;
	Sprite *Encode(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator) override;
	size_t BufferSize(uint width, uint height) override;
	Blitter::PaletteAnimation UsePaletteAnimation() override;
	bool NeedsAnimationBuffer() override;

	std::string_view GetName()  override { return "40bpp-anim"; }

	template <BlitterMode mode> void Draw(const Blitter::BlitterParams *bp, ZoomLevel zoom);

protected:
	static inline Colour RealizeBlendedColour(uint8_t anim, Colour c)
	{
		return anim != 0 ? AdjustBrightness(LookupColourInPalette(anim), GetColourBrightness(c)) : c;
	}

};

/** Factory for the 40 bpp animated blitter (for OpenGL). */
class FBlitter_40bppAnim : public BlitterFactory {
protected:
	bool IsUsable() const override
	{
		return VideoDriver::GetInstance() == nullptr || VideoDriver::GetInstance()->SupportsAnimationBuffer();
	}

public:
	FBlitter_40bppAnim() : BlitterFactory("40bpp-anim", "40bpp Animation Blitter (OpenGL)") {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_40bppAnim>(); }
};

#endif /* BLITTER_40BPP_OPTIMIZED_HPP */
