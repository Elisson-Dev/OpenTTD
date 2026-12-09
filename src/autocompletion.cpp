/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file autocompletion.cpp Generic auto-completion engine. */

#include "stdafx.h"

#include "autocompletion.h"

#include "safeguards.h"

/* [ESTUDO - MAQUINA DE ESTADOS DO TAB E FATIAMENTO SEM COPIA (STRING_VIEW)]
 * Este arquivo mostra dois conceitos praticos muito comuns em C++ moderno:
 *
 * 1. Maquina de estados simples em AutoComplete():
 *    No primeiro TAB (suggestions vazio), coleta as sugestoes e aplica o
 *    indice 0; nos TABs seguintes, avanca current_suggestion_index com pre-
 *    incremento (++). Ao esgotar a lista, restaura o texto original salvo em
 *    initial_buf e reinicia o estado com Reset().
 * 2. Invariante de tempo de vida com std::string_view em InitSuggestions():
 *    Observe que o parametro "text" e primeiro copiado para "this->initial_buf"
 *    (std::string proprietaria) e so depois "this->query" e "this->prefix" sao
 *    criados a partir de initial_buf usando substr() e remove_prefix() sem
 *    novas alocacoes. Se apontassem para o parametro temporario "text",
 *    virariam referencias pendentes (dangling views) assim que o texto do
 *    Textbuf fosse alterado!
 */
/**
 * @return true, if the textbuf was updated.
 */
bool AutoCompletion::AutoComplete()
{
	/* We are pressing TAB for the first time after reset. */
	if (this->suggestions.empty()) {
		this->InitSuggestions(this->textbuf->GetText());
		if (this->suggestions.empty()) {
			return false;
		}
		this->ApplySuggestion(prefix, suggestions[0]);
		return true;
	}

	/* We are pressing TAB again on the same text. */
	if (this->current_suggestion_index + 1 < this->suggestions.size()) {
		this->ApplySuggestion(prefix, this->suggestions[++this->current_suggestion_index]);
	} else {
		/* We are out of options, restore original text. */
		this->textbuf->Assign(initial_buf);
		this->Reset();
	}
	return true;
}

void AutoCompletion::Reset()
{
	this->prefix = "";
	this->query = "";
	this->initial_buf.clear();
	this->suggestions.clear();
	this->current_suggestion_index = 0;
}

void AutoCompletion::InitSuggestions(std::string_view text)
{
	this->initial_buf = text;
	size_t space_pos = this->initial_buf.find_last_of(' ');
	this->query = this->initial_buf;
	if (space_pos == std::string::npos) {
		this->prefix = "";
	} else {
		this->prefix = this->query.substr(0, space_pos + 1);
		this->query.remove_prefix(space_pos + 1);
	}

	this->suggestions = this->GetSuggestions(prefix, query);
	this->current_suggestion_index = 0;
}
