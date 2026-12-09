/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file engine_sl_compat.h Loading for engine chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_ENGINE_H
#define SAVELOAD_COMPAT_ENGINE_H

#include "../saveload.h"

/*
 * [ESTUDO - RESERVA DE BYTES LEGADA E MAPEAMENTO ESTAVEL DE NEWGRF EM ENGINES]
 * Este arquivo preserva o layout binario pre-`TableChunks` de dois chunks distintos de veiculos:
 * 1. `_engine_sl_compat`: estado de simulacao de cada modelo (`Engine`), incluindo curva de
 *    confiabilidade (`reliability_*`, `duration_phase_*`), ofertas exclusivas (`preview_*`) e
 *    disponibilidade por empresa. Note o `SLC_NULL(16, ...)` no final: antigamente reservavam-se
 *    bytes extras "para expansao futura", padrao abandonado com cabecalhos autodescritivos.
 * 2. `_engine_id_mapping_sl_compat`: tabela de indirecao (`grfid`, `internal_id`, `type`,
 *    `substitute_id`) que desacopla o ID interno do pool do identificador do pacote NewGRF,
 *    permitindo combinar multiplos conjuntos de veiculos sem colisao de indices.
 * - Cada `SaveLoadVersion::...` funciona como marco semantico fortemente tipado (`enum class`),
 *   documentando exatamente em qual versao um byte obsoleto deixou de existir no arquivo.
 */
/** Original field order for _engine_desc. */
const SaveLoadCompat _engine_sl_compat[] = {
	SLC_VAR("intro_date"),
	SLC_VAR("age"),
	SLC_VAR("reliability"),
	SLC_VAR("reliability_spd_dec"),
	SLC_VAR("reliability_start"),
	SLC_VAR("reliability_max"),
	SLC_VAR("reliability_final"),
	SLC_VAR("duration_phase_1"),
	SLC_VAR("duration_phase_2"),
	SLC_VAR("duration_phase_3"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::CargoPayments),
	SLC_VAR("flags"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::RobustEnginePreview),
	SLC_VAR("preview_asked"),
	SLC_VAR("preview_company"),
	SLC_VAR("preview_wait"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::CountPaidForCargo),
	SLC_VAR("company_avail"),
	SLC_VAR("company_hidden"),
	SLC_VAR("name"),
	SLC_NULL(16, SaveLoadVersion::VehicleCurrencyStationChanges, SaveLoadVersion::ReorderUnmovableRemoveReserved),
};

/** Original field order for _engine_id_mapping_desc. */
const SaveLoadCompat _engine_id_mapping_sl_compat[] = {
	SLC_VAR("grfid"),
	SLC_VAR("internal_id"),
	SLC_VAR("type"),
	SLC_VAR("substitute_id"),
};

#endif /* SAVELOAD_COMPAT_ENGINE_H */
