/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file truetypefontcache.cpp Common base implementation for font file based font caches. */

#include "../stdafx.h"
#include "../debug.h"
#include "../fontcache.h"
#include "../core/bitmath_func.hpp"
#include "../gfx_layout.h"
#include "truetypefontcache.h"

#include "../safeguards.h"

/* [ESTUDO - CLASSE BASE TRUETYPE, DESPACHO NO DESTRUTOR E MOVE SEMANTICS]
 * `TrueTypeFontCache` e a classe base intermediaria compartilhada por todos os
 * backends de fonte vetorial (FreeType, Win32/DirectWrite, CoreText/macOS).
 * Ela centraliza o cache de glifos ja rasterizados (`glyph_to_sprite_map`) para
 * nao precisar desenhar o mesmo caractere a partir do arquivo TTF a cada frame.
 *
 * Pontos importantes de C++ neste bloco:
 * - Lista de inicializacao no construtor (`: FontCache(fs), req_size(pixels)`):
 *   constroi a classe base e inicializa membros diretamente, antes de entrar no
 *   corpo do construtor.
 * - Chamada qualificada no destrutor (`this->TrueTypeFontCache::ClearFontCache()`):
 *   em C++, dentro de um destrutor, chamadas virtuais NUNCA descem para classes
 *   derivadas (pois a parte derivada ja foi destruida). Qualificar o nome da
 *   classe torna esse comportamento estatico explicito para quem le o codigo.
 * - Referencia rvalue (`GlyphEntry &&glyph`) e `std::move(glyph)` em `SetGlyphPtr`:
 *   transfere a posse dos recursos (como o buffer de bitmap do glifo) para o
 *   mapa de cache sem copiar os pixels na memoria (semantica de movimentacao, C++11).
 */

/**
 * Create a new TrueTypeFontCache.
 * @param fs     The font size that is going to be cached.
 * @param pixels The number of pixels this font should be high.
 */
TrueTypeFontCache::TrueTypeFontCache(FontSize fs, int pixels) : FontCache(fs), req_size(pixels)
{
}

/**
 * Free everything that was allocated for this font cache.
 */
TrueTypeFontCache::~TrueTypeFontCache()
{
	/* Virtual functions get called statically in destructors, so make it explicit to remove any confusion. */
	this->TrueTypeFontCache::ClearFontCache();
}

/**
 * Reset cached glyphs.
 */
void TrueTypeFontCache::ClearFontCache()
{
	this->glyph_to_sprite_map.clear();
	Layouter::ResetFontCache(this->fs);
}


TrueTypeFontCache::GlyphEntry *TrueTypeFontCache::GetGlyphPtr(GlyphID key)
{
	auto found = this->glyph_to_sprite_map.find(key);
	if (found == std::end(this->glyph_to_sprite_map)) return nullptr;
	return &found->second;
}

TrueTypeFontCache::GlyphEntry &TrueTypeFontCache::SetGlyphPtr(GlyphID key, GlyphEntry &&glyph)
{
	this->glyph_to_sprite_map[key] = std::move(glyph);
	return this->glyph_to_sprite_map[key];
}

bool TrueTypeFontCache::GetDrawGlyphShadow()
{
	return this->fs == FontSize::Normal && GetFontAAState();
}

/* [ESTUDO - DELEGACAO PARA FONTE PAI E LAZY LOADING DE GLIFOS]
 * `GetGlyphWidth` e `GetGlyph` exibem dois padroes arquiteturais classicos:
 * 1. Cadeia de delegacao (`this->parent`): se o `GlyphID` tiver o bit
 *    `SPRITE_GLYPH` ligado (`(key & SPRITE_GLYPH) != 0`), trata-se de um icone
 *    ou glifo especial do jogo (como simbolos de trem ou setas) que nao existe
 *    no arquivo TTF; entao a chamada e delegada para `this->parent` (geralmente
 *    o `SpriteFontCache`).
 * 2. Cache sob demanda (Lazy Loading / Memoization): busca-se primeiro no mapa
 *    interno com `GetGlyphPtr(key)`. Se o ponteiro for `nullptr` ou ainda nao
 *    tiver pixels (`glyph->data == nullptr`), `InternalGetGlyph` (metodo virtual
 *    implementado por cada SO/biblioteca) rasteriza o glifo uma unica vez e o
 *    armazena para usos futuros.
 */

uint TrueTypeFontCache::GetGlyphWidth(GlyphID key)
{
	if ((key & SPRITE_GLYPH) != 0) return this->parent->GetGlyphWidth(key);

	GlyphEntry *glyph = this->GetGlyphPtr(key);
	if (glyph == nullptr || glyph->data == nullptr) {
		this->GetGlyph(key);
		glyph = this->GetGlyphPtr(key);
	}

	return glyph->width;
}

const Sprite *TrueTypeFontCache::GetGlyph(GlyphID key)
{
	if ((key & SPRITE_GLYPH) != 0) return this->parent->GetGlyph(key);

	/* Check for the glyph in our cache */
	GlyphEntry *glyph = this->GetGlyphPtr(key);
	if (glyph != nullptr && glyph->data != nullptr) return glyph->GetSprite();

	return this->InternalGetGlyph(key, GetFontAAState());
}
