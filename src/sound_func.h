/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file sound_func.h Functions related to sound. */

/*
 * [ESTUDO - ÁUDIO ESPACIAL (2D PANNING) VS SONS DE INTERFACE]
 * Esta pequena API pública separa claramente dois tipos de efeitos sonoros:
 * 1. **Sons posicionais no mundo (`SndPlayTileFx` e `SndPlayVehicleFx`)**:
 *    verificam se o tile ou veículo está visível na câmera atual, calculam a
 *    posição horizontal na tela (`pan` esquerda/direita) e a atenuação pelo
 *    nível de zoom antes de acionar `MxAllocateChannel()` / `MxSetChannelVolume()`;
 * 2. **Sons globais / UI (`SndPlayFx`, `SndClickBeep`, `SndConfirmBeep`)**:
 *    tocam centralizados independente de onde a câmera esteja no mapa.
 */

#ifndef SOUND_FUNC_H
#define SOUND_FUNC_H

#include "sound_type.h"
#include "vehicle_type.h"
#include "tile_type.h"

void ChangeSoundSet(int index);

void SndPlayTileFx(SoundID sound, TileIndex tile);
void SndPlayVehicleFx(SoundID sound, const Vehicle *v);
void SndPlayFx(SoundID sound);
void SndCopyToPool();

void SndClickBeep();
void SndConfirmBeep();

#endif /* SOUND_FUNC_H */
