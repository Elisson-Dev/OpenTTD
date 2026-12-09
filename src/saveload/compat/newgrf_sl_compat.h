/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_sl_compat.h Loading of newgrf chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_NEWGRF_H
#define SAVELOAD_COMPAT_NEWGRF_H

#include "../saveload.h"

/*
 * [ESTUDO - IDENTIDADE CRIPTOGRAFICA E INDIRECAO DE ENTIDADES NEWGRF]
 * O ecossistema de extensoes NewGRF permite adicionar estacoes, casas, industrias, aeroportos e
 * objetos customizados. Este arquivo cobre a compatibilidade posicional de dois metadados-chave:
 * 1. `_newgrf_mapping_sl_compat`: mapeamento generico `(grfid, entity_id, substitute_id)` que
 *    traduz IDs internos do savegame para definicoes de NewGRF e informa um `substitute_id`
 *    padrao caso o tipo original precise de fallback.
 * 2. `_grfconfig_sl_compat`: persiste a lista de NewGRFs ativos com `ident.grfid` e
 *    `ident.md5sum` (hash MD5 para validar integridade exata do arquivo em disco e no multiplayer),
 *    alem da versao, paleta de cores e o vetor de parametros (`param` + `num_params`).
 * - O uso de `std::string_view` dentro de `SaveLoadCompat` evita qualquer alocacao na carga
 *   estatica dessas tabelas de compatibilidade.
 */
/** Original field order for _newgrf_mapping_desc. */
const SaveLoadCompat _newgrf_mapping_sl_compat[] = {
	SLC_VAR("grfid"),
	SLC_VAR("entity_id"),
	SLC_VAR("substitute_id"),
};

/** Original field order for _newgrf_desc. */
const SaveLoadCompat _grfconfig_sl_compat[] = {
	SLC_VAR("filename"),
	SLC_VAR("ident.grfid"),
	SLC_VAR("ident.md5sum"),
	SLC_VAR("version"),
	SLC_VAR("param"),
	SLC_VAR("num_params"),
	SLC_VAR("palette"),
};

#endif /* SAVELOAD_COMPAT_NEWGRF_H */
