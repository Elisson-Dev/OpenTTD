/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file geometry_func.hpp Geometry functions. */

#ifndef GEOMETRY_FUNC_HPP
#define GEOMETRY_FUNC_HPP

#include "geometry_type.hpp"

/* [ESTUDO - UTILITARIOS GEOMETRICOS, NODISCARD E OTIMIZACAO BITWISE]
 * Este cabecalho declara operacoes basicas sobre dimensoes (Dimension) e retangulos (Rect),
 * usados em todo o OpenTTD para calcular o tamanho de janelas/widgets e mesclar regioes
 * da tela que precisam ser redesenhadas (dirty rects).
 * - [[nodiscard]] (C++17): avisa o compilador para emitir alerta caso quem chama maxdim()
 *   ignore o valor retornado, evitando erros silenciosos em funcoes puras.
 * - Passagem por referencia constante (const Dimension &, const Rect &): evita copias
 *   desnecessarias das structs e garante que a funcao nao modificara os argumentos.
 * - inline em IsEmptyRect: permite definir a funcao diretamente no .hpp sem violar a
 *   regra de definicao unica (ODR) e facilita que o compilador a incorpore no ponto de chamada.
 * - Truque bitwise em (r.left | r.top | r.right | r.bottom) == 0: faz um OU bit a bit entre
 *   os quatro campos; o resultado so sera zero se todos os bits de todas as coordenadas forem
 *   zero, reduzindo comparacoes e desvios condicionais (branching) na CPU.
 */
[[nodiscard]] Dimension maxdim(const Dimension &d1, const Dimension &d2);

/**
 * Check if a rectangle is empty.
 * @param r Rectangle to check.
 * @return True if and only if the rectangle doesn't define space.
 */
inline bool IsEmptyRect(const Rect &r)
{
	return (r.left | r.top | r.right | r.bottom) == 0;
}

Rect BoundingRect(const Rect &r1, const Rect &r2);

#endif /* GEOMETRY_FUNC_HPP */
