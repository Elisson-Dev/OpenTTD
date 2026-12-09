/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file labelmaps_sl_compat.h Loading of labelmaps chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_LABELMAPS_H
#define SAVELOAD_COMPAT_LABELMAPS_H

#include "../saveload.h"

/*
 * [ESTUDO - TABELAS DE TRADUCAO DE LABELS (4 BYTES) E UNIFORMIDADE DE ABSTRACAO]
 * No OpenTTD, tipos de trilhos, rodovias e cargas definidos por NewGRFs sao identificados por
 * labels de 4 caracteres (ex.: `"ELRL"`, `"PASS"`, empacotados em inteiros de 32 bits estilo
 * FourCC). Os chunks `labelmaps` gravam o mapeamento entre indices numericos internos e esses
 * labels para manter a consistencia quando pacotes NewGRF mudam de ordem ou sao atualizados.
 * - Uniformidade arquitetural: mesmo com um unico campo (`SLC_VAR("label")`), este arquivo
 *   mantem exatamente a mesma interface `SaveLoadCompat` usada por chunks complexos, permitindo
 *   que o motor generico de `SlCompatTableHeader()` trate todos os handlers sem excecoes.
 * - O literal `"label"` e armazenado como `std::string_view` (C++17), com custo zero de heap.
 */
/** Original field order for _label_object_desc. */
const SaveLoadCompat _label_object_sl_compat[] = {
	SLC_VAR("label"),
};

#endif /* SAVELOAD_COMPAT_LABELMAPS_H */
