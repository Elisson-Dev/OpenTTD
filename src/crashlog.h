/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file crashlog.h Functions to be called to log a crash. */

#ifndef CRASHLOG_H
#define CRASHLOG_H

/*
 * [ESTUDO - CRASH HANDLER, NVI E ABSTRACAO DE SISTEMA OPERACIONAL]
 * Quando um programa C++ trava (ex.: acesso invalido de memoria / SIGSEGV ou
 * erro fatal), o sistema operacional normalmente o encerra na hora. A classe
 * abstrata `CrashLog` intercepta essa falha para salvar evidencias preciosas:
 * log textual/JSON, crash dump, savegame de emergencia e screenshot.
 *
 * Padrao NVI (Non-Virtual Interface) / Template Method:
 * - Os metodos publicos (`FillCrashLog`, `MakeCrashLog`, `WriteCrashLog`) sao
 *   comuns a todos os sistemas operacionais e coordenam o fluxo passo a passo.
 * - Os metodos privados virtuais puros (`= 0`) sao implementados por subclasses
 *   especificas de cada SO (Windows, Unix/Linux, macOS) para obter stacktrace
 *   e capturar sinais/excecoes nativos.
 */
#include "3rdparty/nlohmann/json.hpp"

/**
 * Helper class for creating crash logs.
 */
class CrashLog {
private:
	/** Error message coming from #FatalError(format, ...). */
	static std::string message;

	/**
	 * Convert system crash reason to JSON.
	 *
	 * @param survey The JSON object.
	 */
	virtual void SurveyCrash(nlohmann::json &survey) const = 0;

	/**
	 * Convert stacktrace to JSON.
	 *
	 * @param survey The JSON object.
	 */
	virtual void SurveyStacktrace(nlohmann::json &survey) const = 0;

	/**
	 * Execute the func() and return its value. If any exception / signal / crash happens,
	 * catch it and return false. This function should, in theory, never not return, even
	 * in the worst conditions.
	 *
	 * @param section_name The name of the section to be executed. Printed when a crash happens.
	 * @param func The function to call.
	 * @return true iff the function returned true.
	 */
	/*
	 * [ESTUDO - METODOS VIRTUAIS PUROS (= 0) E std::function COMO CALLBACK]
	 * `= 0` torna `CrashLog` uma classe abstrata: ela nao pode ser instanciada
	 * diretamente, exigindo que cada SO forneca sua subclasse concreta.
	 * Em `TryExecute`, `std::function<bool()> &&func` recebe uma funcao/lambda
	 * por referencia rvalue (`&&`, sem copia desnecessaria) e a executa dentro
	 * de uma protecao contra travamentos secundarios: se salvar o screenshot
	 * tambem travar, o jogo nao entra em loop infinito de crash e segue para a
	 * proxima secao do relatorio.
	 */
	virtual bool TryExecute(std::string_view section_name, std::function<bool()> &&func) = 0;

protected:
	std::string CreateFileName(std::string_view ext, bool with_dir = true) const;

public:
	/*
	 * [ESTUDO - DESTRUTOR VIRTUAL E METODOS STATIC DE INICIALIZACAO]
	 * `virtual ~CrashLog() = default;` e obrigatorio em classes base polimorficas
	 * para garantir que o destrutor da subclasse concreta seja chamado ao deletar
	 * via ponteiro de `CrashLog`. Ja `static` em `InitialiseCrashLog()` e
	 * `InitThread()` permite configurar os tratadores globais do processo e de
	 * cada nova thread sem precisar instanciar um objeto `CrashLog` antes de
	 * ocorrer um travamento real.
	 */
	/** Ensure the destructor of the sub classes are called as well. */
	virtual ~CrashLog() = default;

	nlohmann::json survey;
	std::string crashlog_filename;
	std::string crashdump_filename;
	std::string savegame_filename;
	std::string screenshot_filename;

	void FillCrashLog();
	void PrintCrashLog() const;

	bool WriteCrashLog();
	virtual bool WriteCrashDump();
	bool WriteSavegame();
	bool WriteScreenshot();

	void SendSurvey() const;

	void MakeCrashLog();

	/**
	 * Initialiser for crash logs; do the appropriate things so crashes are
	 * handled by our crash handler instead of returning straight to the OS.
	 * @note must be implemented by all implementers of CrashLog.
	 */
	static void InitialiseCrashLog();

	/**
	 * Prepare crash log handler for a newly started thread.
	 * @note must be implemented by all implementers of CrashLog.
	 */
	static void InitThread();

	static void SetErrorMessage(const std::string &message);
	static void AfterCrashLogCleanup();
};

#endif /* CRASHLOG_H */
