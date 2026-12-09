/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mock_fontcache.h Mock font cache implementation definition. */

#ifndef MOCK_FONTCACHE_H
#define MOCK_FONTCACHE_H

#include "../fontcache.h"
#include "../string_func.h"

/* [ESTUDO - MOCK OBJECT PARA TESTES UNITARIOS SEM INTERFACE GRAFICA]
 * Em testes automatizados (rodando em servidores de CI ou terminais sem GPU,
 * sem arquivos graficos e sem fontes do sistema), ainda precisamos testar codigo
 * de formatacao de strings, quebra de linha e layout de janelas que consulta
 * metricas de fonte. `MockFontCache` resolve isso implementando um "Mock"
 * (objeto simulado) da interface `FontCache`.
 *
 * Recursos de C++ e boas praticas de testes:
 * - Metodos deterministicos e ultraleves: `GetGlyphWidth` retorna sempre metade
 *   da altura padrao (`this->height / 2`) e `MapCharToGlyph` retorna o proprio
 *   codigo `key`, garantindo resultados previsiveis nos testes sem depender de
 *   fontes instaladas na maquina.
 * - `static void InitializeFontCaches()`: metodo estatico utilitario que percorre
 *   todos os valores de `FontSize` com `EnumRange(FontSize::End)` e registra um
 *   `std::make_unique<MockFontCache>(fs)` apenas onde ainda nao houver fonte
 *   carregada (`FontCache::Get(fs) != nullptr`), mantendo a operacao idempotente.
 * - `[[maybe_unused]]` (C++17): silencia avisos do compilador sobre parametros
 *   exigidos pela assinatura virtual mas desnecessarios na versao mock.
 */

/** Font cache for mocking basic use of fonts. */
class MockFontCache : public FontCache {
public:
	MockFontCache(FontSize fs) : FontCache(fs)
	{
		this->height = FontCache::GetDefaultFontHeight(this->fs);
	}

	void ClearFontCache() override {}
	const Sprite *GetGlyph(GlyphID) override { return nullptr; }
	uint GetGlyphWidth(GlyphID) override { return this->height / 2; }
	bool GetDrawGlyphShadow() override { return false; }
	GlyphID MapCharToGlyph(char32_t key, [[maybe_unused]] bool allow_fallback = true) override { return key; }
	std::string GetFontName() override { return "mock"; }
	bool IsBuiltInFont() override { return true; }

	static void InitializeFontCaches()
	{
		for (FontSize fs : EnumRange(FontSize::End)) {
			if (FontCache::Get(fs) != nullptr) continue;
			FontCache::Register(std::make_unique<MockFontCache>(fs));
		}
	}
};

#endif /* MOCK_FONTCACHE_H */
