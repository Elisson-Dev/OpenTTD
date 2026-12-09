/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_canal.h Handling of NewGRF canals. */

#ifndef NEWGRF_CANAL_H
#define NEWGRF_CANAL_H

#include "newgrf.h"
#include "newgrf_callbacks.h"
#include "tile_type.h"

/* [ESTUDO - INTERFACE DE CANAIS NEWGRF E ARRAY INDEXADO POR ENUM]
 * Este header declara a tabela global e as funcoes publicas para consultar sprites customizados
 * de recursos hidricos (canais, rios, eclusas e diques) definidos por pacotes NewGRF.
 *
 * Conceitos de C++ e arquitetura em destaque:
 * 1. Inicializacao padrao de membros (default member initializers, C++11+): na struct
 *    WaterFeature, ponteiros sao inicializados como nullptr e bitsets com {}, evitando lixo de
 *    memoria e simplificando a construcao padrao.
 * 2. EnumIndexArray<WaterFeature, CanalFeature, CanalFeature::End>: container tipado que
 *    substitui arrays C brutos e so aceita chaves do enum CanalFeature, prevenindo erros de
 *    indice fora dos limites ou conversoes implicitas de inteiros.
 * 3. Declaracao extern de _water_feature separa a interface (.h) da definicao unica (.cpp),
 *    mantendo a ODR (One Definition Rule).
 */

/** Information about a water feature. */
struct WaterFeature {
	const SpriteGroup *group = nullptr; ///< Sprite group to start resolving.
	const GRFFile *grffile = nullptr; ///< NewGRF where 'group' belongs to.
	CanalCallbackMasks callback_mask{}; ///< Bitmask of canal callbacks that have to be called.
	CanalFeatureFlags flags{}; ///< Flags controlling display.
};


/** Table of canal 'feature' sprite groups */
extern EnumIndexArray<WaterFeature, CanalFeature, CanalFeature::End> _water_feature;


SpriteID GetCanalSprite(CanalFeature feature, TileIndex tile);

uint GetCanalSpriteOffset(CanalFeature feature, TileIndex tile, uint cur_offset);

#endif /* NEWGRF_CANAL_H */
