/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file yapf_cache.h Entry point for OpenTTD to YAPF's cache. */

#ifndef YAPF_CACHE_H
#define YAPF_CACHE_H

#include "../../tile_type.h"
#include "../../track_type.h"

/* [ESTUDO - DESACOPLAMENTO E INVALIDACAO DE CACHE POR FACHADA]
 * Este cabecalho minimalista funciona como uma fronteira (header firewall)
 * entre o nucleo do jogo e o subsistema interno de cache do YAPF.
 * - Qualquer modulo que altera trilhos ou sinais (construcao, demolicao)
 *   inclui apenas este `.h` leve e chama `YapfNotifyTrackLayoutChange()`,
 *   sem depender dos templates pesados de `yapf_costcache.hpp`.
 * - Esse padrao reduz dependencias transitivas de compilacao e isola a
 *   estrategia interna de invalidacao de segmentos em cache (contador global)
 *   dos chamadores externos.
 */

/**
 * Use this function to notify YAPF that track layout (or signal configuration) has change.
 * @param tile  the tile that is changed
 * @param track what piece of track is changed
 */
void YapfNotifyTrackLayoutChange(TileIndex tile, Track track);

#endif /* YAPF_CACHE_H */
