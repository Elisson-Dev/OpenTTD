/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cpu.h Functions related to CPU specific instructions. */

#ifndef CPU_H
#define CPU_H

/*
 * [ESTUDO - DETECCAO DE RECURSOS DA CPU EM TEMPO DE EXECUCAO (CPUID / SIMD)]
 * Processadores x86/x64 modernos suportam conjuntos de instrucoes vetoriais
 * (SSE2, SSSE3, SSE4.1, AVX) que aceleram drasticamente os blitters graficos,
 * mas maquinas mais antigas nao possuem essas instrucoes.
 * `HasCPUIDFlag` consulta a instrucao de hardware `CPUID` em tempo de execucao
 * para que um unico executavel do OpenTTD escolha automaticamente o blitter
 * SIMD mais rapido suportado pela CPU do jogador, sem travar com "Illegal
 * Instruction" em CPUs antigas.
 */
/**
 * Check whether the current CPU has the given flag.
 * @param type  The type to be passing to cpuid (usually 1).
 * @param index The index in the returned info array.
 * @param bit   The bit index that needs to be set.
 * @return The value of the bit, or false when there is no CPUID or the type is not available.
 */
bool HasCPUIDFlag(uint type, uint index, uint bit);

#endif /* CPU_H */
