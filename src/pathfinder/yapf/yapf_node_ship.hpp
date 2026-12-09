/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_node_ship.hpp Node tailored for ship pathfinding. */

#ifndef YAPF_NODE_SHIP_HPP
#define YAPF_NODE_SHIP_HPP

#include "nodelist.hpp"
#include "yapf_node.hpp"

/* [ESTUDO - CRTP MINIMALISTA E PARAMETROS DE TEMPLATE NAO-TIPO]
 * O no de busca para navios ilustra a leveza da arquitetura do YAPF:
 * - `CYapfShipNode` herda de `CYapfNodeT<CYapfNodeKeyExitDir, CYapfShipNode>`
 *   (CRTP) sem adicionar campos extras, mantendo o no compacto na memoria cache.
 * - Ao usar `CYapfNodeKeyExitDir` (tile + direcao cardinal de saida) em vez de
 *   `Trackdir`, reduz o espaco de estados em agua aberta comparado aos trens.
 * - `NodeList<CYapfShipNode, 10, 12>` usa parametros de template nao-tipo
 *   (inteiros em tempo de compilacao) para dimensionar as tabelas hash das
 *   listas aberta (2^10 = 1024 buckets) e fechada (2^12 = 4096 buckets).
 */

/** Yapf Node for ships */
struct CYapfShipNode : CYapfNodeT<CYapfNodeKeyExitDir, CYapfShipNode> {
};

typedef NodeList<CYapfShipNode, 10, 12> CShipNodeList;

#endif /* YAPF_NODE_SHIP_HPP */
