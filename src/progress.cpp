/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file progress.cpp Functions for modal progress windows. */

#include "stdafx.h"
#include "progress.h"

#include "safeguards.h"

/* [ESTUDO - REGRA DA DEFINICAO UNICA (ODR) E ESTADO MODAL DE PROGRESSO]
 * Unidade de traducao enxuta dedicada a armazenar o estado global que indica se
 * o OpenTTD esta executando uma operacao longa sob janela de progresso modal
 * (como geracao de mapa, carregamento de jogo salvo ou escaneamento de NewGRFs).
 * - Separacao declaracao/definicao (ODR): a variavel _in_modal_progress tem uma
 *   unica definicao aqui no .cpp, enquanto o cabecalho progress.h expoe o acesso
 *   controlado, evitando simbolos duplicados durante a ligacao (linking).
 * - Coordenacao do loop de eventos: durante o estado modal, subsistemas de
 *   renderizacao, entrada e rede adaptam seu comportamento para manter a barra
 *   de progresso responsiva sem processar comandos normais de simulacao.
 */

/** Are we in a modal progress or not? */
bool _in_modal_progress = false;

/**
 * Set the modal progress state.
 * @param state The new state; are we modal or not?
 */
void SetModalProgress(bool state)
{
	_in_modal_progress = state;
}
