/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file engine_widget.h Types related to the engine widgets. */

#ifndef WIDGETS_ENGINE_WIDGET_H
#define WIDGETS_ENGINE_WIDGET_H

/* [ESTUDO - CONTRATO DE WIDGETS DA JANELA DE PREVIEW DE VEICULOS]
 * Este cabeçalho define exclusivamente os identificadores (IDs) dos widgets da
 * janela `EnginePreviewWindow`, responsável por apresentar ofertas exclusivas
 * de novos veículos (motores/modelos) para testes antecipados por uma empresa.
 *
 * Em C++11+, `enum EnginePreviewWidgets : WidgetID` declara uma enumeração
 * tradicional (unscoped) com tipo inteiro subjacente explícito (`WidgetID`).
 * Isso garante tamanho previsível na memória e compatibilidade direta com os
 * índices inteiros usados pela árvore de widgets (`NWidgetCore`) e pelos
 * callbacks de clique (`OnClick`) e dropdown (`OnDropdownSelect`).
 *
 * Arquiteturalmente, isolar os IDs em `src/widgets/` desacopla o contrato da
 * interface da implementação em `engine_gui.cpp`, reduzindo dependências de
 * compilação quando outros módulos precisam invalidar ou consultar a janela.
 */

/** Widgets of the #EnginePreviewWindow class. */
enum EnginePreviewWidgets : WidgetID {
	WID_EP_CAPTION, ///< The caption for the question.
	WID_EP_QUESTION, ///< The container for the question.
	WID_EP_NO,       ///< No button.
	WID_EP_YES,      ///< Yes button.
	WID_EP_PREV, ///< Previous button.
	WID_EP_LIST, ///< Dropdown menu to jump to entries.
	WID_EP_NEXT, ///< Next button.
};

#endif /* WIDGETS_ENGINE_WIDGET_H */
