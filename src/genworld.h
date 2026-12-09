/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file genworld.h Functions related to world/map generation. */

/*
 * [ESTUDO - ARQUITETURA: Geração Procedural de Mundos (World Generation)]
 * Este arquivo declara a interface do sistema que cria um novo mapa do zero
 * (Novo Jogo, Editor de Cenários ou importação de Heightmap/mapa de altura).
 *
 * A geração de um mundo no OpenTTD funciona como uma "linha de montagem"
 * (pipeline) dividida em etapas bem definidas:
 *   1. Alocar a matriz de tiles do mapa e reiniciar a economia;
 *   2. Esculpir o relevo (montanhas, mares, costas) via algoritmo procedural
 *      — como o TerraGenesis Perlin em `src/tgp.cpp`;
 *   3. Traçar rios, rochas, cidades, indústrias, objetos (faróis/torres) e árvores;
 *   4. Rodar alguns ciclos iniciais de simulação (para neve, crescimento, scripts).
 *
 * Conceitos de C++ para iniciantes em destaque neste header:
 * - `enum` com tipo subjacente (`: uint8_t`) e `enum class` (enumeração forte);
 * - Constantes de tempo de compilação (`static const` e `static constexpr`);
 * - Ponteiros para função (`typedef void GWDoneProc();`) usados como "callbacks";
 * - `extern` para compartilhar uma variável global entre múltiplos `.cpp`.
 */

#ifndef GENWORLD_H
#define GENWORLD_H

#include "landscape_type.h"

/*
 * [ESTUDO - C++: `enum : uint8_t` e Valores Sentinela]
 * Especificar `: uint8_t` após o nome do `enum` garante que cada valor ocupe
 * exatamente 1 byte na memória (0 a 255), economizando espaço em structs de
 * configuração e mantendo compatibilidade ao salvar jogos.
 *
 * Logo abaixo, `GENERATE_NEW_SEED = UINT32_MAX` (4.294.967.295) é um
 * "valor sentinela": um número reservado que significa "sortear uma semente
 * aleatória nova em vez de usar um número fixo digitado pelo jogador".
 */
/** Constants related to world generation */
enum LandscapeGenerator : uint8_t {
	/* Order of these enums has to be the same as in lang/english.txt
	 * Otherwise you will get inconsistent behaviour. */
	LG_ORIGINAL     = 0,  ///< The original landscape generator
	LG_TERRAGENESIS = 1,  ///< TerraGenesis Perlin landscape generator
};

static const uint32_t GENERATE_NEW_SEED = UINT32_MAX; ///< Create a new random seed

/** Modes for GenerateWorld */
enum GenWorldMode : uint8_t {
	GWM_NEWGAME   = 0, ///< Generate a map for a new game
	GWM_EMPTY     = 1, ///< Generate an empty map (sea-level)
	GWM_RANDOM    = 2, ///< Generate a random map for SE
	GWM_HEIGHTMAP = 3, ///< Generate a newgame from a heightmap
};

/** Smoothness presets. */
enum TgenSmoothness : uint8_t {
	TGEN_SMOOTHNESS_BEGIN,      ///< First smoothness value.
	TGEN_SMOOTHNESS_VERY_SMOOTH = TGEN_SMOOTHNESS_BEGIN, ///< Smoothness preset 'very smooth'.
	TGEN_SMOOTHNESS_SMOOTH,     ///< Smoothness preset 'smooth'.
	TGEN_SMOOTHNESS_ROUGH,      ///< Smoothness preset 'rough'.
	TGEN_SMOOTHNESS_VERY_ROUGH, ///< Smoothness preset 'very rough'.

	TGEN_SMOOTHNESS_END,        ///< Used to iterate.
};

static const uint CUSTOM_SEA_LEVEL_NUMBER_DIFFICULTY = 4; ///< Value for custom sea level in difficulty settings.
static const uint CUSTOM_SEA_LEVEL_MIN_PERCENTAGE = 1;    ///< Minimum percentage a user can specify for custom sea level.
static const uint CUSTOM_SEA_LEVEL_MAX_PERCENTAGE = 90;   ///< Maximum percentage a user can specify for custom sea level.

static constexpr uint MAP_HEIGHT_LIMIT_ORIGINAL = 15; ///< Original map height limit.

