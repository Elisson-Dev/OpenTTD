/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 8bpp_base.hpp Base for all 8 bpp blitters. */

#ifndef BLITTER_8BPP_BASE_HPP
#define BLITTER_8BPP_BASE_HPP

#include "base.hpp"

/* [ESTUDO - CLASSE BASE ABSTRATA PARA BLITTERS 8BPP]
 * Este cabeçalho define `Blitter_8bppBase`, camada intermediária entre a interface abstrata
 * `Blitter` e os blitters 8bpp concretos (como `8bpp_simple` e `8bpp_optimized`).
 *
 * Recursos de C++ e arquitetura em destaque:
 * 1. Classe abstrata parcial (Template Method / Hierarquia em camadas): implementa todas
 *    as primitivas de framebuffer 8bpp (`MoveTo`, `SetPixel`, `DrawLine`, `DrawRect`,
 *    `Copy*`, `ScrollBuffer`, `BufferSize`, `DrawColourMappingRect`) mas deixa `Draw()`,
 *    `Encode()` e `GetName()` puramente virtuais para as subclasses concretas.
 * 2. Profundidade de cor (`GetScreenDepth() override { return 8; }`): informa ao motor
 *    gráfico e ao driver de vídeo que cada pixel ocupa 8 bits (1 byte indexado).
 * 3. Simetria arquitetural com `Blitter_32bppBase`: ambas compartilham a mesma interface
 *    `Blitter`, permitindo ao OpenTTD alternar entre modos 8bpp e 32bpp transparentemente.
 */

/** Base for all 8bpp blitters. */
class Blitter_8bppBase : public Blitter {
public:
	uint8_t GetScreenDepth() override { return 8; }
	void DrawColourMappingRect(void *dst, int width, int height, PaletteID pal) override;
	void *MoveTo(void *video, int x, int y) override;
	void SetPixel(void *video, int x, int y, PixelColour colour) override;
	void DrawLine(void *video, int x, int y, int x2, int y2, int screen_width, int screen_height, PixelColour colour, int width, int dash) override;
	void DrawRect(void *video, int width, int height, PixelColour colour) override;
	void CopyFromBuffer(void *video, const void *src, int width, int height) override;
	void CopyToBuffer(const void *video, void *dst, int width, int height) override;
	void CopyImageToBuffer(const void *video, void *dst, int width, int height, int dst_pitch) override;
	void ScrollBuffer(void *video, int &left, int &top, int &width, int &height, int scroll_x, int scroll_y) override;
	size_t BufferSize(uint width, uint height) override;
	void PaletteAnimate(const Palette &palette) override;
	Blitter::PaletteAnimation UsePaletteAnimation() override;
};

#endif /* BLITTER_8BPP_BASE_HPP */
