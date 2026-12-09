/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file screensaver.h Exports a function to turn on and off a screensaver mode. */

#ifndef SCREENSAVER_H
#define SCREENSAVER_H

/* [ESTUDO - CABECALHO MINIMALISTA E OCULTACAO DE INFORMACAO]
 * Este arquivo ilustra o principio de interface minima (fachada): expoe apenas
 * duas funcoes livres para ativar/alternar e encerrar o modo screensaver,
 * sem incluir nenhum outro cabecalho e sem revelar tipos internos.
 * Beneficios arquiteturais em C++:
 * - Reduz o acoplamento e o tempo de compilacao (quem inclui screensaver.h nao
 *   paga o custo de compilar headers de timers, veiculos ou janelas).
 * - Todo o estado (_switch_timer, movement_bias) e funcoes auxiliares ficam
 *   com ligacao interna ("static") em screensaver.cpp, impedindo manipulacao
 *   indevida por outros modulos.
 */

void ExitScreensaverMode();
void ToggleScreensaverMode();

#endif /* SCREENSAVER_H */
