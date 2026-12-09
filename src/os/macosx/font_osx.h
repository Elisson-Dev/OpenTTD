/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file font_osx.h Functions related to font handling on MacOS. */

#ifndef FONT_OSX_H
#define FONT_OSX_H

#include "../../fontcache/truetypefontcache.h"
#include "macos.h"

#include <CoreFoundation/CoreFoundation.h>

/* [ESTUDO - ADAPTADOR DE FONTES NATIVO, MOVE SEMANTICS E OVERRIDE]
 * Este cabecalho declara CoreTextFontCache, implementacao especifica para macOS
 * da hierarquia polimorfica TrueTypeFontCache -> FontCache.
 *
 * Pontos-chave de C++ e arquitetura:
 * - Encapsulamento de plataforma: esconde detalhes do framework CoreText
 *   (CTFontDescriptorRef e CTFontRef) por tras da interface comum de FontCache,
 *   expondo o handle bruto apenas via GetOSHandle() como const void *.
 * - Posse exclusiva com RAII e semantica de movimento: os membros font_desc e font
 *   usam CFAutoRelease<T>, e o construtor recebe CFAutoRelease<CTFontDescriptorRef> &&
 *   (rvalue reference) para transferir a posse do descritor sem copiar ou vazar.
 * - Seguranca polimorfica: metodos sobrescritos sao anotados com override, fazendo
 *   o compilador validar que correspondem exatamente a metodos virtuais da base.
 */

class CoreTextFontCache : public TrueTypeFontCache {
	CFAutoRelease<CTFontDescriptorRef> font_desc; ///< Font descriptor excluding font size.
	CFAutoRelease<CTFontRef> font;                ///< CoreText font handle.

	std::string font_name;                        ///< Cached font name.

	void SetFontSize(int pixels);
	const Sprite *InternalGetGlyph(GlyphID key, bool use_aa) override;
public:
	CoreTextFontCache(FontSize fs, CFAutoRelease<CTFontDescriptorRef> &&font, int pixels);

	void ClearFontCache() override;
	GlyphID MapCharToGlyph(char32_t key, bool allow_fallback = true) override;
	std::string GetFontName() override { return font_name; }
	bool IsBuiltInFont() override { return false; }
	const void *GetOSHandle() override { return font.get(); }
};

void LoadCoreTextFont(FontSize fs);

#endif /* FONT_OSX_H */
