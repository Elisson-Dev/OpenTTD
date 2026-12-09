/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file null_m.cpp The music playback that is silent. */

#include "../stdafx.h"
#include "null_m.h"

#include "../safeguards.h"

/* [ESTUDO - PADRAO NULL OBJECT E FABRICA AUTO-REGISTRADA]
 * Este arquivo implementa o driver de musica silencioso ("null"), combinando dois
 * padroes classicos de arquitetura de software muito usados no OpenTTD:
 *
 * - Null Object: fornece uma implementacao valida da interface MusicDriver cujos
 *   metodos nao executam nenhuma acao (no-op). Assim, servidores dedicados, testes
 *   automatizados e maquinas sem audio operam sem ramificacoes "if (driver != nullptr)"
 *   espalhadas pelo nucleo do jogo.
 * - Self-Registering Factory (Fabrica Auto-Registrada): a declaracao static cria
 *   um objeto de ligacao interna cuja construcao ocorre na inicializacao estatica
 *   (antes de main()), registrando o driver automaticamente na lista global de
 *   drivers disponiveis.
 */

/** The factory for the music player that does nothing. */
static FMusicDriver_Null iFMusicDriver_Null;
