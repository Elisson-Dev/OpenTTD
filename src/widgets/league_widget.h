/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file league_widget.h Types related to the graph widgets. */

#ifndef WIDGETS_LEAGUE_WIDGET_H
#define WIDGETS_LEAGUE_WIDGET_H

/* [ESTUDO - TABELAS DE LIGA NATIVAS VS. CONTROLADAS POR GAME SCRIPT]
 * Este cabeçalho define os contratos de duas janelas de classificação:
 * `PerformanceLeagueWindow` (tabela clássica de desempenho das empresas) e
 * `ScriptLeagueWindow` (tabelas de liga personalizadas criadas por Game Scripts).
 *
 * Note o contraste arquitetural entre os dois `enum : WidgetID`: enquanto a
 * tabela nativa expõe apenas `WID_PLT_BACKGROUND` (pois seu título é fixo e
 * desenhado diretamente pela especificação da janela), a tabela de script
 * declara explicitamente `WID_SLT_CAPTION` para permitir atualização dinâmica
 * do título fornecido pelo script em tempo de execução, mantendo o corpo da
 * tabela renderizado por desenho customizado em `WID_SLT_BACKGROUND`.
 */

/** Widget of the #PerformanceLeagueWindow class. */
enum PerformanceLeagueWidgets : WidgetID {
	WID_PLT_BACKGROUND, ///< Background of the window.
};

/** Widget of the #ScriptLeagueWindow class. */
enum ScriptLeagueWidgets : WidgetID {
	WID_SLT_CAPTION,    ///< Caption of the window.
	WID_SLT_BACKGROUND, ///< Background of the window.
};

#endif /* WIDGETS_LEAGUE_WIDGET_H */
