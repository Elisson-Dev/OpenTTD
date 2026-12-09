/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file mock_environment.h Singleton instance to create a mock FontCache/SpriteCache environment. */

/*
 * [ESTUDO - TESTES & PADRÃO MEYERS' SINGLETON: O que é um Mock?]
 * Para testar componentes de interface (como layouts de janelas/widgets), o
 * código precisa de um `FontCache` e um `SpriteCache` — mas em testes unitários
 * automatizados (CI/GitHub Actions) não temos janela gráfica nem arquivos de
 * sprites no disco!
 *
 * A solução é usar **Mocks** (dublês de teste): versões falsas e ultraleves
 * (`MockGfxLoadSprites`, `MockFontCache`) que simulam o ambiente em memória!
 *
 * Repare também na implementação clássica do **Meyers' Singleton** (C++11+):
 * 1. `static MockEnvironment instance;` DENTRO de `Instance()` é inicializado
 *    apenas na primeira chamada e garantidamente *thread-safe* em C++11+;
 * 2. Construtor de cópia e `operator=` deletados (`= delete`) impedem duplicatas;
 * 3. Construtor `private` garante que ninguém crie uma segunda instância.
 */

#ifndef MOCK_ENVIRONMENT_H
#define MOCK_ENVIRONMENT_H

#include "mock_fontcache.h"
#include "mock_spritecache.h"

/** Singleton class to set up the mock environment once. */
class MockEnvironment {
public:
	static MockEnvironment &Instance()
	{
		static MockEnvironment instance;
		return instance;
	}

	MockEnvironment(MockEnvironment const &) = delete;
	void operator=(MockEnvironment const &) = delete;

private:
	MockEnvironment()
	{
		/* Mock SpriteCache initialization is needed for some widget generators. */
		MockGfxLoadSprites();

		/* Mock FontCache initialization is needed for some NWidgetParts. */
		MockFontCache::InitializeFontCaches();
	}
};

#endif /* MOCK_ENVIRONMENT_H */