static const uint MAP_HEIGHT_LIMIT_AUTO_MINIMUM = 30; ///< When map height limit is auto, make this the lowest possible map height limit.
static const uint MAP_HEIGHT_LIMIT_AUTO_CEILING_ROOM = 15; ///< When map height limit is auto, the map height limit will be the highest peak plus this value.

/*
 * [ESTUDO - C++: Typedefs de Função e Padrão Callback]
 * `typedef void GWDoneProc();` define `GWDoneProc` como um apelido para o tipo
 * "função que não recebe argumentos e não retorna nada (`void`)".
 *
 * Mais abaixo, `GenerateWorldSetCallback(GWDoneProc *proc)` recebe um PONTEIRO
 * (`*`) para uma função desse tipo. Isso implementa o padrão **Callback**:
 * você entrega o endereço de uma função para o gerador de mundo e diz:
 * "quando você terminar (ou se o jogador cancelar/abortar), chame esta função!".
 *
 * Exemplo real em `src/tgp.cpp`: o gerador Perlin registra `FreeHeightMap`
 * como `GWAbortProc` para garantir que a memória temporária seja liberada
 * mesmo se o usuário cancelar a geração no meio do caminho.
 */
typedef void GWDoneProc();  ///< Procedure called when the genworld process finishes
typedef void GWAbortProc(); ///< Called when genworld is aborted

/*
 * [ESTUDO - ARQUITETURA: Pipeline de Geração (`GenWorldProgress`)]
 * Este `enum class` lista, em ordem exata, todas as fases exibidas na barra
 * de progresso enquanto o mapa nasce. A macro `DECLARE_ENUM_AS_SEQUENTIAL`
 * (vista na Etapa 2 em `enum_type.hpp`) habilita iterar sobre as fases com `++`.
 */
/** Current stage of world generation process */
enum class GenWorldProgress : uint8_t {
	Init, ///< Initialize/allocate the map, start economy.
	Landscape, ///< Create the landscape.
	Rivers, ///< Create the rivers.
	RoughAndRocks, ///< Make rough and rocky areas.
	Towns, ///< Generate towns.
	LandIndustries, ///< Generate industries.
	WaterIndustries, ///< Generate industries.
	Objects, ///< Generate objects (radio tower, light houses).
	Trees, ///< Generate trees.
	GameInit, ///< Initialize the game.
	RunTileLoop, ///< Runs the tile loop 1280 times to make snow etc.
	GameScript, ///< Runs the game script at most 2500 times, or when ever the script sleeps.
	GameStart, ///< Really prepare to start the game.
	End, ///< End marker.
};
DECLARE_ENUM_AS_SEQUENTIAL(GenWorldProgress)

/* genworld.cpp */
void GenerateWorldSetCallback(GWDoneProc *proc);
void GenerateWorldSetAbortCallback(GWAbortProc *proc);
void GenerateWorld(GenWorldMode mode, uint size_x, uint size_y, bool reset_settings = true);
void AbortGeneratingWorld();
bool IsGeneratingWorldAborted();
void HandleGeneratingWorldAbortion();
void LoadTownData();

/* genworld_gui.cpp */
void SetNewLandscapeType(LandscapeType landscape);
void SetGeneratingWorldProgress(GenWorldProgress cls, uint total);
void IncreaseGeneratingWorldProgress(GenWorldProgress cls);
void PrepareGenerateWorldProgress();
void ShowGenerateWorldProgress();
void StartNewGameWithoutGUI(uint32_t seed);
void ShowCreateScenario();
void StartScenarioEditor();

/*
 * [ESTUDO - C++: Variável Global com `extern`]
 * A palavra-chave `extern` avisa ao compilador: "existe uma variável booleana
 * chamada `_generating_world`, mas ela NÃO está sendo criada aqui — ela vive
 * em algum arquivo `.cpp` (no caso, `genworld.cpp`) e será conectada na etapa
 * de linkagem". Vários subsistemas (como criação de cidades e indústrias)
 * consultam `_generating_world` para saber se devem aplicar regras de criação
 * inicial ou regras normais de partida em andamento.
 */
extern bool _generating_world;

#endif /* GENWORLD_H */
