/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file gamelog_sl_compat.h Loading for gamelog chunks before table headers were added. */

#ifndef SAVELOAD_COMPAT_GAMELOG_H
#define SAVELOAD_COMPAT_GAMELOG_H

#include "../saveload.h"

/*
 * [ESTUDO - LOG DE AUDITORIA (EVENT SOURCING) E VARIANTES DE MUDANCAS NO GAMELOG]
 * O Gamelog registra o historico imutavel de eventos relevantes de um savegame (versao do jogo,
 * alteracoes de configuracoes, adicao/remocao/movimentacao de NewGRFs e salvamentos de emergencia),
 * essencial para diagnosticar bugs e dessincronizacoes em partidas multiplayer.
 * - Cada sub-tabela abaixo (`_gamelog_mode_sl_compat` ate `_gamelog_emergency_sl_compat`) define
 *   a ordem posicional de um tipo especifico de payload dentro de uma estrutura discriminada
 *   (equivalente conceitual a uma `union` etiquetada ou `std::variant` serializada em disco).
 * - Os nomes com prefixo pontuado (ex.: `"grfadd.md5sum"`, `"revision.slver"`) refletem campos
 *   internos de structs aninhadas, mapeados por nome contra os descritores de `gamelog_sl.cpp`.
 */
/** Original field order for SlGamelogMode. */
const SaveLoadCompat _gamelog_mode_sl_compat[] = {
	SLC_VAR("mode.mode"),
	SLC_VAR("mode.landscape"),
};

/** Original field order for SlGamelogRevision. */
const SaveLoadCompat _gamelog_revision_sl_compat[] = {
	SLC_VAR("revision.text"),
	SLC_VAR("revision.newgrf"),
	SLC_VAR("revision.slver"),
	SLC_VAR("revision.modified"),
};

/** Original field order for SlGamelogOldver. */
const SaveLoadCompat _gamelog_oldver_sl_compat[] = {
	SLC_VAR("oldver.type"),
	SLC_VAR("oldver.version"),
};

/** Original field order for SlGamelogSetting. */
const SaveLoadCompat _gamelog_setting_sl_compat[] = {
	SLC_VAR("setting.name"),
	SLC_VAR("setting.oldval"),
	SLC_VAR("setting.newval"),
};

/** Original field order for SlGamelogGrfadd. */
const SaveLoadCompat _gamelog_grfadd_sl_compat[] = {
	SLC_VAR("grfadd.grfid"),
	SLC_VAR("grfadd.md5sum"),
};

/** Original field order for SlGamelogGrfrem. */
const SaveLoadCompat _gamelog_grfrem_sl_compat[] = {
	SLC_VAR("grfrem.grfid"),
};

/** Original field order for SlGamelogGrfcompat. */
const SaveLoadCompat _gamelog_grfcompat_sl_compat[] = {
	SLC_VAR("grfcompat.grfid"),
	SLC_VAR("grfcompat.md5sum"),
};

/** Original field order for SlGamelogGrfparam. */
const SaveLoadCompat _gamelog_grfparam_sl_compat[] = {
	SLC_VAR("grfparam.grfid"),
};

/** Original field order for SlGamelogGrfmove. */
const SaveLoadCompat _gamelog_grfmove_sl_compat[] = {
	SLC_VAR("grfmove.grfid"),
	SLC_VAR("grfmove.offset"),
};

/** Original field order for SlGamelogGrfbug. */
const SaveLoadCompat _gamelog_grfbug_sl_compat[] = {
	SLC_VAR("grfbug.data"),
	SLC_VAR("grfbug.grfid"),
	SLC_VAR("grfbug.bug"),
};

/** Original field order for SlGamelogEmergency. */
const SaveLoadCompat _gamelog_emergency_sl_compat[] = {
	SLC_VAR("is_emergency_save"),
};

/*
 * [ESTUDO - COMPOSICAO DE EVENTOS DISCRIMINADOS (`ct` -> SUB-HANDLERS -> `action`)]
 * Aqui as 11 sub-tabelas de mudancas convergem em dois niveis de agregacao hierarquica:
 * - `_gamelog_action_sl_compat`: inicia pelo discriminador `"ct"` (change type) seguido por
 *   cada variante (`"mode"`, `"revision"`, `"grfadd"`, ..., `"emergency"`), permitindo que o
 *   motor de saveload despache apenas o sub-handler correspondente ao tipo de mudanca registrado.
 * - `_gamelog_sl_compat`: encapsula cada acao com seu tipo (`"at"`), instante de simulacao
 *   (`"tick"`) e a lista de mudancas (`"action"`), formando um historico cronologico completo.
 */
/** Original field order for SlGamelogAction. */
const SaveLoadCompat _gamelog_action_sl_compat[] = {
	SLC_VAR("ct"),
	SLC_VAR("mode"),
	SLC_VAR("revision"),
	SLC_VAR("oldver"),
	SLC_VAR("setting"),
	SLC_VAR("grfadd"),
	SLC_VAR("grfrem"),
	SLC_VAR("grfcompat"),
	SLC_VAR("grfparam"),
	SLC_VAR("grfmove"),
	SLC_VAR("grfbug"),
	SLC_VAR("emergency"),
};

/** Original field order for _gamelog_desc. */
const SaveLoadCompat _gamelog_sl_compat[] = {
	SLC_VAR("at"),
	SLC_VAR("tick"),
	SLC_VAR("action"),
};

#endif /* SAVELOAD_COMPAT_GAMELOG_H */
