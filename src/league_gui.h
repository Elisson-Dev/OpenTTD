/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file league_gui.h League table GUI functions. */

#ifndef LEAGUE_GUI_H
#define LEAGUE_GUI_H

#include "league_type.h"

/* [ESTUDO - FACHADA MINIMA DE GUI E BARREIRA DE COMPILACAO]
 * Este cabecalho demonstra o principio de minimo acoplamento (information hiding) aplicado
 * as janelas do OpenTTD: expoe apenas tres funcoes livres de entrada para abrir tabelas de
 * liga (a tabela padrao de desempenho, uma tabela especifica de script ou a primeira disponivel).
 * Conceitos de arquitetura em destaque:
 * 1) Dependencia enxuta: inclui somente `league_type.h` para receber o ID tipado `LeagueTableID`,
 *    sem incluir `window_gui.h`, `league_base.h` ou definicoes de widgets.
 * 2) Encapsulamento total: as classes derivadas de `Window` (`PerformanceLeagueWindow`, etc.)
 *    vivem inteiramente em `league_gui.cpp`, reduzindo recompilacoes quando o layout da UI muda.
 */
void ShowPerformanceLeagueTable();
void ShowScriptLeagueTable(LeagueTableID table);
void ShowFirstLeagueTable();

#endif /* LEAGUE_GUI_H */
