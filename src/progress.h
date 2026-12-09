/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file progress.h Functions related to modal progress. */

#ifndef PROGRESS_H
#define PROGRESS_H

/* [ESTUDO - FUNCAO INLINE COM DECLARACAO EXTERN LOCAL]
 * Este cabecalho fornece a interface publica para consultar e alterar o estado
 * de progresso modal do jogo, minimizando acoplamento e custo de chamada.
 * - extern dentro de funcao inline: declarar "extern bool _in_modal_progress"
 *   no escopo interno de HasModalProgress() evita expor a variavel global para
 *   modificacao acidental nos arquivos que incluem este header, ao mesmo tempo
 *   que permite ao compilador expandir (inline) a leitura booleana sem overhead.
 * - Encapsulamento funcional: apenas SetModalProgress() altera o estado,
 *   centralizando a escrita e facilitando rastreamento e depuracao.
 */

/**
 * Check if we are currently in a modal progress state.
 * @return Are we in the modal state?
 */
inline bool HasModalProgress()
{
	extern bool _in_modal_progress;
	return _in_modal_progress;
}

void SetModalProgress(bool state);

#endif /* PROGRESS_H */
