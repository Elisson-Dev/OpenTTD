/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file statusbar_widget.h Types related to the statusbar widgets. */

#ifndef WIDGETS_STATUSBAR_WIDGET_H
#define WIDGETS_STATUSBAR_WIDGET_H

/* [ESTUDO - BARRA DE STATUS PERSISTENTE EM TRES REGIOES]
 * Define o contrato enxuto da StatusBarWindow, a janela sempre visivel na
 * borda inferior da tela que resume o estado global da partida.
 * - Particionamento em tres slots (`WidgetID`): separa informacoes de alta
 *   frequencia de atualizacao em regioes independentes — data a esquerda
 *   (`WID_S_LEFT`), painel central multiplexado (`WID_S_MIDDLE`) e saldo
 *   bancario a direita (`WID_S_RIGHT`).
 * - Redesenho seletivo (invalidation): ter IDs distintos permite invalidar e
 *   repintar apenas o trecho alterado (ex.: saldo ao cobrar manutencao ou
 *   ticker de noticias no centro) sem redesenhar toda a barra.
 */

/** Widgets of the #StatusBarWindow class. */
enum StatusbarWidgets : WidgetID {
	WID_S_LEFT,   ///< Left part of the statusbar; date is shown there.
	WID_S_MIDDLE, ///< Middle part; current news or company name or *** SAVING *** or *** PAUSED ***.
	WID_S_RIGHT,  ///< Right part; bank balance.
};

#endif /* WIDGETS_STATUSBAR_WIDGET_H */
