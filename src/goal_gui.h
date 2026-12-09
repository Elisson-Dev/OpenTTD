/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file goal_gui.h Goal GUI functions. */

#ifndef GOAL_GUI_H
#define GOAL_GUI_H

#include "company_type.h"
#include "goal_type.h"
#include "strings_type.h"

/* [ESTUDO - FACHADA DE GUI E CABECALHOS LEVES DE TIPOS]
 * Este cabecalho atua como fachada publica da camada de interface de metas:
 * qualquer modulo do jogo (como comandos em goal.cpp ou menus) precisa chamar
 * apenas ShowGoalsList ou ShowGoalQuestion, sem conhecer as classes derivadas
 * de Window nem as definicoes de widgets internas a goal_gui.cpp.
 * Observe tambem a higiene de dependencias: inclui apenas arquivos *_type.h
 * (declaracoes leves de tipos como CompanyID, GoalQuestionButtons e
 * EncodedString), reduzindo acoplamento e tempo de recompilacao em C++.
 */

void ShowGoalsList(CompanyID company);
void ShowGoalQuestion(uint16_t id, GoalQuestionType type, GoalQuestionButtons buttons, const EncodedString &question);

#endif /* GOAL_TYPE_H */
