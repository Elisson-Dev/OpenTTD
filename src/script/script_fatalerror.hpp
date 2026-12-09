/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_fatalerror.hpp The definition of Script_FatalError. */

/*
 * [ESTUDO - ARQUITETURA: Isolamento de Falhas de Scripts via Exceções C++]
 * No OpenTTD, scripts de IA (inteligência artificial) e GameScripts são escritos
 * por terceiros na linguagem Squirrel. Um bug em um script (ex: tentar executar
 * uma ação proibida ou estourar limites de segurança) NUNCA pode derrubar o jogo!
 *
 * Para isso, o motor lança (`throw`) um objeto `Script_FatalError`. O loop que
 * controla o script captura (`catch`) essa exceção, exibe a mensagem de erro na
 * janela de depuração de IA e encerra apenas aquela IA — mantendo a partida viva.
 *
 * Conceitos de C++ neste arquivo:
 * - Classe de exceção leve guardando uma `const std::string msg` imutável;
 * - Passagem e retorno por referência constante (`const std::string &`) para
 *   evitar cópias desnecessárias de texto na memória;
 * - Método marcado com `const` no final (`GetErrorMessage() const`), prometendo
 *   que não modifica nenhum campo do objeto.
 */

#ifndef SCRIPT_FATALERROR_HPP
#define SCRIPT_FATALERROR_HPP

/**
 * A throw-class that is given when the script made a fatal error.
 */
class Script_FatalError {
public:
	/**
	 * Creates a "fatal error" exception.
	 * @param msg The message describing the cause of the fatal error.
	 */
	Script_FatalError(const std::string &msg) :
		msg(msg)
	{}

	/**
	 * The error message associated with the fatal error.
	 * @return The error message.
	 */
	const std::string &GetErrorMessage() const { return msg; }

private:
	const std::string msg; ///< The error message.
};

#endif /* SCRIPT_FATALERROR_HPP */
