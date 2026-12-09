/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file console_internal.h Internally used functions for the console. */

/*
 * [ESTUDO - ARQUITETURA: Interpretador de Comandos, Hooks de Permissão e Aliases]
 * Este arquivo mostra como construir um pequeno **interpretador de terminal**
 * limpo e extensível em C++ moderno:
 * 1. **Assinatura Moderna de Comando (`IConsoleCmdProc`)**: em vez do antigo
 *    `(int argc, char *argv[])` do C, cada comando recebe
 *    `std::span<std::string_view> argv` — tamanho + fatias de texto sem cópia!
 * 2. **Hook de Autorização (`IConsoleHook`)**: antes de rodar qualquer comando,
 *    um hook opcional decide se ele deve ser permitido (`Allow`), bloqueado com
 *    erro (`Disallow`) ou ocultado da ajuda (`Hide` — ex: comandos exclusivos de
 *    servidor quando o jogador está em singleplayer);
 * 3. **Sistema de Aliases (`IConsoleAlias`)**: macros de linha de comando com
 *    substituição de parâmetros (`%A`..`%Z`) e encadeamento com `;`.
 */

#ifndef CONSOLE_INTERNAL_H
#define CONSOLE_INTERNAL_H

#include "gfx_type.h"

static const uint ICON_CMDLN_SIZE     = 1024; ///< maximum length of a typed in command

/** Return values of console hooks (#IConsoleHook). */
enum class ConsoleHookResult : uint8_t {
	Allow, ///< Allow command execution.
	Disallow, ///< Disallow command execution.
	Hide, ///< Hide the existence of the command.
};

/**
 * Entrypoint of a console command.
 * @param argv The arguments to the command.
 * @return \c true iff the command is handled correctly, i.e. \c false to show a help message.
 */
using IConsoleCmdProc = bool(std::span<std::string_view> argv);

/**
 * Checks whether the command may be executed.
 * @param echo Whether to print an error message or not.
 * @return Whether to allow the command or not.
 */
using IConsoleHook = ConsoleHookResult(bool echo);

/**
 * --Commands--
 * Commands are commands, or functions. They get executed once and any
 * effect they produce are carried out. The arguments to the commands
 * are given to them, each input word separated by a double-quote (") is an argument
 * If you want to handle multiple words as one, enclose them in double-quotes
 * eg. 'say "hello everybody"'
 */
struct IConsoleCmd {
	IConsoleCmd(const std::string &name, IConsoleCmdProc *proc, IConsoleHook *hook) : name(name), proc(proc), hook(hook) {}

	std::string name;         ///< name of command
	IConsoleCmdProc *proc;    ///< process executed when command is typed
	IConsoleHook *hook;       ///< any special trigger action that needs executing
};

/**
 * --Aliases--
 * Aliases are like shortcuts for complex functions, variable assignments,
 * etc. You can use a simple alias to rename a longer command (eg 'set' for
 * 'setting' for example), or concatenate more commands into one
 * (eg. 'ng' for 'load %A; unpause; debug_level 5'). Aliases can parse the arguments
 * given to them in the command line.
 * - "%A - %Z" substitute arguments 1 t/m 26
 * - "%+" lists all parameters keeping them separated
 * - "%!" also lists all parameters but presenting them to the aliased command as one argument
 * - ";" allows for combining commands (see example 'ng')
 */
struct IConsoleAlias {
	IConsoleAlias(const std::string &name, std::string_view cmdline) : name(name), cmdline(cmdline) {}

	std::string name;           ///< name of the alias
	std::string cmdline;        ///< command(s) that is/are being aliased
};

/*
 * [ESTUDO - C++ PADRÃO DE REGISTRO: `std::map` Ordenado e Construct-on-First-Use]
 * `IConsole` centraliza os registros de comandos (`CommandList`) e aliases
 * (`AliasList`) usando `std::map<std::string, ...>` — que mantém todas as chaves
 * em **ordem alfabética** automaticamente (perfeito para o comando `help` e
 * autocompletar com Tab!).
 *
 * Por que `Commands()` e `Aliases()` são FUNÇÕES estáticas que retornam
 * referências (`CommandList &`) em vez de variáveis globais diretas?
 * É o idioma **Construct-on-First-Use**: garante que o `std::map` já esteja
 * construído na primeira chamada, evitando o famoso *Static Initialization Order
 * Fiasco* (quando variáveis globais em arquivos `.cpp` diferentes são inicializadas
 * em ordem imprevisível antes de `main()`!).
 */
struct IConsole
{
	typedef std::map<std::string, IConsoleCmd> CommandList;
	typedef std::map<std::string, IConsoleAlias> AliasList;

	/* console parser */
	static CommandList &Commands();
	static AliasList &Aliases();

	/* Commands */
	static void CmdRegister(const std::string &name, IConsoleCmdProc *proc, IConsoleHook *hook = nullptr);
	static IConsoleCmd *CmdGet(const std::string &name);
	static void AliasRegister(const std::string &name, std::string_view cmd);
	static IConsoleAlias *AliasGet(const std::string &name);
};

/* console functions */
void IConsoleClearBuffer();

/* console std lib (register ingame commands/aliases) */
void IConsoleStdLibRegister();

void IConsoleGUIInit();
void IConsoleGUIFree();
void IConsoleGUIPrint(ExtendedTextColour colour_code, const std::string &string);

#endif /* CONSOLE_INTERNAL_H */
