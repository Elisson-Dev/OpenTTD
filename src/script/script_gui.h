/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_gui.h %Window for configuring the scripts. */

#ifndef SCRIPT_GUI_HPP
#define SCRIPT_GUI_HPP

#include "../company_type.h"
#include "../textfile_type.h"

/* [ESTUDO - FACHADA DE GUI E FORWARD DECLARATION]
 * Este cabecalho expoe a interface publica de abertura das janelas ligadas a
 * IAs e Game Scripts: lista de selecao, configuracoes, leitura de arquivos de
 * texto (README/licenca) e o console de depuracao (`ShowScriptDebugWindow`).
 *
 * Boas praticas de C++ presentes aqui:
 * - Forward declaration (`struct Window;`): como o cabecalho so manipula
 *   ponteiros `Window *`, nao precisa incluir a definicao completa de `Window`,
 *   reduzindo acoplamento entre modulos e acelerando a compilacao.
 * - Parametros com valores padrao (`CompanyID::Invalid()`, `false`), permitindo
 *   chamadas concisas quando o chamador deseja o comportamento padrao.
 * - Separacao de responsabilidades: o cabecalho funciona como fachada (Facade),
 *   ocultando classes concretas de janelas e widgets dentro do arquivo `.cpp`.
 */

struct Window;

void ShowScriptListWindow(CompanyID slot, bool show_all);
Window *ShowScriptDebugWindow(CompanyID show_company = CompanyID::Invalid(), bool new_window = false);
void ShowScriptSettingsWindow(CompanyID slot);
void ShowScriptTextfileWindow(Window *parent, TextfileType file_type, CompanyID slot);
void ShowScriptDebugWindowIfScriptError();
void InitializeScriptGui();

#endif /* SCRIPT_GUI_HPP */
