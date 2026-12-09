/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file highscore.h Declaration of functions and types defined in highscore.h and highscore_gui.h. */

#ifndef HIGHSCORE_H
#define HIGHSCORE_H

#include "strings_type.h"
#include "company_type.h"
#include "settings_type.h"

/* [ESTUDO - TABELA DE RECORDES E COMPATIBILIDADE BINARIA]
 * Este cabecalho define o modelo de dados e a API publica do placar de recordes (HighScore)
 * no OpenTTD, separando a interface da implementacao grafica e de persistencia em disco.
 * Conceitos de C++ modernos em destaque:
 * 1) Type aliases com `using` (C++11+): `HighScores` e `HighScoresTable` combinam dois
 *    `std::array` aninhados para formar uma matriz 2D de tamanho fixo conhecido em tempo de
 *    compilacao, sem alocacao dinamica no heap e com acesso seguro por indice.
 * 2) Default member initializers: `title = INVALID_STRING_ID` e `score = 0` garantem que
 *    qualquer instancia de `HighScore` nasca em estado valido, evitando lixo de memoria.
 * 3) Contrato de serializacao: `uint16_t score` possui largura fixa exata (16 bits sem sinal)
 *    porque o formato binario do arquivo `hs.dat` depende desse tamanho; alterar o tipo
 *    quebraria a leitura de recordes salvos. `extern` declara a tabela global definida no .cpp.
 */
struct HighScore {
	std::string name; ///< The name of the company and president.
	StringID title = INVALID_STRING_ID; ///< NOSAVE, has troubles with changing string-numbers.
	uint16_t score = 0; ///< The score for this high score. Do NOT change type, will break hs.dat
};

using HighScores = std::array<HighScore, 5>; ///< Record 5 high scores
using HighScoresTable = std::array<HighScores, SP_HIGHSCORE_END>; ///< Record high score for each of the difficulty levels
extern HighScoresTable _highscore_table;

void SaveToHighScore();
void LoadFromHighScore();
int8_t SaveHighScoreValue(const Company *c);
int8_t SaveHighScoreValueNetwork();
StringID EndGameGetPerformanceTitleFromValue(uint value);
void ShowHighscoreTable(int difficulty = SP_CUSTOM, int8_t rank = -1);

#endif /* HIGHSCORE_H */
