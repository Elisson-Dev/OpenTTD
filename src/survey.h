/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file survey.h Functions to survey the current game / system, for crashlog and network-survey. */

#ifndef SURVEY_H
#define SURVEY_H

/*
 * [ESTUDO - COMPOSICAO MODULAR DE TELEMETRIA JSON E ABSTRACAO EM TEMPO DE LINK]
 * Tanto o `CrashLog` (ao travar) quanto a pesquisa anonima opt-in do jogo
 * reutilizam estas funcoes independentes (`SurveyCompanies`, `SurveyCompiler`,
 * `SurveyGrfs`, `SurveySettings`, etc.), cada uma preenchendo sua propria secao
 * dentro do mesmo objeto `nlohmann::json &survey` passado por referencia.
 *
 * Repare no comentario de `SurveyOS`: a declaracao no `.h` e unica, mas a
 * implementacao e escolhida pelo sistema de build (CMake) conforme o sistema
 * operacional alvo (`os/unix/survey_unix.cpp`, `os/windows/survey_win.cpp`,
 * `os/macosx/survey_osx.cpp`) — polimorfismo em tempo de compilacao/linkagem!
 */
#include "3rdparty/nlohmann/json.hpp"

std::string SurveyMemoryToText(uint64_t memory);

void SurveyCompanies(nlohmann::json &survey);
void SurveyCompiler(nlohmann::json &survey);
void SurveyGameSession(nlohmann::json &survey);
void SurveyConfiguration(nlohmann::json &survey);
void SurveyFont(nlohmann::json &survey);
void SurveyGameScript(nlohmann::json &survey);
void SurveyGrfs(nlohmann::json &survey);
void SurveyLibraries(nlohmann::json &survey);
void SurveyPlugins(nlohmann::json &survey);
void SurveyOpenTTD(nlohmann::json &survey);
void SurveySettings(nlohmann::json &survey, bool skip_if_default);
void SurveyTimers(nlohmann::json &survey);

/* Defined in os/<os>/survey_<os>.cpp. */
void SurveyOS(nlohmann::json &json);

#endif /* SURVEY_H */
