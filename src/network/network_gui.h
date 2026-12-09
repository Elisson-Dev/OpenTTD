/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_gui.h GUIs related to networking. */

#ifndef NETWORK_GUI_H
#define NETWORK_GUI_H

#include "../timer/timer_game_calendar.h"
#include "../economy_type.h"
#include "../window_type.h"
#include "network_type.h"

/* [ESTUDO - INTERFACE GUI DE REDE E SEMÂNTICA DE MOVIMENTO]
 * Este cabeçalho expõe a fronteira entre a camada de rede e o sistema de janelas (GUI)
 * do OpenTTD, declarando as funções que abrem diálogos de senha, chat, status de conexão,
 * lista de servidores, consentimento de relay TURN e pesquisa de telemetria.
 * - Forward declaration (`class NetworkAuthenticationPasswordRequest;`): evita incluir o
 *   cabeçalho completo quando só precisamos passar um `std::shared_ptr`, reduzindo acoplamento.
 * - Passagem moderna em C++17: `ShowNetworkAskRelay` combina `std::string_view` (leitura
 *   sem cópia) com referências rvalue (`std::string &&`) para transferir propriedade de strings.
 * - Herança em struct: `NetworkCompanyInfo` herda publicamente de `NetworkCompanyStats`
 *   (em `struct`, a herança padrão já é `public`) e usa tipos fortes (`Money`, `Year`).
 * - `enum ... : uint8_t`: fixa o tamanho subjacente do enumerador em 1 byte.
 */

class NetworkAuthenticationPasswordRequest;
void ShowNetworkNeedPassword(std::shared_ptr<NetworkAuthenticationPasswordRequest> request);
void ShowNetworkChatQueryWindow(NetworkChatDestinationType type, int dest);
void ShowJoinStatusWindow();
void ShowNetworkGameWindow();
void ShowClientList();
void ShowNetworkAskRelay(std::string_view server_connection_string, std::string &&relay_connection_string, std::string &&token);
void ShowNetworkAskSurvey();
void ShowSurveyResultTextfileWindow(Window *parent);

/** Company information stored at the client side */
struct NetworkCompanyInfo : NetworkCompanyStats {
	std::string company_name; ///< Company name
	TimerGameCalendar::Year inaugurated_year; ///< What year the company started in
	Money company_value;      ///< The company value
	Money money;              ///< The amount of money the company has
	Money income;             ///< How much did the company earn last year
	uint16_t performance;       ///< What was his performance last month?
	bool use_password;        ///< Is there a password
	std::string clients;      ///< The clients that control this company (Name1, name2, ..)
};

/** Reasons to close the window that opts you in for relaying the network game. */
enum NetworkRelayWindowCloseData : uint8_t {
	NRWCD_UNHANDLED = 0, ///< Relay request is unhandled.
	NRWCD_HANDLED = 1, ///< Relay request is handled, either by user or by timeout.
};

#endif /* NETWORK_GUI_H */
