/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file font_unix.h Functions related to detecting/finding the right font. */

#ifndef FONT_UNIX_H
#define FONT_UNIX_H

/* [ESTUDO - DESCOBERTA DE FONTES UNIX, COMPILACAO CONDICIONAL E FREETYPE]
 * Este cabecalho expoe a interface de busca de fontes do sistema via FontConfig
 * para sistemas Unix/Linux, desacoplando a descoberta de arquivos de fonte
 * (especifica de SO) da rasterizacao FreeType (compartilhada entre plataformas).
 *
 * Pontos-chave de C++ e portabilidade:
 * - Compilacao opcional (#ifdef WITH_FONTCONFIG): permite compilar o OpenTTD em
 *   ambientes sem FontConfig sem exigir modificacoes nos pontos de inclusao.
 * - Macro-include do FreeType: #include <ft2build.h> seguido de #include FT_FREETYPE_H
 *   e o idioma oficial da biblioteca para garantir portabilidade de caminhos.
 * - Contrato enxuto: GetFontByFaceName() aceita std::string_view sem copia para
 *   carregar um FT_Face, e FontConfigFindFallbackFont() coopera com
 *   MissingGlyphSearcher para suprir caracteres ausentes no idioma atual.
 */

#ifdef WITH_FONTCONFIG

#include "../../fontcache.h"

#include <ft2build.h>
#include FT_FREETYPE_H

FT_Error GetFontByFaceName(std::string_view font_name, FT_Face *face);

bool FontConfigFindFallbackFont(const std::string &language_isocode, MissingGlyphSearcher *callback);

#endif /* WITH_FONTCONFIG */

#endif /* FONT_UNIX_H */
