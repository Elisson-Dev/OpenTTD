/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file error_widget.h Types related to the error widgets. */

#ifndef WIDGETS_ERROR_WIDGET_H
#define WIDGETS_ERROR_WIDGET_H

/* [ESTUDO - CONTRATO MINIMALISTA DE DIALOGOS DE ERRO]
 * Este arquivo define o conjunto mínimo de identificadores da janela
 * `ErrmsgWindow`, usada globalmente no OpenTTD para exibir alertas de falha
 * em ações do jogador (construção bloqueada, fundos insuficientes, etc.).
 *
 * O recurso de C++11 `enum ErrorMessageWidgets : WidgetID` fixa o tipo
 * subjacente como `WidgetID`, assegurando consistência de largura de bits em
 * toda a camada de GUI e permitindo uso direto como índice em vetores/árvores
 * de widgets sem conversões manuais.
 *
 * Note o padrão de separação entre contrato e implementação: apenas 3 widgets
 * (`WID_EM_CAPTION`, `WID_EM_FACE` para o retrato opcional do gerente e
 * `WID_EM_MESSAGE`) são expostos aqui, mantendo o include leve graças ao
 * include guard `#ifndef WIDGETS_ERROR_WIDGET_H`.
 */

/** Widgets of the #ErrmsgWindow class. */
enum ErrorMessageWidgets : WidgetID {
	WID_EM_CAPTION, ///< Caption of the window.
	WID_EM_FACE,    ///< Error title.
	WID_EM_MESSAGE, ///< Error message.
};

#endif /* WIDGETS_ERROR_WIDGET_H */
