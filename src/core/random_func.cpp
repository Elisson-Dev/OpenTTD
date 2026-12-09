/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file random_func.cpp Implementation of the pseudo random generator. */

/*
 * [ESTUDO - VISÃO GERAL DO ARQUIVO]
 * Implementa o algoritmo matemático do gerador pseudoaleatório determinístico (`Randomizer::Next`)
 * e também um gerador criptograficamente seguro dependente do sistema operacional (`RandomBytesWithFallback`)
 * usado para tokens/chaves de rede onde previsibilidade seria uma falha de segurança.
 */

#include "../stdafx.h"
#include "random_func.hpp"
#include "../debug.h"

#ifdef RANDOM_DEBUG
#include "../network/network.h"
#include "../network/network_server.h"
#include "../network/network_internal.h"
#include "../company_func.h"
#include "../timer/timer_game_economy.h"
#endif /* RANDOM_DEBUG */

#if defined(_WIN32)
#	include <windows.h>
#	include <bcrypt.h>
#elif defined(__APPLE__) || defined(__NetBSD__) || defined(__FreeBSD__)
/* No includes required. */
#elif defined(__GLIBC__) && ((__GLIBC__ > 2) || ((__GLIBC__ == 2) && (__GLIBC_MINOR__ >= 25)))
#	include <sys/random.h>
#elif defined(__EMSCRIPTEN__)
#	include <emscripten.h>
#endif

#include "../safeguards.h"

Randomizer _random, _interactive_random;

/*
 * [ESTUDO - O ALGORITMO DO PRNG E ROTAÇÃO DE BITS (std::rotr)]
 * Todo o estado aleatório do jogo cabe em apenas 2 inteiros de 32 bits (`state[0]` e `state[1]`, 8 bytes!).
 * - `std::rotr(x, k)` (C++20, cabeçalho `<bit>`): rotação circular de bits à direita ("rotate right").
 *   Diferente do deslocamento comum (`>>`), que descarta os bits que saem pela direita, `rotr` coloca
 *   esses bits de volta na extremidade esquerda, preservando toda a entropia!
 * - `^` é o operador XOR bit-a-bit; `0x1234567F` é uma constante mágica para misturar os bits.
 * Como só usa operações inteiras exatas de 32 bits, a sequência gerada é 100% idêntica em qualquer CPU!
 */
/**
 * Generate the next pseudo random number
 * @return the random number
 */
uint32_t Randomizer::Next()
{
	const uint32_t s = this->state[0];
	const uint32_t t = this->state[1];

	this->state[0] = s + std::rotr(t ^ 0x1234567F, 7) + 1;
	return this->state[1] = std::rotr(s, 3) - 1;
}

/**
 * (Re)set the state of the random number generator.
 * @param seed the new state
 */
void Randomizer::SetSeed(uint32_t seed)
{
	this->state[0] = seed;
	this->state[1] = seed;
}

/**
 * (Re)set the state of the random number generators.
 * @param seed the new state
 */
void SetRandomSeed(uint32_t seed)
{
	_random.SetSeed(seed);
	_interactive_random.SetSeed(seed * 0x1234567);
}

#ifdef RANDOM_DEBUG
uint32_t Random(const std::source_location location)
{
	if (_networking && (!_network_server || (NetworkClientSocket::IsValidID(0) && NetworkClientSocket::Get(0)->status != NetworkClientSocket::ClientStatus::Inactive))) {
		Debug(Facility::Random, Severity::Critical, "{:08x}; {:02x}; {:04x}; {:02x}; {}:{}", TimerGameEconomy::date, TimerGameEconomy::date_fract, _frame_counter, _current_company, location.file_name(), location.line());
	}

	return _random.Next();
}
#endif /* RANDOM_DEBUG */

/*
 * [ESTUDO - CÓDIGO MULTIPLATAFORMA (#if / #elif) E ALEATORIEDADE CRIPTOGRÁFICA]
 * Diferente de `Random()` (que PRECISA ser previsível/reproduzível), para segurança de rede e IDs únicos
 * precisamos de bytes verdadeiramente imprevisíveis fornecidos pelo sistema operacional:
 * - Windows: `BCryptGenRandom`
 * - macOS / BSD: `arc4random_buf`
 * - Linux (glibc >= 2.25): `getrandom`
 * - Navegador (WebAssembly / Emscripten): `window.crypto.getRandomValues` via JS inline (`EM_ASM_INT`)
 * Se nenhuma API existir (ou falhar), faz "fallback" para `InteractiveRandom()`.
 * Repare no truque da variável `static Severity severity` abaixo: na 1ª falha loga como `Critical`,
 * depois rebaixa para `Error` nas chamadas seguintes para não inundar o console!
 */
/**
 * Fill the given buffer with random bytes.
 *
 * This function will attempt to use a cryptographically-strong random
 * generator, but will fall back to a weaker random generator if none is
 * available.
 *
 * In the end, the buffer will always be filled with some form of random
 * bytes when this function returns.
 *
 * @param buf The buffer to fill with random bytes.
 */
void RandomBytesWithFallback(std::span<uint8_t> buf)
{
#if defined(_WIN32)
	auto res = BCryptGenRandom(nullptr, static_cast<PUCHAR>(buf.data()), static_cast<ULONG>(buf.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
	if (res >= 0) return;
#elif defined(__APPLE__) || defined(__NetBSD__) || defined(__FreeBSD__) || defined(__OpenBSD__)
	arc4random_buf(buf.data(), buf.size());
	return;
#elif defined(__GLIBC__) && ((__GLIBC__ > 2) || ((__GLIBC__ == 2) && (__GLIBC_MINOR__ >= 25)))
	auto res = getrandom(buf.data(), buf.size(), 0);
	if (res > 0 && static_cast<size_t>(res) == buf.size()) return;
#elif defined(__EMSCRIPTEN__)
	auto res = EM_ASM_INT({
		var buf = $0;
		var bytes = $1;

		var crypto = window.crypto;
		if (crypto === undefined || crypto.getRandomValues === undefined) {
			return -1;
		}

		crypto.getRandomValues(Module.HEAPU8.subarray(buf, buf + bytes));
		return 1;
	}, buf.data(), buf.size());
	if (res > 0) return;
#else
#	warning "No cryptographically-strong random generator available; using a fallback instead"
#endif

	static Severity severity = Severity::Critical;
	Debug(Facility::Misc, severity, "Cryptographically-strong random generator unavailable; using fallback");
	severity = Severity::Error;

	for (uint i = 0; i < buf.size(); i++) {
		buf[i] = static_cast<uint8_t>(InteractiveRandom());
	}
}
