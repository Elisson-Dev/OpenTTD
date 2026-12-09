/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_chat_widget.h Types related to the network chat widgets. */

#ifndef WIDGETS_NETWORK_CHAT_WIDGET_H
#define WIDGETS_NETWORK_CHAT_WIDGET_H

/* [ESTUDO - CONTRATO COMPACTO DA BARRA DE CHAT MULTIPLAYER]
 * `NetWorkChatWidgets` define os cinco identificadores da `NetworkChatWindow`,
 * a barra de mensagens em tempo real usada em partidas em rede para enviar
 * texto a todos os jogadores, a uma empresa específica ou a um cliente privado.
 *
 * O `enum ... : WidgetID` mantém a interface enxuta e desacoplada da pilha de
 * rede: `WID_NC_DESTINATION` exibe o alvo da mensagem, `WID_NC_TEXTBOX` integra
 * o componente de edição de texto (`QueryString`) do motor de GUI, e
 * `WID_NC_SENDBUTTON` dispara o envio do pacote de chat, enquanto o cabeçalho
 * leve permite referenciar esses IDs sem carregar toda a implementação de rede.
 */

/** Widgets of the #NetworkChatWindow class. */
enum NetWorkChatWidgets : WidgetID {
	WID_NC_CLOSE,       ///< Close button.
	WID_NC_BACKGROUND,  ///< Background of the window.
	WID_NC_DESTINATION, ///< Destination.
	WID_NC_TEXTBOX,     ///< Textbox.
	WID_NC_SENDBUTTON,  ///< Send button.
};

#endif /* WIDGETS_NETWORK_CHAT_WIDGET_H */
