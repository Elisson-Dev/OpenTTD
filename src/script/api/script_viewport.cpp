/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_viewport.cpp Implementation of ScriptViewport. */

#include "../../stdafx.h"
#include "script_error.hpp"
#include "script_viewport.hpp"
#include "script_game.hpp"
#include "script_map.hpp"
#include "../../viewport_func.h"
#include "../../viewport_cmd.h"

#include "../../safeguards.h"

/* [ESTUDO - CONTROLE DE CAMERA LOCAL VS COMANDOS SINCRONIZADOS EM REDE]
 * Implementa ScriptViewport, mostrando a diferenca arquitetural entre acoes
 * locais de interface (single-player) e comandos replicados em multiplayer.
 * - Acao local direta: ScrollTo chama ScrollMainWindowToTile diretamente, mas
 *   aborta se ScriptGame::IsMultiplayer() for verdadeiro, pois um script no
 *   servidor nao pode mover diretamente a janela grafica de clientes remotos.
 * - Comandos direcionados em rede: ScrollEveryoneTo, ScrollCompanyClientsTo e
 *   ScrollClientTo usam Command<Commands::ScrollViewport>::Do com o alvo
 *   ViewportScrollTarget (Everyone, Company ou Client), garantindo que a
 *   movimentacao da camera trafegue de forma segura pelo protocolo do jogo.
 * - Resolucao e conversao de IDs fortes: valida modo Deity (EnforceDeityMode),
 *   resolve IDs simbolicos (ResolveCompanyID/ResolveClientID) e extrai o valor
 *   inteiro subjacente com .base() ao enviar o comando.
 */
/* static */ void ScriptViewport::ScrollTo(TileIndex tile)
{
	if (ScriptGame::IsMultiplayer()) return;
	if (!ScriptMap::IsValidTile(tile)) return;

	ScrollMainWindowToTile(tile);
}

/* static */ bool ScriptViewport::ScrollEveryoneTo(TileIndex tile)
{
	EnforceDeityMode(false);
	EnforcePrecondition(false, ScriptMap::IsValidTile(tile));

	return ScriptObject::Command<Commands::ScrollViewport>::Do(tile, ViewportScrollTarget::Everyone, 0);
}

/* static */ bool ScriptViewport::ScrollCompanyClientsTo(ScriptCompany::CompanyID company, TileIndex tile)
{
	EnforceDeityMode(false);
	EnforcePrecondition(false, ScriptMap::IsValidTile(tile));

	company = ScriptCompany::ResolveCompanyID(company);
	EnforcePrecondition(false, company != ScriptCompany::COMPANY_INVALID);

	return ScriptObject::Command<Commands::ScrollViewport>::Do(tile, ViewportScrollTarget::Company, ScriptCompany::FromScriptCompanyID(company).base());
}

/* static */ bool ScriptViewport::ScrollClientTo(ScriptClient::ClientID client, TileIndex tile)
{
	EnforcePrecondition(false, ScriptGame::IsMultiplayer());
	EnforceDeityMode(false);
	EnforcePrecondition(false, ScriptMap::IsValidTile(tile));

	client = ScriptClient::ResolveClientID(client);
	EnforcePrecondition(false, client != ScriptClient::CLIENT_INVALID);

	return ScriptObject::Command<Commands::ScrollViewport>::Do(tile, ViewportScrollTarget::Client, client);
}
