/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file story_sl_compat.h Loading for story chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_STORE_H
#define SAVELOAD_COMPAT_STORE_H

#include "../saveload.h"

/* [ESTUDO - COMPATIBILIDADE DE CHUNKS RELACIONAIS (STORY BOOK)]
 * Define as tabelas de compatibilidade retroativa para os chunks do Livro de
 * Historias (Story Book), recurso usado por Game Scripts para apresentar
 * paginas e objetivos aos jogadores. Como o modelo e relacional (1:N), ha dois
 * arrays `const SaveLoadCompat[]`: `_story_pages_sl_compat` para as paginas e
 * `_story_page_elements_sl_compat` para os elementos vinculados a cada pagina.
 *
 * Cada entrada `SLC_VAR` informa ao desserializador a ordem exata em que os
 * campos eram gravados antes dos cabecalhos de tabela. Como curiosidade de
 * engenharia de software em bases reais: o include guard `SAVELOAD_COMPAT_STORE_H`
 * contem um pequeno erro de grafia historico ("STORE" em vez de "STORY"), que
 * nao causa conflito enquanto permanecer unico no projeto.
 */

/** Original field order for _story_page_elements_desc. */
const SaveLoadCompat _story_page_elements_sl_compat[] = {
	SLC_VAR("sort_value"),
	SLC_VAR("page"),
	SLC_VAR("type"),
	SLC_VAR("referenced_id"),
	SLC_VAR("text"),
};

/** Original field order for _story_pages_desc. */
const SaveLoadCompat _story_pages_sl_compat[] = {
	SLC_VAR("sort_value"),
	SLC_VAR("date"),
	SLC_VAR("company"),
	SLC_VAR("title"),
};

#endif /* SAVELOAD_COMPAT_STORE_H */
