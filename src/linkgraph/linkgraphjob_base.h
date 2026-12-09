/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file linkgraphjob_base.h Some typedefs for component handlers. */

/* [ESTUDO - ALIASES DE TIPOS ANINHADOS NO CARGODIST]
 * Este cabeçalho auxiliar define apelidos curtos (`Node` e `Edge`) para tipos
 * aninhados (nested types) de `LinkGraphJob`, usados pelos diversos handlers
 * do pipeline de distribuição de carga (CargoDist).
 * - `typedef LinkGraphJob::NodeAnnotation Node;`: sintaxe clássica de C/C++
 *   para alias de tipo (equivalente ao moderno `using Node = ...;` do C++11).
 * - Arquitetura: separa o grafo persistente (`LinkGraph`) dos dados de trabalho
 *   temporários (`NodeAnnotation` e `EdgeAnnotation`), que existem apenas durante
 *   a execução assíncrona de um `LinkGraphJob` em thread dedicada.
 * - Evita prefixos verbosos nos algoritmos de fluxo (MCF, DemandHandler, FlowMapper)
 *   sem poluir cabeçalhos públicos que não precisam dessas abreviações.
 */

#ifndef LINKGRAPHJOB_BASE_H
#define LINKGRAPHJOB_BASE_H

#include "linkgraph.h"
#include "linkgraphjob.h"
#include "linkgraphschedule.h"

typedef LinkGraphJob::NodeAnnotation Node;
typedef LinkGraphJob::EdgeAnnotation Edge;

#endif /* LINKGRAPHJOB_BASE_H */
