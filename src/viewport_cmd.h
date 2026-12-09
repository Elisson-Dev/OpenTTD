/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file viewport_cmd.h Command definitions related to viewports. */

#ifndef VIEWPORT_CMD_H
#define VIEWPORT_CMD_H

#include "command_type.h"
#include "viewport_type.h"

/* [ESTUDO - DECLARACAO DE COMANDO DE CAMERA E COMMAND TRAITS]
 * Define a interface do comando deterministico CmdScrollViewport, usado para mover a camera
 * de um jogador para um tile ou alvo especifico (ViewportScrollTarget) de forma sincronizada.
 * - Padrao Command + Traits em tempo de compilacao: a macro DEF_CMD_TRAIT associa o identificador
 *   Commands::ScrollViewport a sua funcao executora, permissoes e categoria em tabelas geradas
 *   por templates, centralizando validacao, despacho em rede e logs de replay.
 * - Permissoes (CommandFlag::Deity): restringe este comando ao modo "Deity" (usado por Game Scripts
 *   no servidor para guiar a camera do jogador em tutoriais ou eventos), impedindo abuso por
 *   clientes comuns em partidas multiplayer.
 * - Retorno CommandCost: encapsula tanto o custo monetario quanto eventual erro de validacao,
 *   seguindo a arquitetura uniforme de todos os comandos do OpenTTD.
 */

CommandCost CmdScrollViewport(DoCommandFlags flags, TileIndex tile, ViewportScrollTarget target, uint32_t ref);

DEF_CMD_TRAIT(Commands::ScrollViewport, CmdScrollViewport, CommandFlag::Deity, CommandType::OtherManagement)

#endif /* VIEWPORT_CMD_H */
