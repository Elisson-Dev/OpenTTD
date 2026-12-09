/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file autocompletion.h Generic auto-completion engine. */

#ifndef AUTOCOMPLETION_H
#define AUTOCOMPLETION_H

#include "textbuf_type.h"

/* [ESTUDO - PADRAO TEMPLATE METHOD, CLASSE ABSTRATA E STD::STRING_VIEW]
 * AutoCompletion implementa o motor generico de autocompletar (usado no chat e
 * no console do OpenTTD) seguindo o padrao de projeto Template Method:
 *
 * - A classe base controla o algoritmo de ciclo de sugestoes (AutoComplete e
 *   Reset), enquanto delega dois passos especificos a subclasses por meio de
 *   funcoes virtuais puras ("= 0"): GetSuggestions (como buscar candidatas) e
 *   ApplySuggestion (como formatar e gravar a sugestao no Textbuf).
 * - Por declarar funcoes virtuais puras, AutoCompletion e uma classe abstrata
 *   (nao pode ser instanciada diretamente) e define um destrutor virtual
 *   ("virtual ~AutoCompletion() = default") para garantir destruicao correta
 *   via ponteiros para a classe base (polimorfismo).
 * - prefix e query sao std::string_view (C++17): visoes leves e nao-proprietarias
 *   que apontam para fatias dentro de initial_buf sem alocar memoria extra.
 */
class AutoCompletion {
protected:
	Textbuf *textbuf;

private:
	std::string              initial_buf; ///< Value of text buffer when we started current suggestion session.

	std::string_view         prefix;      ///< Prefix of the text before the last space.
	std::string_view         query;       ///< Last token of the text. This is used to based the suggestions on.

	std::vector<std::string> suggestions;
	size_t                   current_suggestion_index;

public:
	AutoCompletion(Textbuf *textbuf) : textbuf(textbuf)
	{
		this->Reset();
	}
	/** Ensure the destructor of the sub classes are called as well. */
	virtual ~AutoCompletion() = default;

	bool AutoComplete();
	void Reset();

private:
	void InitSuggestions(std::string_view text);

	/**
	 * Get suggestions for auto completion with the given 'query' input text.
	 * @param prefix The text before the token that is auto completed on.
	 * @param query The token to perform the auto completion on.
	 * @return All potential auto complete suggestions.
	 */
	virtual std::vector<std::string> GetSuggestions(std::string_view prefix, std::string_view query) = 0;

	/**
	 * Format the given suggestion after the given prefix, and write that to the buffer.
	 * For example, in case of a name in chat format '{name}: ' when the prefix is empty, otherwise '{prefix}{name}'.
	 * @param prefix The text before the token that was auto completed on.
	 * @param suggestion The chosen suggestion.
	 */
	virtual void ApplySuggestion(std::string_view prefix, std::string_view suggestion) = 0;
};

#endif /* AUTOCOMPLETION_H */
