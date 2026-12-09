/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file ai.hpp Base functions for all AIs. */

/*
 * [ESTUDO - ARQUITETURA: Padrão Facade (Fachada) com Classe Estática (`AI`)]
 * O restante do OpenTTD (loop principal, empresas, indústrias, veículos, GUI,
 * Save/Load) não precisa saber nada sobre `Squirrel`, `ScriptStorage`,
 * `AIScannerInfo` ou `AIInstance`.
 *
 * A classe `AI` atua como uma **Fachada (Facade)** composta inteiramente por
 * métodos e atributos `static` (não se cria objetos `AI` — chama-se direto
 * `AI::GameLoop()`, `AI::StartNew(c)`, `AI::NewEvent(...)`, etc.):
 * - `AI::GameLoop()` é chamado a cada tick em `StateGameLoop()` (`src/openttd.cpp`)
 *   para avançar todas as empresas controladas por IA;
 * - `AI::NewEvent()` e `AI::BroadcastNewEvent()` implementam um sistema de
 *   notificação de eventos (veículo quebrado, nova indústria, oferta de subsídio);
 * - `AI::GetScannerInfo()` descobre scripts de IA instalados no disco / BaNaNaS.
 */

#ifndef AI_HPP
#define AI_HPP

#include "../script/api/script_event.hpp"
#include "ai_scanner.hpp"

/**
 * Main AI class. Contains all functions needed to start, stop, save and load AIs.
 */
class AI {
public:
	/**
	 * Is it possible to start a new AI company?
	 * @return True if a new AI company can be started.
	 */
	static bool CanStartNew();

	/**
	 * Start a new AI company.
	 * @param company At which slot the AI company should start.
	 */
	static void StartNew(CompanyID company);

	/**
	 * Called every game-tick to let AIs do something.
	 */
	static void GameLoop();

	/**
	 * Get the current AI tick.
	 * @return The tick number.
	 */
	static uint GetTick();

	/**
	 * Stop a company to be controlled by an AI.
	 * @param company The company from which the AI needs to detach.
	 * @pre Company::IsValidAiID(company)
	 */
	static void Stop(CompanyID company);

	/**
	 * Suspend the AI and then pause execution of the script. The script
	 * will not be resumed from its suspended state until the script has
	 * been unpaused.
	 * @param company The company for which the AI should be paused.
	 * @pre Company::IsValidAiID(company)
	 */
	static void Pause(CompanyID company);

	/**
	 * Resume execution of the AI. This function will not actually execute
	 * the script, but set a flag so that the script is executed my the usual
	 * mechanism that executes the script.
	 * @param company The company for which the AI should be unpaused.
	 * @pre Company::IsValidAiID(company)
	 */
	static void Unpause(CompanyID company);

	/**
	 * Checks if the AI is paused.
	 * @param company The company for which to check if the AI is paused.
	 * @pre Company::IsValidAiID(company)
	 * @return true if the AI is paused, otherwise false.
	 */
	static bool IsPaused(CompanyID company);

	/**
	 * Kill any and all AIs we manage.
	 */
	static void KillAll();

	/**
	 * Initialize the AI system.
	 */
	static void Initialize();

	/**
	 * Uninitialize the AI system
	 * @param keepConfig Should we keep AIConfigs, or can we free that memory?
	 */
	static void Uninitialize(bool keepConfig);

	/**
	 * Reset all AIConfigs, and make them reload their AIInfo.
	 * If the AIInfo could no longer be found, an error is reported to the user.
	 */
	static void ResetConfig();

	/*
	 * [ESTUDO - EVENT-DRIVEN: Entrega de Eventos Direcionada vs Broadcast]
	 * Em vez de a IA precisar varrer o mapa inteiro a cada tick procurando o que
	 * mudou, o motor empurra eventos na fila (`ScriptEventQueue`) da IA:
	 * - `NewEvent(company, event)`: envia para UMA empresa específica (ex: "seu
	 *   trem X ficou sem lucro" ou "sua estação foi destruída");
	 * - `BroadcastNewEvent(event, skip_company)`: envia para TODAS as IAs ativas
	 *   (ex: "nova indústria construída"), com um parâmetro opcional com valor
	 *   padrão (`= CompanyID::Invalid()`) para pular uma empresa se desejado.
	 */
	/**
	 * Queue a new event for an AI.
	 * @param company The company to receive the event.
	 * @param event The event.
	 */
	static void NewEvent(CompanyID company, ScriptEvent *event);

	/**
	 * Broadcast a new event to all active AIs.
	 * @param event The event to broadcast.
	 * @param skip_company The optional company not to send the event to.
	 */
	static void BroadcastNewEvent(ScriptEvent *event, CompanyID skip_company = CompanyID::Invalid());

	/**
	 * Save data from an AI to a savegame.
	 * @param company To company to save.
	 */
	static void Save(CompanyID company);

	/*
	 * [ESTUDO - C++ STL: Iterador de Saída (`std::back_insert_iterator<std::string>`)]
	 * Em vez de retornar uma `std::string` nova (fazendo alocação extra),
	 * `GetConsoleList` recebe um `std::back_insert_iterator<std::string>`: um
	 * iterador adaptador da STL que, toda vez que recebe um caractere (`*it = ch`),
	 * chama `.push_back(ch)` na string de destino. Padrão muito usado em algoritmos
	 * genéricos da biblioteca padrão C++.
	 */
	/** @copydoc ScriptScanner::GetConsoleList */
	static void GetConsoleList(std::back_insert_iterator<std::string> &output_iterator, bool newest_only);
	/** @copydoc ScriptScanner::GetConsoleList */
	static void GetConsoleLibraryList(std::back_insert_iterator<std::string> &output_iterator, bool newest_only);
	/** @copydoc ScriptScanner::GetInfoList */
	static const ScriptInfoList *GetInfoList();
	/** @copydoc ScriptScanner::GetUniqueInfoList */
	static const ScriptInfoList *GetUniqueInfoList();
	/** @copydoc ScriptConfig::FindInfo */
	static class AIInfo *FindInfo(const std::string &name, int version, bool force_exact_match);
	/** @copydoc ScriptInstance::FindLibrary */
	static class AILibrary *FindLibrary(const std::string &library, int version);

	/**
	 * Rescans all searchpaths for available AIs. If a used AI is no longer
	 * found it is removed from the config.
	 */
	static void Rescan();

	/** Gets the ScriptScanner instance that is used to find AIs */
	static AIScannerInfo *GetScannerInfo();
	/** Gets the ScriptScanner instance that is used to find AI Libraries */
	static AIScannerLibrary *GetScannerLibrary();

	/** Wrapper function for AIScanner::HasAI */
	static bool HasAI(const ContentInfo &ci, bool md5sum);
	static bool HasAILibrary(const ContentInfo &ci, bool md5sum);
/*
 * [ESTUDO - C++: Atributos Estáticos Privados (`static` dentro de `class`)]
 * Membros `static` pertencem à CLASSE inteira (existe apenas UMA cópia na
 * memória para todo o programa), e não a instâncias individuais.
 * Como `scanner_info` e `scanner_library` são `std::unique_ptr`, a memória dos
 * escaneadores de IA é liberada automaticamente no encerramento do programa.
 */
private:
	static uint frame_counter; ///< Tick counter for the AI code
	static std::unique_ptr<AIScannerInfo> scanner_info; ///< ScriptScanner instance that is used to find AIs
	static std::unique_ptr<AIScannerLibrary> scanner_library; ///< ScriptScanner instance that is used to find AI Libraries
};

#endif /* AI_HPP */
