/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file subsidy_func.h Functions related to subsidies. */

#ifndef SUBSIDY_FUNC_H
#define SUBSIDY_FUNC_H

#include "source_type.h"
#include "station_type.h"
#include "company_type.h"
#include "cargo_type.h"

/* [ESTUDO - INTERFACE FUNCIONAL LEVE DO SUBSISTEMA DE SUBSIDIOS]
 * Seguindo a convencao modular do OpenTTD (*_type.h, *_func.h, *_base.h), este
 * header expoe apenas as funcoes livres essenciais para outros subsistemas
 * interagirem com subsidios sem incluir toda a definicao da classe Subsidy.
 * DeleteSubsidyWith mantem a integridade referencial quando uma industria ou
 * cidade e removida; CheckSubsidised consulta rapidamente se uma entrega de
 * carga em uma estacao rende bonus a uma companhia; e
 * RebuildSubsidisedSourceAndDestinationCache reconstroi os caches de origens e
 * destinos subsidiados (por exemplo, apos carregar um jogo salvo), evitando
 * varreduras custosas a cada entrega na simulacao.
 */
void DeleteSubsidyWith(Source src);
bool CheckSubsidised(CargoType cargo_type, CompanyID company, Source src, const Station *st);
void RebuildSubsidisedSourceAndDestinationCache();

#endif /* SUBSIDY_FUNC_H */
