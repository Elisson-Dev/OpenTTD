/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file dock_cmd.h Command definitions related to docks. */

#ifndef DOCK_CMD_H
#define DOCK_CMD_H

#include "command_type.h"

/* [ESTUDO - DECLARACAO DE CALLBACKS VIA FUNCTION TYPE ALIAS]
 * Este cabeçalho `*_cmd.h` é um ótimo exemplo de declaração enxuta de callbacks de comando
 * no OpenTTD. Em vez de repetir longas listas de parâmetros, `CommandCallback CcBuildDocks;`
 * usa um *alias* de tipo de função para declarar o protótipo da função de retorno.
 * Arquiteturalmente, esses callbacks (`CcBuildDocks` e `CcPlaySound_CONSTRUCTION_WATER`)
 * fazem a ponte entre o núcleo determinístico de comandos (que constrói docas, canais,
 * eclusas e bóias) e a camada cliente/GUI: somente após o comando ser validado e executado,
 * o cliente reproduz o efeito sonoro aquático e limpa a ferramenta de posicionamento.
 */

CommandCallback CcBuildDocks;
CommandCallback CcPlaySound_CONSTRUCTION_WATER;

#endif /* DOCK_CMD_H */
