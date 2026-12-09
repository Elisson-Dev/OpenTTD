/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file signal_func.h Functions related to signals. */

/*
 * [ESTUDO - OTIMIZAÇÃO: Tabelas de Consulta (LUT) + Atualização em Lote (Buffer)]
 * Este arquivo demonstra duas técnicas clássicas de performance em jogos:
 * 1. **Lookup Tables (`TrackdirIndexArray<uint8_t>`)**: cada tile do mapa guarda
 *    os bits de sinais compactados (Etapa 1). Em vez de escrever `switch`es
 *    enormes para descobrir qual bit pertence a cada direção de trilho (`Trackdir`),
 *    `_signal_along_trackdir[trackdir]` resolve isso em **O(1)** (1 acesso de array)!
 *    Note também o `extern const` declarado DENTRO da função `inline`: limita a
 *    visibilidade do símbolo apenas àquele escopo;
 * 2. **Buffer de Atualização Diferida (`AddTrackToSignalBuffer` / `UpdateSignalsInBuffer`)**:
 *    ao construir ou remover vários trilhos seguidos, recalcular o bloco inteiro
 *    a cada tile desperdiçaria muita CPU. O jogo apenas "anota" os segmentos sujos
 *    no buffer e atualiza todos de uma vez ao final da operação!
 */

#ifndef SIGNAL_FUNC_H
#define SIGNAL_FUNC_H

#include "track_type.h"
#include "tile_type.h"
#include "direction_type.h"
#include "company_type.h"

/**
 * Maps a trackdir to the bit that stores its status in the map arrays, in the
 * direction along with the trackdir.
 * @param trackdir The track dir to consider.
 * @return Bitmask of the storage of the signal in the associated trackdir in the map array.
 */
inline uint8_t SignalAlongTrackdir(Trackdir trackdir)
{
	extern const TrackdirIndexArray<uint8_t> _signal_along_trackdir;
	return _signal_along_trackdir[trackdir];
}

/**
 * Maps a trackdir to the bit that stores its status in the map arrays, in the
 * direction against the trackdir.
 * @param trackdir The track dir to consider.
 * @return Bitmask of the storage of the signal in the associated trackdir in the map array.
 */
inline uint8_t SignalAgainstTrackdir(Trackdir trackdir)
{
	extern const TrackdirIndexArray<uint8_t> _signal_against_trackdir;
	return _signal_against_trackdir[trackdir];
}

/**
 * Maps a Track to the bits that store the status of the two signals that can
 * be present on the given track.
 * @param track The track to consider.
 * @return Bitmask of the storage of the signal in the associated track in the map array.
 */
inline uint8_t SignalOnTrack(Track track)
{
	extern const TrackIndexArray<uint8_t> _signal_on_track;
	return _signal_on_track[track];
}

/** State of the signal segment */
enum class SigSegState : uint8_t {
	Free, ///< Free and has no pre-signal exits or at least one green exit
	Full, ///< Occupied by a train
	Path, ///< Segment is a path segment
};

SigSegState UpdateSignalsOnSegment(TileIndex tile, DiagDirection side, Owner owner);
void SetSignalsOnBothDir(TileIndex tile, Track track, Owner owner);
void AddTrackToSignalBuffer(TileIndex tile, Track track, Owner owner);
void AddSideToSignalBuffer(TileIndex tile, DiagDirection side, Owner owner);
void UpdateSignalsInBuffer();

#endif /* SIGNAL_FUNC_H */
