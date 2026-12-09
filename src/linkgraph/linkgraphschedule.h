/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file linkgraphschedule.h Declaration of link graph schedule used for cargo distribution. */

/*
 * [ESTUDO - ARQUITETURA: Escalonador de Jobs e Pipeline Stateless]
 * Enquanto `LinkGraph` guarda o grafo e `LinkGraphJob` executa um cálculo em
 * paralelo, `LinkGraphSchedule` é o **maestro (escalonador)** que decide:
 * - Qual grafo da fila (`schedule`) será disparado em uma nova thread (`SpawnNext`);
 * - Quando um job em execução (`running`) deve ser finalizado e seus fluxos
 *   aplicados às estações do jogo (`JoinNext`);
 * - Quando pausar o jogo automaticamente se uma thread ainda não terminou na
 *   data combinada (`StateGameLoop_LinkGraphPauseControl`, chamado no loop
 *   principal em `src/openttd.cpp` — Etapa 1!).
 *
 * Padrões de projeto clássicos em destaque neste arquivo:
 * 1. **Interface / Strategy (`ComponentHandler`)**: pipeline modular de 6 etapas;
 * 2. **Smart Pointers (`std::unique_ptr`)**: posse automática de objetos polimórficos;
 * 3. **Singleton (`static LinkGraphSchedule instance`)**: instância única global.
 */

#ifndef LINKGRAPHSCHEDULE_H
#define LINKGRAPHSCHEDULE_H

#include "linkgraph.h"

class LinkGraphJob;

/*
 * [ESTUDO - C++ OOP & CONCORRÊNCIA: Classe Abstrata Stateless (`ComponentHandler`)]
 * `virtual void Run(LinkGraphJob &job) const = 0;` é uma **função virtual pura**
 * (`= 0`): ela obriga cada etapa concreta do pipeline (ex: cálculo de demanda,
 * fluxo MCF, limpeza de fluxos antigos) a implementar seu próprio `Run`.
 *
 * Por que o método é marcado como `const`?
 * Porque um mesmo objeto `ComponentHandler` é chamado AO MESMO TEMPO por várias
 * threads diferentes (cada uma com seu próprio `LinkGraphJob`). Sendo `const`
 * (sem estado mutável interno — *stateless*), todas as threads podem compartilhar
 * os 6 handlers com segurança, sem precisar duplicá-los nem usar mutexes!
 */
/**
 * A handler doing "something" on a link graph component. It must not keep any
 * state as it is called concurrently from different threads.
 */
class ComponentHandler {
public:
	/** Ensure the destructor of the sub classes are called as well. */
	virtual ~ComponentHandler() = default;

	/**
	 * Run the handler. A link graph handler must not read or write any data
	 * outside the given component as that would create a potential desync.
	 * @param job Link graph component to run the handler on.
	 */
	virtual void Run(LinkGraphJob &job) const = 0;
};

/*
 * [ESTUDO - PADRÕES DE PROJETO: Singleton + `std::array<std::unique_ptr<...>, 6>`]
 * 1. **Singleton**: repare que o construtor `LinkGraphSchedule()` e o destrutor
 *    `~LinkGraphSchedule()` são `private`. Ninguém de fora pode criar outra
 *    instância — todo o jogo acessa a única instância global `LinkGraphSchedule::instance`.
 * 2. **RAII com `std::unique_ptr`**: `handlers` é um array de tamanho fixo (6)
 *    contendo ponteiros inteligentes exclusivos para a classe base `ComponentHandler`.
 *    Cada posição aponta para uma subclasse diferente da etapa do cálculo, e a
 *    memória é liberada automaticamente quando `LinkGraphSchedule` é destruído.
 * 3. **`SPAWN_JOIN_TICK = 21`**: todo dia do jogo, no tick 21 (escolhido por
 *    ser um tick "calmo"), o escalonador dispara ou integra jobs de forma
 *    100% previsível em todos os clientes.
 */
class LinkGraphSchedule {
private:
	LinkGraphSchedule();
	~LinkGraphSchedule();
	typedef std::list<LinkGraph *> GraphList;
	typedef std::list<LinkGraphJob *> JobList;
	friend SaveLoadTable GetLinkGraphScheduleDesc();

protected:
	std::array<std::unique_ptr<ComponentHandler>, 6> handlers{}; ///< Handlers to be run for each job.
	GraphList schedule;            ///< Queue for new jobs.
	JobList running;               ///< Currently running jobs.

public:
	/* This is a tick where not much else is happening, so a small lag might go unnoticed. */
	static const uint SPAWN_JOIN_TICK = 21; ///< Tick when jobs are spawned or joined every day.
	static LinkGraphSchedule instance;

	static void Run(LinkGraphJob *job);
	static void Clear();

	void SpawnNext();
	bool IsJoinWithUnfinishedJobDue() const;
	void JoinNext();
	void SpawnAll();
	void ShiftDates(TimerGameEconomy::Date interval);

	/**
	 * Queue a link graph for execution.
	 * @param lg Link graph to be queued.
	 */
	void Queue(LinkGraph *lg)
	{
		assert(LinkGraph::Get(lg->index) == lg);
		this->schedule.push_back(lg);
	}

	/**
	 * Remove a link graph from the execution queue.
	 * @param lg Link graph to be removed.
	 */
	void Dequeue(LinkGraph *lg) { this->schedule.remove(lg); }
};

/*
 * [ESTUDO - INTEGRAÇÃO COM O LOOP PRINCIPAL (Etapa 1)]
 * `StateGameLoop_LinkGraphPauseControl()` verifica a cada ciclo do jogo se há
 * algum job atrasado que já passou da sua `join_date`. Se houver, aciona
 * `PauseMode::LinkGraph` (pausando a simulação sem travar a interface) e,
 * assim que a thread trabalhadora termina, despausa automaticamente!
 */
void StateGameLoop_LinkGraphPauseControl();
void AfterLoad_LinkGraphPauseControl();

#endif /* LINKGRAPHSCHEDULE_H */
