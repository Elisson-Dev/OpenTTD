/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file industry_sl_compat.h Loading of industry chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_INDUSTRY_H
#define SAVELOAD_COMPAT_INDUSTRY_H

#include "../saveload.h"

/*
 * [ESTUDO - REFATORACAO DE ARRAYS PARALELOS PARA STRUCTS DE CARGA EM INDUSTRIAS]
 * Industrias evoluiram drasticamente desde o TTD original (que suportava apenas 2 cargas
 * produzidas e 3 aceitas). Este arquivo registra tanto as sub-tabelas estruturadas modernas
 * (`_industry_accepts_sl_compat`, `_industry_produced_sl_compat`, `_industry_produced_history_sl_compat`)
 * quanto o layout historico achatado de `_industry_sl_compat`.
 * - Evolucao de schema visivel nas versoes: os `SLC_NULL` em `ExtendIndustryCargoSlots` e
 *   `IndustryCargoReorganise` mostram o crescimento de slots de carga e a reorganizacao de
 *   arrays paralelos (`produced_cargo`, `production_rate`, `accepts_cargo`) em structs coesas.
 * - Note tambem `"last_cargo_accepted_at[0]"` seguido de `"last_cargo_accepted_at"`: ilustra a
 *   migracao de um unico campo escalar para um array completo, preservando leituras antigas.
 * - `"psa"` referencia o `PersistentStorage` usado por scripts NewGRF de industrias customizadas.
 */
const SaveLoadCompat _industry_accepts_sl_compat[] = {
	SLC_VAR("cargo"),
	SLC_VAR("waiting"),
	SLC_VAR("last_accepted"),
};

const SaveLoadCompat _industry_produced_history_sl_compat[] = {
	SLC_VAR("production"),
	SLC_VAR("transported"),
};

const SaveLoadCompat _industry_produced_sl_compat[] = {
	SLC_VAR("cargo"),
	SLC_VAR("waiting"),
	SLC_VAR("rate"),
};

/** Original field order for _industry_desc. */
const SaveLoadCompat _industry_sl_compat[] = {
	SLC_VAR("location.tile"),
	SLC_VAR("location.w"),
	SLC_VAR("location.h"),
	SLC_VAR("town"),
	SLC_VAR("neutral_station"),
	SLC_NULL(2, SaveLoadVersion::MinVersion, SaveLoadVersion::MultipleRoadTypes),
	SLC_VAR("produced_cargo"),
	SLC_VAR("incoming_cargo_waiting"),
	SLC_VAR("produced_cargo_waiting"),
	SLC_VAR("production_rate"),
	SLC_NULL(3, SaveLoadVersion::MinVersion, SaveLoadVersion::MultipleRoadTypes),
	SLC_VAR("accepts_cargo"),
	SLC_VAR("prod_level"),
	SLC_VAR("this_month_production"),
	SLC_VAR("this_month_transported"),
	SLC_NULL(2, SaveLoadVersion::MinVersion, SaveLoadVersion::ExtendIndustryCargoSlots),
	SLC_NULL(16, SaveLoadVersion::ExtendIndustryCargoSlots, SaveLoadVersion::IndustryCargoReorganise),
	SLC_VAR("last_month_production"),
	SLC_VAR("last_month_transported"),
	SLC_VAR("counter"),
	SLC_VAR("type"),
	SLC_VAR("owner"),
	SLC_VAR("random_colour"),
	SLC_VAR("last_prod_year"),
	SLC_VAR("was_cargo_delivered"),
	SLC_VAR("ctlflags"),
	SLC_VAR("founder"),
	SLC_VAR("construction_date"),
	SLC_VAR("construction_type"),
	SLC_VAR("last_cargo_accepted_at[0]"),
	SLC_VAR("last_cargo_accepted_at"),
	SLC_VAR("selected_layout"),
	SLC_VAR("exclusive_supplier"),
	SLC_VAR("exclusive_consumer"),
	SLC_VAR("storage"),
	SLC_VAR("psa"),
	SLC_NULL(1, SaveLoadVersion::NewGRFIndustryRandomTriggers, SaveLoadVersion::StoreMapVariety),
	SLC_VAR("random"),
	SLC_VAR("text"),
	SLC_NULL(32, SaveLoadVersion::VehicleCurrencyStationChanges, SaveLoadVersion::ReorderUnmovableRemoveReserved),
};

/*
 * [ESTUDO - SEPARACAO ENTRE INSTANCIAS NO MAPA E ESTADO DO GERADOR DE INDUSTRIAS]
 * Alem das industrias existentes, o savegame precisa persistir o estado interno do algoritmo
 * que decide quando e qual nova industria fundar ao longo dos anos (`IndustryBuildData`):
 * - `_industry_builder_sl_compat`: guarda a meta global (`wanted_inds`).
 * - `_industrytype_builder_sl_compat`: guarda por tipo de industria os parametros de sorteio
 *   (`probability`, `min_number`, `target_count`, `max_wait`, `wait_count`), garantindo
 *   reprodutibilidade deterministica apos salvar e recarregar a partida.
 */
/** Original field order for _industry_builder_desc. */
const SaveLoadCompat _industry_builder_sl_compat[] = {
	SLC_VAR("wanted_inds"),
};

/** Original field order for _industrytype_builder_desc. */
const SaveLoadCompat _industrytype_builder_sl_compat[] = {
	SLC_VAR("probability"),
	SLC_VAR("min_number"),
	SLC_VAR("target_count"),
	SLC_VAR("max_wait"),
	SLC_VAR("wait_count"),
};

#endif /* SAVELOAD_COMPAT_INDUSTRY_H */
