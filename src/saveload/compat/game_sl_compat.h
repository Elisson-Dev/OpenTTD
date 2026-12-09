/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file game_sl_compat.h Loading for game chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_GAME_H
#define SAVELOAD_COMPAT_GAME_H

#include "../saveload.h"

/*
 * [ESTUDO - COMPOSICAO HIERARQUICA DE SUBTABELAS EM GAME SCRIPTS]
 * O subsistema de Game Scripts (scripts Squirrel que criam cenarios, metas e eventos) grava
 * tanto sua configuracao (`_game_script_sl_compat`) quanto os textos traduzidos embutidos no
 * savegame (`_game_language_sl_compat` e `_game_language_string_sl_compat`).
 * - Composicao em arvore de descritores: em vez de um bloco monolitico, o campo `"strings"` em
 *   `_game_language_sl_compat` delega a leitura de cada elemento ao handler `SlGameLanguageString`,
 *   cuja tabela de compatibilidade contem um unico campo (`"string"`).
 * - Compatibilidade cirurgica: o `SLC_NULL(1, MinVersion, AILocalConfig)` pula 1 byte legado
 *   (antigo sinalizador de configuracao compartilhada com IAs) sem alterar o restante do parser.
 * - Esse desacoplamento permite que `VectorSaveLoadHandler` e `SaveLoadHandler` reutilizem o
 *   mesmo mecanismo de tabela tanto para objetos de topo quanto para listas aninhadas.
 */
/** Original field order for _game_script_desc. */
const SaveLoadCompat _game_script_sl_compat[] = {
	SLC_VAR("name"),
	SLC_VAR("settings"),
	SLC_VAR("version"),
	SLC_NULL(1, SaveLoadVersion::MinVersion, SaveLoadVersion::AILocalConfig),
};

/** Original field order for SlGameLanguageString. */
const SaveLoadCompat _game_language_string_sl_compat[] = {
	SLC_VAR("string"),
};

/** Original field order for _game_language_desc. */
const SaveLoadCompat _game_language_sl_compat[] = {
	SLC_VAR("language"),
	SLC_VAR("count"),
	SLC_VAR("strings"),
};

#endif /* SAVELOAD_COMPAT_GAME_H */
