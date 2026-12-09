/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_log.cpp Implementation of ScriptLog. */

#include "../../stdafx.h"
#include "script_log_types.hpp"
#include "script_log.hpp"
#include "../../debug.h"
#include "../../window_func.h"

#include "../../safeguards.h"

/* [ESTUDO - BUFFER CIRCULAR DE LOGS E SINCRONIZACAO COM A UI]
 * Implementa ScriptLog, encaminhando mensagens Info/Warning/Error dos scripts
 * para o historico interno da instancia e para o console de depuracao.
 * - Buffer limitado com std::deque: logdata (definido em script_log_types.hpp)
 *   mantem no maximo 400 linhas; ao atingir o teto, pop_front() descarta a
 *   entrada mais antiga em O(1) e emplace_back() constroi a nova no local.
 * - Sanitizacao de entrada: substr(0, message.find_first_of('\n')) trunca a
 *   mensagem na primeira quebra de linha, preservando o layout de uma linha
 *   por registro na janela de debug de scripts.
 * - Observador / InvalidateWindowClassesData: apos gravar a linha e emitir o
 *   Debug(...) com formatacao moderna ("{}"), invalida as janelas da classe
 *   WindowClass::ScriptDebug daquela empresa para redesenho assincrono na GUI.
 */

/* static */ void ScriptLog::Info(const std::string &message)
{
	ScriptLog::Log(ScriptLogTypes::LOG_INFO, message);
}

/* static */ void ScriptLog::Warning(const std::string &message)
{
	ScriptLog::Log(ScriptLogTypes::LOG_WARNING, message);
}

/* static */ void ScriptLog::Error(const std::string &message)
{
	ScriptLog::Log(ScriptLogTypes::LOG_ERROR, message);
}

/* static */ void ScriptLog::Log(ScriptLogTypes::ScriptLogType level, const std::string &message)
{
	ScriptLogTypes::LogData &logdata = ScriptObject::GetLogData();

	/* Limit the log to 400 lines. */
	if (logdata.size() >= 400U) logdata.pop_front();

	auto &line = logdata.emplace_back();
	line.type = level;

	/* Cut string after first \n */
	line.text = message.substr(0, message.find_first_of('\n'));

	char logc;

	switch (level) {
		case ScriptLogTypes::LOG_SQ_ERROR: logc = 'S'; break;
		case ScriptLogTypes::LOG_ERROR:    logc = 'E'; break;
		case ScriptLogTypes::LOG_SQ_INFO:  logc = 'P'; break;
		case ScriptLogTypes::LOG_WARNING:  logc = 'W'; break;
		case ScriptLogTypes::LOG_INFO:     logc = 'I'; break;
		default:                           logc = '?'; break;
	}

	/* Also still print to debug window */
	Debug(Facility::Script, static_cast<Severity>(level), "[{}] [{}] {}", ScriptObject::GetRootCompany(), logc, line.text);
	InvalidateWindowClassesData(WindowClass::ScriptDebug, ScriptObject::GetRootCompany());
}
