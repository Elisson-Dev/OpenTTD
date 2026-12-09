/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_cmd.h Command definitions related to scripts. */

#ifndef SCRIPT_CMD_H
#define SCRIPT_CMD_H

#include "../command_type.h"

/* [ESTUDO - DECLARACAO DE CALLBACKS DE COMANDO POR ALIAS DE FUNCAO]
 * Este cabecalho declara os callbacks executados pelo motor de comandos do
 * OpenTTD quando uma acao disparada por uma IA (`CcAI`) ou por um Game Script
 * (`CcGame`) e concluida. No modelo cliente-servidor deterministico do jogo,
 * comandos nao retornam efeitos imediatamente em rede: eles passam pela fila
 * de comandos e notificam o chamador via callback ao finalizar.
 *
 * Idioma de C/C++ interessante: `CommandCallbackData` e um alias de tipo de
 * funcao (definido em `command_type.h`). Escrever `CommandCallbackData CcAI;`
 * declara uma funcao com aquela assinatura exata sem repetir os parametros,
 * garantindo consistencia de tipos em tempo de compilacao entre declaracao,
 * definicao e tabela de despacho de callbacks.
 */

CommandCallbackData CcAI;
CommandCallbackData CcGame;

#endif /* SCRIPT_CMD_H */
