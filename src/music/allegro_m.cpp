/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file allegro_m.cpp Playing music via allegro. */

#ifdef WITH_ALLEGRO

#include "../stdafx.h"
#include "../debug.h"
#include "allegro_m.h"
#include "midifile.hpp"
#include <allegro.h>

#include "../safeguards.h"

/* [ESTUDO - DRIVER DE MUSICA ALLEGRO: MIDI, ESTADO GLOBAL E CICLO DE VIDA]
 * Papel arquitetural: reproduz a trilha sonora MIDI do OpenTTD usando o
 * sintetizador MIDI da biblioteca Allegro (`#ifdef WITH_ALLEGRO`).
 * - Ciclo de vida compartilhado: reutiliza `extern int _allegro_instance_count`
 *   para coordenar `install_allegro` e `allegro_exit` com os drivers de video e
 *   som do mesmo backend, evitando inicializar ou encerrar o Allegro duas vezes.
 * - Ponte de formato: `MidiFile::GetSMFFile(song)` converte os metadados
 *   (`MusicSongInfo`) no caminho de um arquivo Standard MIDI File; o ponteiro C
 *   `MIDI *_midi` e gerenciado manualmente com `destroy_midi` antes de recarregar
 *   ou parar para evitar vazamentos.
 * - Controle de playback: `play_midi(_midi, false)` desativa loop interno para
 *   o gerenciador de playlist controlar as faixas; `set_volume(-1, vol)` mantem
 *   o volume digital intacto (`-1`) e altera apenas o canal MIDI.
 */

static FMusicDriver_Allegro iFMusicDriver_Allegro;
static MIDI *_midi = nullptr;

/**
 * There are multiple modules that might be using Allegro and
 * Allegro can only be initiated once.
 */
extern int _allegro_instance_count;

std::optional<std::string_view> MusicDriver_Allegro::Start(const StringList &)
{
	if (_allegro_instance_count == 0 && install_allegro(SYSTEM_AUTODETECT, &errno, nullptr)) {
		Debug(Facility::Driver, Severity::Critical, "allegro: install_allegro failed '{}'", allegro_error);
		return "Failed to set up Allegro";
	}
	_allegro_instance_count++;

	/* Initialise the sound */
	if (install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, nullptr) != 0) {
		Debug(Facility::Driver, Severity::Critical, "allegro: install_sound failed '{}'", allegro_error);
		return "Failed to set up Allegro sound";
	}

	/* Okay, there's no soundcard */
	if (midi_card == MIDI_NONE) {
		Debug(Facility::Driver, Severity::Critical, "allegro: no midi card found");
		return "No sound card found";
	}

	return std::nullopt;
}

void MusicDriver_Allegro::Stop()
{
	if (_midi != nullptr) destroy_midi(_midi);
	_midi = nullptr;

	if (--_allegro_instance_count == 0) allegro_exit();
}

void MusicDriver_Allegro::PlaySong(const MusicSongInfo &song)
{
	std::string filename = MidiFile::GetSMFFile(song);

	if (_midi != nullptr) destroy_midi(_midi);
	if (!filename.empty()) {
		_midi = load_midi(filename.c_str());
		play_midi(_midi, false);
	} else {
		_midi = nullptr;
	}
}

void MusicDriver_Allegro::StopSong()
{
	stop_midi();
}

bool MusicDriver_Allegro::IsSongPlaying()
{
	return midi_pos >= 0;
}

void MusicDriver_Allegro::SetVolume(uint8_t vol)
{
	set_volume(-1, vol);
}

#endif /* WITH_ALLEGRO */
