/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_act0_badges.cpp NewGRF Action 0x00 handler for badges. */

#include "../stdafx.h"
#include "../debug.h"
#include "../newgrf_badge.h"
#include "../newgrf_badge_type.h"
#include "newgrf_bytereader.h"
#include "newgrf_internal.h"

#include "../safeguards.h"

/* [ESTUDO - PLUG-IN DE FEATURE NEWGRF POR ESPECIALIZACAO EXPLICITA DE TEMPLATE]
 * Por ser compacto, este arquivo ilustra claramente a arquitetura modular de
 * Action 0x00 do OpenTTD: cada recurso (feature) vive em seu proprio .cpp e se
 * registra no despachante central (newgrf_act0.cpp) por meio de especializacoes
 * explicitas de template no final do arquivo:
 *   template <> GrfChangeInfoHandler<GrfSpecFeature::Badges>::Reserve(...)
 *   template <> GrfChangeInfoHandler<GrfSpecFeature::Badges>::Activation(...)
 * Em BadgeChangeInfo(), ha um mapeamento de IDs locais do GRF para IDs globais
 * do jogo (_cur_gps.grffile->badge_map): a propriedade 0x08 le o rotulo como
 * std::string_view (buf.ReadString()) e obtem/cria o Badge global via
 * GetOrCreateBadge(label).index; ja a propriedade 0x09 exige que a tag exista
 * no mapa (verificando it == std::end(...)) antes de aplicar BadgeFlags.
 */

static ChangeInfoResult BadgeChangeInfo(uint first, uint last, int prop, ByteReader &buf)
{
	ChangeInfoResult ret = ChangeInfoResult::Success;

	if (last >= UINT16_MAX) {
		GrfMsg(Severity::Error, "BadgeChangeInfo: Tag {} is invalid, max {}, ignoring", last, UINT16_MAX - 1);
		return ChangeInfoResult::InvalidId;
	}

	for (uint id = first; id < last; ++id) {
		auto it = _cur_gps.grffile->badge_map.find(id);
		if (prop != 0x08 && it == std::end(_cur_gps.grffile->badge_map)) {
			GrfMsg(Severity::Error, "BadgeChangeInfo: Attempt to modify undefined tag {}, ignoring", id);
			return ChangeInfoResult::InvalidId;
		}

		Badge *badge = nullptr;
		if (prop != 0x08) badge = GetBadge(it->second);

		switch (prop) {
			case 0x08: { // Label
				std::string_view label = buf.ReadString();
				_cur_gps.grffile->badge_map[id] = GetOrCreateBadge(label).index;
				break;
			}

			case 0x09: // Flags
				badge->flags = static_cast<BadgeFlags>(buf.ReadDWord());
				break;

			default:
				ret = ChangeInfoResult::Unknown;
				break;
		}
	}

	return ret;
}

/** @copybrief GrfChangeInfoHandler::Reserve @return Always ChangeInfoResult::Unhandled. */
template <> ChangeInfoResult GrfChangeInfoHandler<GrfSpecFeature::Badges>::Reserve(uint, uint, int, ByteReader &) { return ChangeInfoResult::Unhandled; }
/** @copydoc GrfChangeInfoHandler::Activation */
template <> ChangeInfoResult GrfChangeInfoHandler<GrfSpecFeature::Badges>::Activation(uint first, uint last, int prop, ByteReader &buf) { return BadgeChangeInfo(first, last, prop, buf); }
