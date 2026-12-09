/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file null_s.cpp The sound driver that doesn't produce sound. */

#include "../stdafx.h"
#include "null_s.h"

#include "../safeguards.h"

/* [ESTUDO - PADRAO NULL OBJECT E REGISTRO ESTATICO DE FABRICA]
 * Papel arquitetural: registra o driver de som nulo ("null"), usado em
 * servidores dedicados, ambientes sem placa de audio ou quando o usuario
 * desativa o som, eliminando verificacoes de ponteiro nulo no resto do motor.
 * - Registro automatico na inicializacao: declarar `static FSoundDriver_Null`
 *   executa o construtor da classe base `DriverFactoryBase` antes de `main()`,
 *   inserindo esta fabrica na lista global de drivers disponiveis.
 * - Ligacao interna (`static`): restringe a visibilidade do simbolo a esta
 *   unidade de traducao, evitando conflitos de nomes no linker.
 * - Convencao do projeto: `stdafx.h` (cabecalho pre-compilado) vem primeiro e
 *   `safeguards.h` vem por ultimo para bloquear funcoes inseguras da libc.
 */

/** The factory for the null sound driver. */
static FSoundDriver_Null iFSoundDriver_Null;
