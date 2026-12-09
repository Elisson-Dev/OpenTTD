/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file economy_sl_compat.h Loading for economy chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_ECONOMY_H
#define SAVELOAD_COMPAT_ECONOMY_H

#include "../saveload.h"

/*
 * [ESTUDO - MIGRACAO DE LARGURA DE TIPOS (32 -> 64 BITS) E DESIGN DIRIGIDO A TABELAS]
 * Este header separa a compatibilidade de dois chunks economicos: o estado macroeconomico global
 * (`_economy_sl_compat`, com inflacao, juros e emprestimos) e o acumulador de pagamentos por
 * viagem (`_cargopayment_sl_compat`, com lucros de rota e valores visuais de transferencia).
 * - Evolucao de largura binaria em camadas: observe os dois primeiros `SLC_NULL` em
 *   `_economy_sl_compat` — 4 bytes de `MinVersion` ate `UnifyCurrency` e 8 bytes de
 *   `UnifyCurrency` ate `ReorderUnmovableRemoveReserved`. Isso retrata um campo monetario que
 *   cresceu de 32 para 64 bits ao unificar moedas e depois foi removido do formato!
 * - Table-Driven Design (projeto orientado a tabelas): em vez de cadeias longas de `if/else`
 *   por versao, intervalos declarativos em `SaveLoadCompat` descrevem todo o historico do
 *   formato binario com leitura limpa, auditavel e custo zero em tempo de execucao moderno.
 */
/** Original field order for _economy_desc. */
const SaveLoadCompat _economy_sl_compat[] = {
	SLC_NULL(4, SaveLoadVersion::MinVersion, SaveLoadVersion::UnifyCurrency),
	SLC_NULL(8, SaveLoadVersion::UnifyCurrency, SaveLoadVersion::ReorderUnmovableRemoveReserved),
	SLC_VAR("old_max_loan_unround"),
	SLC_VAR("old_max_loan_unround_fract"),
	SLC_VAR("inflation_prices"),
	SLC_VAR("inflation_payment"),
	SLC_VAR("fluct"),
	SLC_VAR("interest_rate"),
	SLC_VAR("infl_amount"),
	SLC_VAR("infl_amount_pr"),
	SLC_VAR("industry_daily_change_counter"),
};

/** Original field order for _cargopayment_desc. */
const SaveLoadCompat _cargopayment_sl_compat[] = {
	SLC_VAR("front"),
	SLC_VAR("route_profit"),
	SLC_VAR("visual_profit"),
	SLC_VAR("visual_transfer"),
};

#endif /* SAVELOAD_COMPAT_ECONOMY_H */
