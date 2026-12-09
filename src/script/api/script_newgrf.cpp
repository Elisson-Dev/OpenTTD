/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_newgrf.cpp Implementation of ScriptNewGRF and friends. */

#include "../../stdafx.h"
#include "script_newgrf.hpp"
#include "../../newgrf_config.h"
#include "../../newgrf.h"

#include "../../safeguards.h"

/* [ESTUDO - C++20 RANGES, C++23 STD::BYTESWAP E FILTRAGEM DE NEWGRFS]
 * Implementa ScriptNewGRFList e ScriptNewGRF, expondo aos scripts os pacotes
 * NewGRF ativos no jogo sem vazar GRFs estaticos (puramente cosmeticos e
 * locais ao cliente, o que quebraria o determinismo em multiplayer).
 * - C++23 std::byteswap: converte a ordem de bytes (endianness) do GRFID de
 *   32 bits entre a representacao interna (GrfID) e o inteiro visto pelos
 *   scripts (FlattenNewGRFLabel / UnflattenNewGRFLabel<GrfID>).
 * - C++20 Ranges + lambdas genericas: std::ranges::any_of e std::ranges::find_if
 *   buscam sobre o container global _grfconfig com predicados inline
 *   ([id](const auto &c) { ... }), eliminando loops manuais propensos a erro.
 * - C++17 std::optional: GetName() retorna std::optional<std::string>
 *   (std::nullopt se o GRFID nao existir), traduzido para null no Squirrel.
 */

ScriptNewGRFList::ScriptNewGRFList()
{
	for (const auto &c : _grfconfig) {
		if (!c->flags.Test(GRFConfigFlag::Static)) {
			this->AddItem(std::byteswap(FlattenNewGRFLabel(c->ident.grfid)));
		}
	}
}

/* static */ bool ScriptNewGRF::IsLoaded(SQInteger grfid)
{
	GrfID id = UnflattenNewGRFLabel<GrfID>(std::byteswap(static_cast<uint32_t>(grfid)));

	return std::ranges::any_of(_grfconfig, [id](const auto &c) { return !c->flags.Test(GRFConfigFlag::Static) && c->ident.grfid == id; });
}

/* static */ SQInteger ScriptNewGRF::GetVersion(SQInteger grfid)
{
	GrfID id = UnflattenNewGRFLabel<GrfID>(std::byteswap(static_cast<uint32_t>(grfid)));

	auto it = std::ranges::find_if(_grfconfig, [id](const auto &c) { return !c->flags.Test(GRFConfigFlag::Static) && c->ident.grfid == id; });
	if (it != std::end(_grfconfig)) return (*it)->version;

	return 0;
}

/* static */ std::optional<std::string> ScriptNewGRF::GetName(SQInteger grfid)
{
	GrfID id = UnflattenNewGRFLabel<GrfID>(std::byteswap(static_cast<uint32_t>(grfid)));

	auto it = std::ranges::find_if(_grfconfig, [id](const auto &c) { return !c->flags.Test(GRFConfigFlag::Static) && c->ident.grfid == id; });
	if (it != std::end(_grfconfig)) return (*it)->GetName();

	return std::nullopt;
}
