/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file company_type.h Types related to companies. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Define os identificadores e tipos leves ligados às empresas (companhias de transporte).
 * Repare como aqui vemos na prática o `PoolID` e o `BaseBitSet` que estudamos nas Etapas 1 e 2!
 */
#ifndef COMPANY_TYPE_H
#define COMPANY_TYPE_H

#include "core/base_bitset_type.hpp"
#include "core/pool_type.hpp"

/*
 * [ESTUDO - IDs DE EMPRESA (0..14) E DONOS ESPECIAIS (Owner)]
 * - `PoolID<uint8_t, ..., 0xF, 0xFF>`: `0xF` em hexadecimal vale `15` -> o OpenTTD suporta no máximo
 *   15 empresas jogáveis (índices 0 a 14). `0xFF` (255) é o valor inválido/espectador.
 * - `using Owner = CompanyID;`: um tile no mapa pode pertencer a uma empresa (0..14) OU a uma entidade
 *   do mundo — uma cidade (`OWNER_TOWN`), ninguém (`OWNER_NONE`), água (`OWNER_WATER`) ou um GameScript
 *   (`OWNER_DEITY`). Todos cabem nos 5 bits de dono de `tile.m1()` (0..31)!
 */
using CompanyID = PoolID<uint8_t, struct CompanyIDTag, 0xF, 0xFF>;

/* 'Fake' companies used for networks */
static constexpr CompanyID COMPANY_INACTIVE_CLIENT{253}; ///< The client is joining
static constexpr CompanyID COMPANY_NEW_COMPANY{254}; ///< The client wants a new company
static constexpr CompanyID COMPANY_SPECTATOR{255}; ///< The client is spectating

using Owner = CompanyID;
static constexpr Owner OWNER_BEGIN = Owner::Begin(); ///< First owner
static constexpr Owner OWNER_TOWN{0x0F}; ///< A town owns the tile, or a town is expanding
static constexpr Owner OWNER_NONE{0x10}; ///< The tile has no ownership
static constexpr Owner OWNER_WATER{0x11}; ///< The tile/execution is done by "water"
static constexpr Owner OWNER_DEITY{0x12}; ///< The object is owned by a superuser / goal script
static constexpr Owner OWNER_END{0x13}; ///< Last + 1 owner
static constexpr Owner INVALID_OWNER = Owner::Invalid(); ///< An invalid owner

static const uint8_t MAX_COMPANIES = CompanyID::End().base();
static const uint MAX_LENGTH_PRESIDENT_NAME_CHARS = 32; ///< The maximum length of a president name in characters including '\0'
static const uint MAX_LENGTH_COMPANY_NAME_CHARS   = 32; ///< The maximum length of a company name in characters including '\0'

static const uint MAX_HISTORY_QUARTERS            = 24; ///< The maximum number of quarters kept as performance's history

static const uint MIN_COMPETITORS_INTERVAL = 0;   ///< The minimum interval (in minutes) between competitors.
static const uint MAX_COMPETITORS_INTERVAL = 500; ///< The maximum interval (in minutes) between competitors.

typedef Owner CompanyID;

/*
 * [ESTUDO - MÁSCARA DE EMPRESAS E DECLARAÇÃO ANTECIPADA (FORWARD DECLARATION)]
 * - `CompanyMask`: usa 1 único `uint16_t` (16 bits) para guardar um conjunto de empresas (1 bit por empresa).
 * - `struct Company;`: **declaração antecipada**! Avisa o compilador que o tipo `Company` existe
 *   (definido em `company_base.h`), permitindo declarar ponteiros `Company *` e referências `Company &`
 *   em outros `.h` sem precisar incluir o cabeçalho completo (acelera a compilação e evita ciclos de `#include`).
 */
class CompanyMask : public BaseBitSet<CompanyMask, CompanyID, uint16_t> {
public:
	constexpr CompanyMask() : BaseBitSet<CompanyMask, CompanyID, uint16_t>() {}
	static constexpr size_t DecayValueType(CompanyID value) { return value.base(); }

	constexpr auto operator <=>(const CompanyMask &) const noexcept = default;
};

struct Company;

struct CompanyManagerFace {
	uint style = 0; ///< Company manager face style.
	uint32_t bits = 0; ///< Company manager face bits, meaning is dependent on style.
	std::string style_label; ///< Face style label.
};

/** The reason why the company was removed. */
enum class CompanyRemoveReason : uint8_t {
	Manual, ///< The company is manually removed.
	Autoclean, ///< The company is removed due to autoclean.
	Bankrupt, ///< The company went belly-up.

	End, ///< Sentinel for end.

	None = Manual, ///< Dummy reason for actions that don't need one.
};

/** The action to do with Commands::CompanyControl. */
enum class CompanyCtrlAction : uint8_t {
	New, ///< Create a new company.
	NewAI, ///< Create a new AI company.
	Delete, ///< Delete a company.
};

/** The action to do with Commands::CompanyAllowListControl. */
enum class CompanyAllowListCtrlAction : uint8_t {
	AddKey, ///< Create a public key.
	RemoveKey, ///< Remove a public key.
	AllowAny, ///< Allow joining the company without a key.
	AllowListed, ///< Allow only listed keys to join the company.
};

#endif /* COMPANY_TYPE_H */
