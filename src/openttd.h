/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file openttd.h Some generic types. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Este cabeçalho (.h) declara os tipos globais de alto nível do jogo:
 * - Em qual modo o jogo está (`GameMode`: menu, jogando, editor...)
 * - Para qual modo o jogo vai transitar (`SwitchMode`)
 * - Modos de pausa (`PauseMode`) e opções de visualização (`DisplayOption`)
 * - Assinaturas das funções principais do ciclo de vida (`openttd_main`, `StateGameLoop`, etc.).
 *
 * [ESTUDO - INCLUDE GUARDS (#ifndef / #define / #endif)]
 * Em C++, um arquivo `.h` pode ser incluído por vários outros arquivos ao mesmo tempo.
 * Essas três diretivas garantem que o compilador processe este conteúdo apenas UMA vez
 * por unidade de compilação, evitando erros de "redefinição de tipo".
 */
#ifndef OPENTTD_H
#define OPENTTD_H

#include <atomic>
#include <chrono>
#include "core/enum_type.hpp"

/*
 * [ESTUDO - enum class COM TIPO SUBJACENTE]
 * `enum class` cria uma enumeração com escopo seguro (você escreve `GameMode::Menu`, não apenas `Menu`).
 * `: uint8_t` define que cada valor ocupará exatamente 1 byte (inteiro sem sinal de 8 bits: 0 a 255),
 * economizando memória em vez do padrão `int` (4 bytes).
 */
/** Mode which defines the state of the game. */
enum class GameMode : uint8_t {
	Menu, ///< In the main menu.
	Normal, ///< Playing a game.
	Editor, ///< In the scenario editor.
	Bootstrap, ///< In the content bootstrap process.
};

/*
 * [ESTUDO - MÁQUINA DE ESTADOS DIFERIDA]
 * Em vez de trocar de tela/mapa no meio de um clique de botão (o que poderia destruir
 * objetos ainda em uso na pilha de chamadas), o OpenTTD grava a intenção em `_switch_mode`
 * usando `SwitchMode`. No início do próximo ciclo do `GameLoop()`, a transição acontece com segurança.
 */
/** Mode which defines what mode we're switching to. */
enum class SwitchMode : uint8_t {
	None, ///< Not switching game mode.
	NewGame, ///< New Game --> 'Random game'.
	RestartGame, ///< Restart --> 'Random game' with current settings.
	ReloadGame, ///< Reload the savegame / scenario / heightmap you started the game with.
	Editor, ///< Switch to scenario editor.
	LoadGame, ///< Load game, Play Scenario.
	Menu, ///< Switch to game intro menu.
	SaveGame, ///< Save game.
	SaveHeightmap, ///< Save heightmap.
	GenerateRandomLand, ///< Generate random land within scenario editor.
	LoadScenario, ///< Load scenario from scenario editor.
	StartHeightmap, ///< Load a heightmap and start a new game from it.
	LoadHeightmap, ///< Load heightmap from scenario editor.
	RestartHeightmap, ///< Load a heightmap and start a new game from it with current settings.
	JoinGame, ///< Join a network game.
};

/*
 * [ESTUDO - ENUMERAÇÃO PARA BITSET (FLAGS)]
 * Cada item tem um número de bit explícito (0, 1, 2, 3, 5, 6, 7). Note que o bit 4 não é usado
 * (mantido vago por compatibilidade com saves antigos).
 */
/** Display Options */
enum class DisplayOption : uint8_t {
	ShowTownNames = 0, ///< Display town names.
	ShowStationNames = 1, ///< Display station names.
	ShowSigns = 2, ///< Display signs.
	FullAnimation = 3, ///< Perform palette animation.
	FullDetail = 5, ///< Also draw details of track and roads.
	ShowWaypointNames = 6, ///< Display waypoint names.
	ShowCompetitorSigns = 7, ///< Display signs, station names and waypoint names of opponent companies. Buoys and oilrig-stations are always shown, even if this option is turned off.
};

/*
 * [ESTUDO - ALIAS DE TIPO (using) E BITSET]
 * `using Nome = Tipo;` cria um apelido mais legível para um tipo complexo.
 * `EnumBitSet<DisplayOption, uint8_t>` guarda até 8 opções liga/desliga dentro de um único byte (`uint8_t`),
 * onde cada bit representa um `DisplayOption`. Muito comum em jogos para economizar memória.
 */
/** Bitset of \c DisplayOption elements. */
using DisplayOptions = EnumBitSet<DisplayOption, uint8_t>;

/*
 * [ESTUDO - struct E TIPOS MODERNOS DA BIBLIOTECA PADRÃO]
 * `struct` agrupa variáveis relacionadas em um único tipo composto (em C++, a única diferença
 * padrão entre `struct` e `class` é que na `struct` os membros são `public` por padrão).
 * - `std::chrono::steady_clock::time_point`: marcador de tempo monotônico (nunca anda para trás se o relógio do SO mudar).
 * - `std::string`: texto dinâmico gerenciado automaticamente.
 * - `std::optional<size_t>`: pode guardar um valor `size_t` (inteiro sem sinal para tamanhos) OU "nenhum valor" (`std::nullopt`).
 */
struct GameSessionStats {
	std::chrono::steady_clock::time_point start_time; ///< Time when the current game was started.
	std::string savegame_id; ///< Unique ID of the savegame.
	std::optional<size_t> savegame_size; ///< Size of the last saved savegame in bytes, or std::nullopt if not saved yet.
};

/*
 * [ESTUDO - PALAVRA-CHAVE extern E std::atomic]
 * - `extern`: avisa o compilador que essa variável global EXISTE e está definida em algum arquivo `.cpp`
 *   (não cria uma nova cópia aqui). No OpenTTD, a convenção é prefixar globais com `_` (ex: `_game_mode`).
 * - `std::atomic<bool>`: um booleano seguro para acesso simultâneo por múltiplas threads (ex: thread de vídeo
 *   e thread do jogo lendo/escrevendo `_exit_game` sem corromper dados).
 */
extern GameMode _game_mode;
extern SwitchMode _switch_mode;
extern GameSessionStats _game_session_stats;
extern std::atomic<bool> _exit_game;
extern bool _save_config;

/*
 * [ESTUDO - MÚLTIPLOS MOTIVOS DE PAUSA SIMULTÂNEOS]
 * O jogo pode estar pausado por mais de um motivo ao mesmo tempo (ex: jogador pausou + salvamento em andamento).
 * Por isso usamos um `EnumBitSet`: o jogo só volta a rodar quando TODOS os bits de pausa forem desligados.
 */
/** Modes of pausing we've got */
enum class PauseMode : uint8_t {
	Normal             = 0, ///< A game normally paused
	SaveLoad           = 1, ///< A game paused for saving/loading
	Join               = 2, ///< A game paused for 'pause_on_join'
	Error              = 3, ///< A game paused because a (critical) error
	ActiveClients      = 4, ///< A game paused for 'min_active_clients'
	GameScript         = 5, ///< A game paused by a game script
	LinkGraph          = 6, ///< A game paused due to the link graph schedule lagging
	CommandDuringPause = 7, ///< A game paused, and a command executed during the pause; resets on autosave
};

/** Bitset of \c PauseMode elements. */
using PauseModes = EnumBitSet<PauseMode, uint8_t>;

/** The current pause mode */
extern PauseModes _pause_mode;

/*
 * [ESTUDO - DECLARAÇÕES (PROTÓTIPOS) DE FUNÇÕES]
 * Em C++, arquivos `.h` declaram a assinatura das funções (nome, parâmetros e retorno)
 * para que outros `.cpp` possam chamá-las. A implementação fica no `.cpp` correspondente.
 * - `std::span<std::string_view>`: uma "fatia" (ponteiro + tamanho) de uma sequência contígua em memória
 *   (aceita `std::vector`, `std::array`, etc., sem copiar elementos).
 * - `struct NewGRFScanCallback *callback = nullptr`: declaração antecipada (forward declaration) + ponteiro
 *   com valor padrão (`= nullptr`), permitindo chamar `RequestNewGRFScan()` sem passar argumento.
 * - `const std::string &url`: referência constante — evita copiar a string inteira e impede a função de modificá-la.
 */
void AskExitGame();
void AskExitToGameMenu();

int openttd_main(std::span<std::string_view> arguments);
void StateGameLoop();
void HandleExitGameRequest();

void SwitchToMode(SwitchMode new_mode);

bool RequestNewGRFScan(struct NewGRFScanCallback *callback = nullptr);
void GenerateSavegameId();

void OpenBrowser(const std::string &url);
void ChangeAutosaveFrequency(bool reset);

#endif /* OPENTTD_H */
