/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file gfx_layout_icu.h Functions related to laying out the texts with ICU. */

#ifndef GFX_LAYOUT_ICU_H
#define GFX_LAYOUT_ICU_H

#include "gfx_layout.h"

#include <unicode/brkiter.h>
#include <unicode/ustring.h>

/* [ESTUDO - FABRICA E TRAITS DE LAYOUT TIPOGRAFICO ICU (POLICY CLASS)]
 * Declara `ICUParagraphLayoutFactory`, ponte de integracao entre o backend
 * ICU/HarfBuzz e o motor generico de layout de texto definido em `gfx_layout.h`.
 *
 * Conceitos de C++ e Padroes Arquiteturais:
 * - Padrao Policy / Traits estatico: expoe o alias `typedef UChar CharType`
 *   (UTF-16 exigido pela API ICU) e a constante `SUPPORTS_RTL = true`, permitindo
 *   que templates do sistema de texto adaptem codificacao e suporte a escrita
 *   direita-para-esquerda em tempo de compilacao (polimorfismo estatico).
 * - Factory Method + RAII (`std::unique_ptr<ParagraphLayouter>` e
 *   `std::unique_ptr<icu::BreakIterator>`): transfere posse clara dos objetos
 *   criados e mantem um `BreakIterator` estatico reutilizavel/clonavel sem
 *   vazamentos de memoria ao encerrar o programa.
 */

/**
 * Helper class to construct a new #ICUParagraphLayout.
 */
class ICUParagraphLayoutFactory {
public:
	/** Helper for GetLayouter, to get the right type. */
	typedef UChar CharType;
	/** Helper for GetLayouter, to get whether the layouter supports RTL. */
	static const bool SUPPORTS_RTL = true;

	static std::unique_ptr<ParagraphLayouter> GetParagraphLayout(UChar *buff, UChar *buff_end, FontMap &font_mapping);
	static size_t AppendToBuffer(UChar *buff, const UChar *buffer_last, char32_t c);

	static void InitializeLayouter();
	static std::unique_ptr<icu::BreakIterator> GetBreakIterator();
private:
	static std::unique_ptr<icu::BreakIterator> break_iterator;
};

#endif /* GFX_LAYOUT_ICU_H */
