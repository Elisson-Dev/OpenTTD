/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file picker_func.h Functions/types etc. related to non-GUI parts of the Picker system. */

#ifndef PICKER_FUNC_H
#define PICKER_FUNC_H

#include "ini_type.h"

/* [ESTUDO - DESACOPLAMENTO DE INTERFACE (NON-GUI HEADER) E CONST-CORRECTNESS]
 * No OpenTTD, arquivos com sufixo _func.h expoem apenas funcoes livres de alto
 * nivel, mantendo baixo acoplamento de compilacao entre subsistemas.
 * - Fronteira entre configuracao e GUI: este cabecalho permite que o sistema de
 *   leitura/gravacao do openttd.cfg carregue e salve favoritos dos seletores
 *   (Pickers) sem precisar incluir picker_gui.h nem a arvore de widgets.
 * - Const-correctness em referencias: PickerLoadConfig recebe const IniFile &
 *   (prometendo nao modificar a estrutura lida), enquanto PickerSaveConfig recebe
 *   IniFile & mutavel para gravar ou remover grupos de colecoes.
 * - Invalidacao reativa: InvalidateAllPickerWindows notifica janelas abertas
 *   para se atualizarem quando dados subjacentes mudam (ex.: troca de NewGRFs).
 */

void PickerLoadConfig(const IniFile &ini);
void PickerSaveConfig(IniFile &ini);
void InvalidateAllPickerWindows();

#endif /* PICKER_FUNC_H */
