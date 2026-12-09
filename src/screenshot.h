/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file screenshot.h Functions to make screenshots. */

#ifndef SCREENSHOT_H
#define SCREENSHOT_H

/* [ESTUDO - INTERFACE DE CAPTURA DE TELA E LIGACAO EXTERNA]
 * Declara a API publica de screenshots do OpenTTD, usada por atalhos de
 * teclado, menu de capturas, console e gerador de crashlog (SC_CRASHLOG).
 * Pontos didaticos de C++:
 * - "enum ScreenshotType : uint8_t": especifica tipo subjacente de 1 byte para
 *   os modos de captura (viewport, zoom padrao, mundo inteiro, heightmap etc.).
 * - "std::string_view": recebe e devolve fatias de texto sem copiar memoria,
 *   ideal para extensoes e caminhos somente leitura.
 * - Parametros padrao ("uint32_t width = 0, uint32_t height = 0") em
 *   MakeScreenshot: permitem captura automatica ou com resolucao customizada.
 * - "extern std::string": declara variaveis globais definidas uma unica vez em
 *   screenshot.cpp, evitando violacao da Regra de Definicao Unica (ODR).
 */

std::string_view GetCurrentScreenshotExtension();

/** Type of requested screenshot */
enum ScreenshotType : uint8_t {
	SC_VIEWPORT,    ///< Screenshot of viewport.
	SC_CRASHLOG,    ///< Raw screenshot from blitter buffer.
	SC_ZOOMEDIN,    ///< Fully zoomed in screenshot of the visible area.
	SC_DEFAULTZOOM, ///< Zoomed to default zoom level screenshot of the visible area.
	SC_WORLD,       ///< World screenshot.
	SC_HEIGHTMAP,   ///< Heightmap of the world.
	SC_MINIMAP,     ///< Minimap screenshot.
};

bool MakeHeightmapScreenshot(std::string_view filename);
void MakeScreenshotWithConfirm(ScreenshotType t);
bool MakeScreenshot(ScreenshotType t, const std::string &name, uint32_t width = 0, uint32_t height = 0);
bool MakeMinimapWorldScreenshot();

extern std::string _screenshot_format_name;
extern std::string _full_screenshot_path;

#endif /* SCREENSHOT_H */
