/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file autoreplace_sl_compat.h Loading for autoreplace chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_AUTOREPLACE_H
#define SAVELOAD_COMPAT_AUTOREPLACE_H

#include "../saveload.h"

/* [ESTUDO - ORDEM LEGADA DE REGRAS DE AUTOREPLACE (POOL EM LISTA ENCADEADA)]
 * Esta tabela de compatibilidade preserva o layout posicional original das regras
 * de substituição automática de veículos (`_engine_renew_desc`), antes da adoção
 * de cabeçalhos tabulares autodescritivos nos savegames.
 * - Repare no campo `"next"` entre `to` e `group_id`: ele é o vínculo do antigo
 *   pool baseado em lista encadeada (convertido em memória via `OldEngineRenewPool`
 *   / `OldSaveLoadPool` para vetores modernos).
 * - Declarar `SLC_VAR(...)` na sequência exata da gravação original garante que
 *   `SlCompatTableHeader` decodifique tanto saves pré-tabela quanto saves atuais
 *   com a mesma tabela de descritores.
 */

/** Original field order for _engine_renew_desc. */
const SaveLoadCompat _engine_renew_sl_compat[] = {
	SLC_VAR("from"),
	SLC_VAR("to"),
	SLC_VAR("next"),
	SLC_VAR("group_id"),
	SLC_VAR("replace_when_old"),
};

#endif /* SAVELOAD_COMPAT_AUTOREPLACE_H */
