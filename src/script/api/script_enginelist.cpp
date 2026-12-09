/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_enginelist.cpp Implementation of ScriptEngineList and friends. */

#include "../../stdafx.h"
#include "script_enginelist.hpp"
#include "../../engine_base.h"

#include "../../safeguards.h"

/* [ESTUDO - ITERADOR FILTRADO DE POOL E MÁSCARA DE DISPONIBILIDADE POR EMPRESA]
 * Este construtor popula uma ScriptList com os IDs dos modelos de veículos
 * (Engine) disponíveis para um determinado tipo de transporte.
 *
 * Destaques de implementação em C++ no OpenTTD:
 * - Iteração especializada: Engine::IterateType((::VehicleType)vehicle_type)
 *   devolve um iterador compatível com range-based for que já percorre apenas
 *   os motores da categoria solicitada, sem filtrar manualmente o pool inteiro.
 * - Bitset de empresas: e->company_avail.Test(owner) testa em O(1) o bit
 *   correspondente à empresa ativa; em modo Deity (Game Script sem empresa),
 *   todos os modelos do tipo são incluídos.
 * - Extração do índice bruto: e->index.base() converte o EngineID fortemente
 *   tipado para o inteiro armazenado como chave na ScriptList.
 */

ScriptEngineList::ScriptEngineList(ScriptVehicle::VehicleType vehicle_type)
{
	EnforceDeityOrCompanyModeValid_Void();
	bool is_deity = ScriptCompanyMode::IsDeity();
	::CompanyID owner = ScriptObject::GetCompany();
	for (const Engine *e : Engine::IterateType((::VehicleType)vehicle_type)) {
		if (is_deity || e->company_avail.Test(owner)) this->AddItem(e->index.base());
	}
}
