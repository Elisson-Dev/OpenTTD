/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file network_survey.h Part of the network protocol handling opt-in survey. */

#ifndef NETWORK_SURVEY_H
#define NETWORK_SURVEY_H

#include <condition_variable>
#include <mutex>
#include "core/http.h"

/* [ESTUDO - CALLBACK HTTP, CONSTEXPR E PRIMITIVAS DE SINCRONIZAÇÃO]
 * Define `NetworkSurveyHandler`, responsável por orquestrar a pesquisa opcional de estatísticas
 * sobre o subsistema HTTP assíncrono do OpenTTD.
 * - Padrão Observer/Callback: herda de `HTTPCallback` e sobrescreve `OnFailure()`,
 *   `OnReceiveData()` (recebendo o buffer via `std::unique_ptr<char[]>`) e `IsCancelled()`.
 * - `enum class Reason : uint8_t`: enumerador aninhado fortemente tipado que identifica o
 *   gatilho da coleta (`Preview`, `Leave`, `Exit`, `Crash`) em apenas 1 byte.
 * - `static constexpr bool IsSurveyPossible()`: função avaliável em tempo de compilação,
 *   permitindo decisões estáticas com `if constexpr` na implementação.
 * - Primitivas de thread da STL: combina `std::mutex`, `std::atomic<bool>` e
 *   `std::condition_variable` para sincronizar o término do envio assíncrono em encerramentos.
 */

/**
 * Socket handler for the survey connection
 */
class NetworkSurveyHandler : public HTTPCallback {
protected:
	void OnFailure() override;
	void OnReceiveData(std::unique_ptr<char[]> data, size_t length) override;
	bool IsCancelled() const override { return false; }

public:
	/** Reason why the survey data is being sent. */
	enum class Reason : uint8_t {
		Preview, ///< User is previewing the survey result.
		Leave, ///< User is leaving the game (but not exiting the application).
		Exit, ///< User is exiting the application.
		Crash, ///< Game crashed.
	};

	void Transmit(Reason reason, bool blocking = false);
	std::string CreatePayload(Reason reason, bool for_preview = false);

	/**
	 * Check whether a survey is possible.
	 * @return \c true.
	 */
	static constexpr bool IsSurveyPossible()
	{
		return true;
	}

private:
	std::mutex mutex; ///< Mutex for the condition variable.
	std::atomic<bool> transmitted; ///< Whether the survey has been transmitted.
	std::condition_variable transmitted_cv; ///< Condition variable to inform changes to transmitted.
};

/** The handler for sending surveys for statistics. */
extern NetworkSurveyHandler _survey;

#endif /* NETWORK_SURVEY_H */
