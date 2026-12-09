/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file subsidy_sl_compat.h Loading of subsidy chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_SUBSIDY_H
#define SAVELOAD_COMPAT_SUBSIDY_H

#include "../saveload.h"

/* [ESTUDO - DESSERIALIZACAO ORIENTADA A DADOS (SUBSIDIOS)]
 * Mapeia a sequencia historica de campos do chunk de subsidios (`_subsidies_desc`)
 * para permitir a leitura de savegames antigos sem cabecalhos de tabela. Os
 * campos cobrem a carga (`cargo_type`), prazo restante (`remaining`), empresa
 * premiada (`awarded`) e origem/destino (`src_type`, `dst_type`, `src`, `dst`).
 *
 * Arquiteturalmente, o uso de um array `const SaveLoadCompat[]` preenchido com
 * `SLC_VAR` ilustra o padrao Data-Driven Design em C++: em vez de duplicar
 * logica imperativa de leitura para formatos legados, descreve-se o esquema
 * antigo como dados estaticos em tempo de compilacao, e o motor `saveload`
 * interpreta essa tabela genericamente para preencher os objetos atuais.
 */

/** Original field order for _subsidies_desc. */
const SaveLoadCompat _subsidies_sl_compat[] = {
	SLC_VAR("cargo_type"),
	SLC_VAR("remaining"),
	SLC_VAR("awarded"),
	SLC_VAR("src_type"),
	SLC_VAR("dst_type"),
	SLC_VAR("src"),
	SLC_VAR("dst"),
};

#endif /* SAVELOAD_COMPAT_SUBSIDY_H */
