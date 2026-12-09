/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file slider_func.h Functions related to the horizontal slider widget. */

#ifndef SLIDER_TYPE_H
#define SLIDER_TYPE_H

#include "core/geometry_type.hpp"
#include "gfx_type.h"

/* [ESTUDO - ALIAS DE FUNCAO, STD::OPTIONAL E SOBRECARGA INLINE ADAPTADORA]
 * Este cabecalho declara a interface publica do controle deslizante (slider) horizontal.
 *
 * Recursos de C++ moderno em destaque:
 * - `using SliderMarkFunc = std::optional<std::string>(int, int, int);`: alias de tipo
 *   de funcao (mais legivel que `typedef` em C) usado como ponteiro de callback para
 *   formatar rotulos opcionais nas marcas da escala.
 * - Argumentos padrao (`soft_min = INT_MIN`, `soft_max = INT_MAX`): permitem restringir
 *   visualmente faixas recomendadas sem obrigar todos os chamadores a informa-las.
 * - Sobrecarga `inline` para `uint8_t &value`: adapta variaveis de 8 bits delegando toda
 *   a matematica para a versao `int &`, evitando duplicacao de logica e sem custo extra.
 */

using SliderMarkFunc = std::optional<std::string>(int nmarks, int mark, int value);
void DrawSliderWidget(Rect r, Colours wedge_colour, Colours handle_colour, TextColour text_colour, int min_value, int max_value, int nmarks, int value, SliderMarkFunc *mark_func, int soft_min = INT_MIN, int soft_max = INT_MAX);
bool ClickSliderWidget(Rect r, Point pt, int min_value, int max_value, int nmarks, int &value);

inline bool ClickSliderWidget(Rect r, Point pt, int min_value, int max_value, int nmarks, uint8_t &value)
{
	int tmp_value = value;
	if (!ClickSliderWidget(r, pt, min_value, max_value, nmarks, tmp_value)) return false;
	value = tmp_value;
	return true;
}

#endif /* SLIDER_TYPE_H */
