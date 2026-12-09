/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signs.cpp Handling of signs. */

#include "stdafx.h"
#include "landscape.h"
#include "company_func.h"
#include "signs_base.h"
#include "signs_func.h"
#include "strings_func.h"
#include "core/pool_func.hpp"
#include "viewport_kdtree.h"

#include "table/strings.h"

#include "safeguards.h"

/* [ESTUDO - OBJECT POOL, DESTRUTOR RAII E INDICE ESPACIAL K-D TREE]
 * Este arquivo implementa o ciclo de vida das placas no mapa (`Sign`), sua indexacao
 * espacial na viewport e a regra de permissao de edicao por companhia.
 *
 * Conceitos de C++ e estruturas de dados em destaque:
 * - Object Pool (`SignPool _sign_pool` + `INSTANTIATE_POOL_METHODS(Sign)`): gerencia
 *   todas as placas em um pool indexado por ID compacto, evitando fragmentacao do heap.
 * - Destrutor `Sign::~Sign()` com guarda `CleaningPool()`: ao destruir uma placa durante
 *   o jogo fecha a janela de edicao associada; ao descarregar o mapa inteiro, pula esse
 *   trabalho para acelerar a limpeza.
 * - Arvore k-d (`_viewport_sign_kdtree`): `UpdateVirtCoord()` projeta coordenadas 3D do
 *   mapa em coordenadas 2D de tela (`RemapCoords`) e reindexa a placa na k-d tree para
 *   desenhar apenas placas visiveis na camera em tempo sublinear.
 */

/** Initialize the sign-pool */
SignPool _sign_pool("Sign");
INSTANTIATE_POOL_METHODS(Sign)

/** Destroy the sign */
Sign::~Sign()
{
	if (CleaningPool()) return;

	DeleteRenameSignWindow(this->index);
}

/**
 * Update the coordinate of one sign
 */
void Sign::UpdateVirtCoord()
{
	Point pt = RemapCoords(this->x, this->y, this->z);

	if (this->sign.kdtree_valid) _viewport_sign_kdtree.Remove(ViewportSignKdtreeItem::MakeSign(this->index));

	this->sign.UpdatePosition(pt.x, pt.y - 6 * ZOOM_BASE, GetString(STR_WHITE_SIGN, this->index));

	_viewport_sign_kdtree.Insert(ViewportSignKdtreeItem::MakeSign(this->index));
}

/** Update the coordinates of all signs */
void UpdateAllSignVirtCoords()
{
	for (Sign *si : Sign::Iterate()) {
		si->UpdateVirtCoord();
	}
}

/**
 * Check if the current company can rename or move a given sign.
 * @param *si The sign in question.
 * @return true if the sign can be renamed or moved, else false.
 */
bool CompanyCanEditSign(const Sign *si)
{
	if (si->owner == OWNER_DEITY && _current_company != OWNER_DEITY && _game_mode != GameMode::Editor) return false;
	return true;
}
