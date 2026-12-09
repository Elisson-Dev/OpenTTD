/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file unix_main.cpp Main entry for Unix. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Este é o ponto de entrada (entry point) do OpenTTD em sistemas Unix/Linux.
 * Todo programa executável em C/C++ começa a rodar pela função `main`.
 *
 * Arquitetura: o OpenTTD separa o código dependente de sistema operacional
 * (pasta `src/os/unix/`, `src/os/windows/`, etc.) da lógica principal do jogo.
 * Aqui fazemos apenas a preparação inicial do sistema operacional e logo em
 * seguida chamamos `openttd_main()`, que é comum a todas as plataformas.
 */

/*
 * [ESTUDO - DIRETIVAS #include]
 * `#include "..."` copia o conteúdo de arquivos de cabeçalho (.h / .hpp) do projeto.
 * `#include <...>` inclui cabeçalhos padrão do sistema/biblioteca C ou C++.
 * - `stdafx.h`: cabeçalho pré-compilado com definições básicas usadas em quase todo o projeto.
 * - `safeguards.h`: incluído por último para proibir funções inseguras da biblioteca C (ex: `strcpy`, `sprintf`).
 */
#include "../../stdafx.h"
#include "../../openttd.h"
#include "../../crashlog.h"
#include "../../core/random_func.hpp"
#include "../../string_func.h"

#include <time.h>
#include <signal.h>

#include "../../safeguards.h"

/*
 * [ESTUDO - FUNÇÃO main E ARGUMENTOS DE LINHA DE COMANDO]
 * - `int`: tipo de retorno. Por convenção, retornar `0` indica sucesso e valor diferente de `0` indica erro.
 * - `CDECL`: macro de convenção de chamada (relevante principalmente no Windows; no Linux expande para nada).
 * - `int argc`: "argument count" — quantidade de argumentos passados no terminal (inclui o nome do executável).
 * - `char *argv[]`: "argument vector" — um array de ponteiros para strings estilo C (`char*`).
 *   Ex.: se você rodar `./openttd -e`, `argc` é 2, `argv[0]` é "./openttd" e `argv[1]` é "-e".
 */
int CDECL main(int argc, char *argv[])
{
	/* Make sure our arguments contain only valid UTF-8 characters. */
	/*
	 * [ESTUDO - std::vector E std::string_view]
	 * Em C++ moderno, evitamos trabalhar diretamente com arrays crus de C (`char *argv[]`).
	 * - `std::vector<T>`: uma lista dinâmica (array redimensionável) da biblioteca padrão.
	 * - `std::string_view`: uma "visão" leve (somente leitura) sobre uma string já existente na memória,
	 *   sem precisar copiar os caracteres (economiza tempo e memória).
	 * - `emplace_back(...)`: insere um novo elemento diretamente no final do vetor.
	 */
	std::vector<std::string_view> params;
	for (int i = 0; i < argc; ++i) {
		StrMakeValidInPlace(argv[i]);
		params.emplace_back(argv[i]);
	}

	/* [ESTUDO] `::` acessa um método estático da classe `CrashLog` (não precisa criar um objeto antes).
	 * Aqui registramos tratadores de falha para gerar um relatório caso o jogo trave (crash). */
	CrashLog::InitialiseCrashLog();

	/* [ESTUDO] Inicializa a semente do gerador de números pseudoaleatórios usando o horário atual.
	 * `nullptr` é o ponteiro nulo moderno do C++ (substitui o antigo `NULL` do C). */
	SetRandomSeed(time(nullptr));

	/* [ESTUDO] No Linux/Unix, tentar escrever em uma conexão de rede fechada gera o sinal `SIGPIPE`,
	 * que por padrão mata o programa. `SIG_IGN` instrui o SO a ignorar esse sinal para o jogo tratar o erro. */
	signal(SIGPIPE, SIG_IGN);

	/* [ESTUDO] Repassa o controle para a função principal multiplataforma em `src/openttd.cpp`. */
	return openttd_main(params);
}
