/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file linkgraph_base.h Some typedefs for the main game. */

#ifndef LINKGRAPH_BASE_H
#define LINKGRAPH_BASE_H

#include "linkgraph.h"
#include "linkgraphschedule.h"

/* [ESTUDO - ALIASES DE TIPO CONTEXTUAIS E CONST-CORRECTNESS]
 * Este cabecalho define sinonimos curtos (`typedef`) para os nos e arestas do
 * `LinkGraph` usados pela thread principal do jogo (como a GUI de overlay):
 * - Separacao arquitetural: aqui `Node` e `Edge` apontam para os dados base
 *   (`LinkGraph::BaseNode`/`BaseEdge`), enquanto nos jobs assincronos
 *   (`linkgraphjob_base.h`) os mesmos nomes apontam para versoes anotadas
 *   (`NodeAnnotation`/`EdgeAnnotation`) com fluxos e demandas temporarios.
 * - `ConstNode` e `ConstEdge` reforcam const-correctness em leituras (ex.:
 *   renderizacao), impedindo mutacoes acidentais do grafo durante consultas.
 */

typedef LinkGraph::BaseNode Node;
typedef LinkGraph::BaseEdge Edge;

typedef const LinkGraph::BaseNode ConstNode;
typedef const LinkGraph::BaseEdge ConstEdge;


#endif /* LINKGRAPH_BASE_H */
