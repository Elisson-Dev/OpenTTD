/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file terraform_gui.h GUI stuff related to terraforming. */

#ifndef TERRAFORM_GUI_H
#define TERRAFORM_GUI_H

#include "window_type.h"

/* [ESTUDO - FACHADA DE HEADER MINIMALISTA PARA BARRAS DE GUI]
 * Este cabecalho atua como fachada leve para abrir as barras de terraformacao,
 * incluindo apenas window_type.h (declaracoes antecipadas) em vez do pesado
 * window_gui.h, o que reduz drasticamente dependencias de compilacao.
 * ShowTerraformToolbar aceita um parametro padrao (Window *link = nullptr) que
 * permite vincular a barra de terraformacao a outra janela de construcao (como
 * ferrovias ou estradas), enquanto ShowEditorTerraformToolbar expoe a variante
 * especifica do Editor de Cenarios.
 */
Window *ShowTerraformToolbar(Window *link = nullptr);
Window *ShowEditorTerraformToolbar();

#endif /* TERRAFORM_GUI_H */
