/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file language.h Information about languages and their files. */

#ifndef LANGUAGE_H
#define LANGUAGE_H

#ifdef WITH_ICU_I18N
#include <unicode/coll.h>
#endif /* WITH_ICU_I18N */
#include "strings_type.h"
#include "newgrf_text_type.h"
#include <filesystem>

static const uint8_t CASE_GENDER_LEN = 16; ///< The (maximum) length of a case/gender string.
static const uint8_t MAX_NUM_GENDERS =  8; ///< Maximum number of supported genders.
static const uint8_t MAX_NUM_CASES   = 16; ///< Maximum number of supported cases.

/* [ESTUDO - LAYOUT BINARIO, STATIC_ASSERT, STD::RANGES (C++20) E HERANCA DE METADADOS]
 * Descreve o cabecalho binario dos pacotes de idioma compilados (`.lng`) e os metadados de
 * internacionalizacao (i18n), incluindo generos gramaticais, casos e separadores numericos.
 * Conceitos de C++17/20 e arquitetura em destaque:
 * 1) Contrato binario + `static_assert`: `LanguagePackHeader` espelha o formato em disco
 *    (com magic number `IDENT = "LANG"` e `pad[3]` para alinhamento); `static_assert` valida
 *    em tempo de compilacao que o tamanho da struct e multiplo de 4 bytes.
 * 2) C++20 `std::ranges::find`: `GetGenderIndex` e `GetCaseIndex` pesquisam arrays nativos
 *    diretamente sem passar pares `begin/end`, usando `std::distance` para calcular o indice.
 * 3) Separacao disco vs runtime: `LanguageMetadata` herda `LanguagePackHeader` e adiciona o
 *    caminho `std::filesystem::path`, enquanto `#ifdef WITH_ICU_I18N` integra opcionalmente
 *    ordenacao alfabetica sensivel ao idioma via `std::unique_ptr<icu::Collator>`.
 */
/** Header of a language file. */
struct LanguagePackHeader {
	static const uint32_t IDENT = 0x474E414C; ///< Identifier for OpenTTD language files, big endian for "LANG"

	uint32_t ident = 0; ///< 32-bits identifier
	uint32_t version = 0; ///< 32-bits of auto generated version info which is basically a hash of strings.h
	char name[32] = ""; ///< the international name of this language
	char own_name[32] = ""; ///< the localized name of this language
	char isocode[16] = ""; ///< the ISO code for the language (not country code)
	uint16_t offsets[TEXT_TAB_END] = {}; ///< the offsets

	/** Thousand separator used for anything not currencies */
	char digit_group_separator[8] = ",";
	/** Thousand separator used for currencies */
	char digit_group_separator_currency[8] = ",";
	/** Decimal separator */
	char digit_decimal_separator[8] = ".";
	uint16_t missing = 0; ///< number of missing strings.
	uint8_t plural_form = 0; ///< plural form index
	uint8_t text_dir = 0; ///< default direction of the text
	/**
	 * Windows language ID:
	 * Windows cannot and will not convert isocodes to something it can use to
	 * determine whether a font can be used for the language or not. As a result
	 * of that we need to pass the language id via strgen to OpenTTD to tell
	 * what language it is in "Windows". The ID is the 'locale identifier' on:
	 *   http://msdn.microsoft.com/en-us/library/ms776294.aspx
	 */
	uint16_t winlangid = 0; ///< windows language id
	GRFLanguage newgrflangid{}; ///< newgrf language id
	uint8_t num_genders = 0; ///< the number of genders of this language
	uint8_t num_cases = 0; ///< the number of cases of this language
	uint8_t pad[3] = {}; ///< pad header to be a multiple of 4

	char genders[MAX_NUM_GENDERS][CASE_GENDER_LEN] = {}; ///< the genders used by this translation
	char cases[MAX_NUM_CASES][CASE_GENDER_LEN] = {}; ///< the cases used by this translation

	bool IsValid() const;
	bool IsReasonablyFinished() const;

	/**
	 * Get the index for the given gender.
	 * @param gender_str The string representation of the gender.
	 * @return The index of the gender, or MAX_NUM_GENDERS when the gender is unknown.
	 */
	uint8_t GetGenderIndex(std::string_view gender_str) const
	{
		auto it = std::ranges::find(this->genders, gender_str);
		return static_cast<uint8_t>(std::distance(std::begin(this->genders), it));
	}

	/**
	 * Get the index for the given case.
	 * @param case_str The string representation of the case.
	 * @return The index of the case, or MAX_NUM_CASES when the case is unknown.
	 */
	uint8_t GetCaseIndex(std::string_view case_str) const
	{
		auto it = std::ranges::find(this->cases, case_str);
		return static_cast<uint8_t>(std::distance(std::begin(this->cases), it));
	}
};
/** Make sure the size is right. */
static_assert(sizeof(LanguagePackHeader) % 4 == 0);

/** Metadata about a single language. */
struct LanguageMetadata : public LanguagePackHeader {
	std::filesystem::path file; ///< Name of the file we read this data from.
};

/** Type for the list of language meta data. */
typedef std::vector<LanguageMetadata> LanguageList;

/** The actual list of language meta data. */
extern LanguageList _languages;

/** The currently loaded language. */
extern const LanguageMetadata *_current_language;

#ifdef WITH_ICU_I18N
extern std::unique_ptr<icu::Collator> _current_collator;
#endif /* WITH_ICU_I18N */

bool ReadLanguagePack(const LanguageMetadata *lang);
const LanguageMetadata *GetLanguage(GRFLanguage newgrflangid);

#endif /* LANGUAGE_H */
