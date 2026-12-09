/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file settings_func.h Functions related to setting/changing the settings. */

#ifndef SETTINGS_FUNC_H
#define SETTINGS_FUNC_H

#include "company_type.h"
#include "string_type.h"
#include "newgrf_config.h"

/* [ESTUDO - API DE CONFIGURACOES, PERSISTENCIA INI E STRING_VIEW]
 * Este cabecalho centraliza as funcoes de leitura, gravacao e manipulacao de
 * configuracoes (arquivo `openttd.cfg`, presets de NewGRF, janelas e console).
 *
 * Recursos de C++ moderno e boas praticas aqui presentes:
 * - Forward declarations (`struct IniFile;`, `struct WindowDesc;`): evitam incluir
 *   cabecalhos pesados quando apenas referencias ou ponteiros sao usados na assinatura,
 *   reduzindo acoplamento e tempo de compilacao.
 * - `std::string_view` (C++17): visao leve e somente leitura de texto (ponteiro + tamanho),
 *   aceitando literais C ou `std::string` sem alocar memoria no heap.
 * - Sobrecarga de funcoes e argumentos padrao: `IConsoleSetSetting` aceita tanto texto
 *   quanto inteiro (`int32_t`), e parametros como `force_newgame = false` simplificam chamadas.
 */

struct IniFile;
struct WindowDesc;

void IConsoleSetSetting(std::string_view name, std::string_view value, bool force_newgame = false);
void IConsoleSetSetting(std::string_view name, int32_t value);
void IConsoleGetSetting(std::string_view name, bool force_newgame = false);
void IConsoleListSettings(std::string_view prefilter);

void LoadFromConfig(bool minimal = false);
void SaveToConfig();

void IniLoadWindowSettings(IniFile &ini, std::string_view grpname, WindowDesc *desc);
void IniSaveWindowSettings(IniFile &ini, std::string_view grpname, WindowDesc *desc);

StringList GetGRFPresetList();
GRFConfigList LoadGRFPresetFromConfig(std::string_view config_name);
void SaveGRFPresetToConfig(std::string_view config_name, GRFConfigList &config);
void DeleteGRFPresetFromConfig(std::string_view config_name);

void SetDefaultCompanySettings(CompanyID cid);

void SyncCompanySettings();

#endif /* SETTINGS_FUNC_H */
