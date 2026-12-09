/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file rev.h Declaration of OTTD revision dependent variables. */

#ifndef REV_H
#define REV_H

/* [ESTUDO - METADADOS GERADOS NO BUILD, EXTERN CONST E STD::STRING_VIEW]
 * Expoe as constantes de versao, hash Git, data de compilacao e compatibilidade
 * NewGRF do binario do OpenTTD sem acoplar o projeto ao sistema de build.
 * - Isolamento de recompilacao: os valores reais sao gerados automaticamente
 *   em rev.cpp durante o build; manter apenas declaracoes extern const aqui
 *   evita recompilar centenas de arquivos a cada novo commit (apenas rev.cpp e
 *   recompilado e religado).
 * - Eficiencia com std::string_view (C++17): metadados estaticos como hash, ano
 *   e data sao expostos como visoes somente-leitura sem alocacao dinamica,
 *   usados em relatorios de crash, protocolo multiplayer e validacao de NewGRFs.
 */

extern const std::string _openttd_revision;
extern const std::string_view _openttd_build_date;
extern const std::string_view _openttd_revision_hash;
extern const std::string_view _openttd_revision_year;
extern const uint8_t _openttd_revision_modified;
extern const uint8_t _openttd_revision_tagged;
extern const std::string_view _openttd_content_version;
extern const uint32_t _openttd_newgrf_version;

bool IsReleasedVersion();

#endif /* REV_H */
