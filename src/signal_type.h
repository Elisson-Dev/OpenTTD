/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signal_type.h Types and classes related to signals. */

/*
 * [ESTUDO - DOMÍNIO FERROVIÁRIO & DESIGN DE TIPOS: Sinais de Bloco vs Caminho]
 * Sinais evitam que trens colidam nos trilhos. Repare como o OpenTTD separa
 * claramente **aparência**, **comportamento** e **estado** em 3 `enum class`
 * independentes (Princípio da Responsabilidade Única):
 * 1. `SignalVariant`: apenas o visual (luz elétrica moderna ou semáforo antigo);
 * 2. `SignalType`: a regra de controle de tráfego:
 *    - `Block` / `Entry` / `Exit` / `Combo`: sinais de **bloco** clássicos (só
 *      1 trem pode entrar na seção inteira entre sinais);
 *    - `Path` / `PathOneWay`: sinais de **caminho (PBS)** (vários trens podem
 *      cruzar o mesmo entroncamento ao mesmo tempo desde que suas rotas não se
 *      cruzem — veja `src/pbs.h`!).
 * 3. `SignalState`: `Red` ou `Green`. Leia a dica excelente no comentário
 *    original: mesmo havendo só 2 estados hoje, usar `enum class` em vez de
 *    `bool` deixa o código autoexplicativo (`SignalState::Red` vs `false`) e
 *    pronto para novos estados no futuro!
 */

#ifndef SIGNAL_TYPE_H
#define SIGNAL_TYPE_H

/** Variant of the signal, i.e. how does the signal look? */
enum class SignalVariant : uint8_t {
	Electric = 0, ///< Light signal.
	Semaphore = 1, ///< Old-fashioned semaphore signal.
	End, ///< End marker.
};


/** Type of signal, i.e. how does the signal behave? */
enum class SignalType : uint8_t {
	Block = 0, ///< block signal.
	Entry = 1, ///< presignal block entry.
	Exit = 2, ///< presignal block exit.
	Combo = 3, ///< presignal inter-block.
	Path = 4, ///< normal path signal.
	PathOneWay = 5, ///< no-entry path signal.
	End, ///< End marker.
};


/**
 * These are states in which a signal can be. Currently these are only two, so
 * simple boolean logic will do. But do try to compare to this enum instead of
 * normal boolean evaluation, since that will make future additions easier.
 */
enum class SignalState : uint8_t {
	Red = 0, ///< The signal is red
	Green = 1, ///< The signal is green
	End, ///< End marker.
};

#endif /* SIGNAL_TYPE_H */
