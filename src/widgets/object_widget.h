/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file object_widget.h Types related to the object widgets. */

#ifndef WIDGETS_OBJECT_WIDGET_H
#define WIDGETS_OBJECT_WIDGET_H

/* [ESTUDO - CONTRATO DE WIDGETS DE OBJETOS NEWGRF]
 * Este cabecalho define apenas o contrato de identificadores da janela
 * BuildObjectWindow, desacoplando o layout da interface de sua logica.
 * - Enum com tipo subjacente (C++11): `enum BuildObjectWidgets : WidgetID`
 *   fixa o tipo inteiro usado pelo motor de janelas (WidgetID), garantindo
 *   tamanho previsivel e compatibilidade direta com tabelas NWidgetPart.
 * - Header minimalista: nao inclui outros cabecalhos porque serve como lista
 *   pura de constantes consumida pelos arquivos de janela que ja definem
 *   WidgetID (reduzindo acoplamento e tempo de compilacao).
 * - Arquitetura de composicao: BuildObjectWindow combina estes IDs (0..3)
 *   com os do seletor generico PickerWindow (iniciados em 1 << 16), exibindo
 *   grade de miniaturas (matriz), sprite de preview, tamanho e dados NewGRF.
 */

/** Widgets of the #BuildObjectWindow class. */
enum BuildObjectWidgets : WidgetID {
	WID_BO_OBJECT_MATRIX,  ///< The matrix with preview sprites.
	WID_BO_OBJECT_SPRITE,  ///< A preview sprite of the object.
	WID_BO_OBJECT_SIZE,    ///< The size of the selected object.
	WID_BO_INFO,           ///< Other information about the object (from the NewGRF).
};

#endif /* WIDGETS_OBJECT_WIDGET_H */
