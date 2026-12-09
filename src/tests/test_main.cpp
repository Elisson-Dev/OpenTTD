/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file test_main.cpp Entry point for all the unit tests. */

/*
 * [ESTUDO - TESTES AUTOMATIZADOS: Ponto de Entrada do Framework Catch2]
 * O OpenTTD usa a biblioteca **Catch2** (um framework moderno e *header-only*
 * para testes unitários em C++).
 *
 * Por que existe este arquivo minúsculo de 14 linhas separado dos demais testes?
 * A macro `#define CATCH_CONFIG_MAIN` instrui o Catch2 a gerar a função `main()`
 * do executável de testes (com filtros por linha de comando, contagem de falhas
 * e relatórios) APENAS nesta unidade de tradução (`test_main.cpp`).
 * Assim, todos os outros arquivos em `src/tests/*.cpp` só dão `#include` no
 * header e compilam muito mais rápido!
 */

#include "../stdafx.h"

#define CATCH_CONFIG_MAIN
#define DO_NOT_USE_WMAIN
#include "../3rdparty/catch2/catch.hpp"
