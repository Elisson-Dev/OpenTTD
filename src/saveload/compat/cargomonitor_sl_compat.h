/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cargomonitor_sl_compat.h Loading for cargomonitor chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_CARGOMONITOR_H
#define SAVELOAD_COMPAT_CARGOMONITOR_H

#include "../saveload.h"

/* [ESTUDO - COMPATIBILIDADE POSICIONAL PARA PARES CHAVE-VALOR (CARGO MONITOR)]
 * Os monitores de carga usados por GameScripts persistem entradas chave-valor
 * (`number` identifica o monitor/indústria/cidade e `amount` acumula o volume).
 * - Em savegames anteriores aos `TableChunks`, cada par era serializado em ordem
 *   fixa sem metadados de coluna; `_cargomonitor_pair_sl_compat` registra essa
 *   sequência (`"number"`, `"amount"`) via `SLC_VAR` para uso por `SlCompatTableHeader`.
 * - Esse padrão de tabela estática `const SaveLoadCompat[]` desacopla a leitura
 *   de formatos históricos do layout moderno, permitindo reordenar ou acrescentar
 *   campos no futuro sem quebrar savegames existentes.
 */

/** Original field order for _cargomonitor_pair_desc. */
const SaveLoadCompat _cargomonitor_pair_sl_compat[] = {
	SLC_VAR("number"),
	SLC_VAR("amount"),
};

#endif /* SAVELOAD_COMPAT_CARGOMONITOR_H */
