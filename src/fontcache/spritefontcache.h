/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file spritefontcache.h Sprite font cache implementation definition. */

#ifndef SPRITEFONTCACHE_H
#define SPRITEFONTCACHE_H

#include "../fontcache.h"

/* [ESTUDO - FONTE BASEADA EM SPRITES E INTERFACE FONTCACHE]
 * `SpriteFontCache` representa a fonte classica embutida do OpenTTD, onde cada
 * letra nao e desenhada por curvas vetoriais (como TrueType), mas sim buscada
 * como um sprite de bitmap pre-desenhado nos arquivos graficos do jogo (baseset
 * ou NewGRFs). E por isso que ela funciona em qualquer sistema sem depender de
 * fontes instaladas no sistema operacional.
 *
 * Conceitos de C++ em destaque:
 * - Polimorfismo por heranca (`: public FontCache`): o renderizador de texto
 *   do OpenTTD usa apenas `FontCache*`, sem precisar saber se o glifo veio de
 *   um sprite classico, FreeType, DirectWrite ou CoreText.
 * - Tipo `char32_t` (C++11): representa um codigo de ponto Unicode completo
 *   (UTF-32 de 32 bits), capaz de enderecar qualquer caractere Unicode sem
 *   depender de pares substitutos.
 * - Parametro com valor padrao (`bool allow_fallback = true`): simplifica a
 *   chamada quando o comportamento padrao basta, mantendo compatibilidade com
 *   a assinatura virtual definida na classe base.
 * - Retorno `const Sprite *`: ponteiro para dados somente-leitura; quem chama
 *   pode desenhar o sprite, mas nao pode alterar seus pixels ou liberar a memoria.
 */

/** Font cache for fonts that are based on a freetype font. */
class SpriteFontCache : public FontCache {
public:
	SpriteFontCache(FontSize fs);
	void ClearFontCache() override;
	const Sprite *GetGlyph(GlyphID key) override;
	uint GetGlyphWidth(GlyphID key) override;
	bool GetDrawGlyphShadow() override;
	GlyphID MapCharToGlyph(char32_t key, bool allow_fallback = true) override;
	std::string GetFontName() override { return "sprite"; }
	bool IsBuiltInFont() override { return true; }
};

#endif /* SPRITEFONTCACHE_H */
