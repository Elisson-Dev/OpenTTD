/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file test_window_desc.cpp Test WindowDescs for valid widget parts. */

#include "../stdafx.h"

#include "../3rdparty/catch2/catch.hpp"

#include "mock_environment.h"

#include "../core/format.hpp"
#include "../window_gui.h"

#include "../safeguards.h"

/* [ESTUDO - AUTO-REGISTRO DE JANELAS, TESTES ORIENTADOS A DADOS E FIXTURES]
 * Este arquivo faz uma auditoria automatica em TODAS as definicoes de janelas
 * (`WindowDesc`) registradas no OpenTTD, garantindo integridade estrutural da
 * interface grafica sem precisar abrir cada janela manualmente no jogo.
 *
 * Conceitos importantes de C++ e engenharia de testes presentes aqui:
 * 1) Padrao Self-Registering Global (`_window_descs`): cada `WindowDesc` estatico
 *    adiciona seu proprio ponteiro a esse vetor global na inicializacao, permitindo
 *    que os testes descubram automaticamente todas as janelas existentes.
 * 2) Testes parametrizados com `GENERATE(from_range(...))` no Catch2: gera um
 *    sub-teste para cada `WindowDesc`. `INFO` usa `source_location` (C++20) para
 *    imprimir exatamente o arquivo e linha da janela que falhou.
 * 3) `TEST_CASE_METHOD(WindowDescTestsFixture, ...)`: herda de uma classe fixture
 *    que inicializa `MockEnvironment`, permitindo testar `MakeWindowNWidgetTree`
 *    com `REQUIRE_NOTHROW` (garantindo ausencia de excecoes) e `std::unique_ptr`.
 * 4) `IsNWidgetTreeClosed` valida o balanceamento de containers com um contador
 *    de profundidade (`depth`), análogo a verificar parenteses balanceados.
 */

/**
 * List of WindowDescs. Defined in window.cpp but not exposed as this unit-test is the only other place that needs it.
 * WindowDesc is a self-registering class so all WindowDescs will be included in the list.
 */
extern std::vector<WindowDesc*> *_window_descs;


class WindowDescTestsFixture {
private:
	MockEnvironment &mock = MockEnvironment::Instance();
};


TEST_CASE("WindowDesc - ini_key uniqueness")
{
	std::set<std::string_view> seen;

	for (const WindowDesc *window_desc : *_window_descs) {

		if (window_desc->ini_key.empty()) continue;

		CAPTURE(window_desc->ini_key);
		CHECK((seen.find(window_desc->ini_key) == std::end(seen)));

		seen.insert(window_desc->ini_key);
	}
}

TEST_CASE("WindowDesc - ini_key validity")
{
	const WindowDesc *window_desc = GENERATE(from_range(std::begin(*_window_descs), std::end(*_window_descs)));

	bool has_inikey = !window_desc->ini_key.empty();
	bool has_widget = std::any_of(std::begin(window_desc->nwid_parts), std::end(window_desc->nwid_parts), [](const NWidgetPart &part) { return part.type == WWT_DEFSIZEBOX || part.type == WWT_STICKYBOX; });

	INFO(fmt::format("{}:{}", window_desc->source_location.file_name(), window_desc->source_location.line()));
	CAPTURE(has_inikey);
	CAPTURE(has_widget);

	CHECK((has_widget == has_inikey));
}

/**
 * Test if a NWidgetTree is properly closed, meaning the number of container-type parts matches the number of
 * EndContainer() parts.
 * @param nwid_parts Span of nested widget parts.
 * @return True iff nested tree is properly closed.
 */
static bool IsNWidgetTreeClosed(std::span<const NWidgetPart> nwid_parts)
{
	int depth = 0;
	for (const auto &nwid : nwid_parts) {
		if (IsContainerWidgetType(nwid.type)) ++depth;
		if (nwid.type == WPT_ENDCONTAINER) --depth;
	}
	return depth == 0;
}

TEST_CASE("WindowDesc - NWidgetParts properly closed")
{
	const WindowDesc *window_desc = GENERATE(from_range(std::begin(*_window_descs), std::end(*_window_descs)));

	INFO(fmt::format("{}:{}", window_desc->source_location.file_name(), window_desc->source_location.line()));

	CHECK(IsNWidgetTreeClosed(window_desc->nwid_parts));
}

TEST_CASE_METHOD(WindowDescTestsFixture, "WindowDesc - NWidgetPart validity")
{
	const WindowDesc *window_desc = GENERATE(from_range(std::begin(*_window_descs), std::end(*_window_descs)));

	INFO(fmt::format("{}:{}", window_desc->source_location.file_name(), window_desc->source_location.line()));

	NWidgetStacked *shade_select = nullptr;
	std::unique_ptr<NWidgetBase> root = nullptr;

	REQUIRE_NOTHROW(root = MakeWindowNWidgetTree(window_desc->nwid_parts, &shade_select));
	CHECK((root != nullptr));
}
