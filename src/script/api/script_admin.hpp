/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file script_admin.hpp Everything to communicate with the AdminPort. */

#ifndef SCRIPT_ADMIN_HPP
#define SCRIPT_ADMIN_HPP

#include "script_object.hpp"

/* [ESTUDO - PONTE GAME SCRIPT -> ADMINPORT E TIPAGEM DINÂMICA SQUIRREL]
 * `ScriptAdmin` (`@api game`) permite que um GameScript envie dados estruturados para clientes
 * externos conectados ao AdminPort (como bots ou painéis de servidor), serializando uma tabela
 * Squirrel em JSON (limitada a 1450 bytes para caber com segurança em um pacote de rede).
 * Como C++ é estaticamente tipado e não possui um tipo nativo equivalente ao `table` dinâmico
 * de Squirrel, o código compilado usa `static SQInteger Send(HSQUIRRELVM vm)` para inspecionar
 * a pilha da VM em tempo de execução, enquanto o ramo `#else` (`DOXYGEN_API`) expõe a
 * assinatura intuitiva `static bool Send(table data)` na documentação oficial da API.
 */
/**
 * Class that handles communication with the AdminPort.
 * @api game
 */
class ScriptAdmin : public ScriptObject {
public:
#ifndef DOXYGEN_API
	/**
	 * Internal representation of the Send function.
	 */
	static SQInteger Send(HSQUIRRELVM vm);
#else
	/**
	 * Send information to the AdminPort. The information can be anything
	 *  as long as it isn't a class or instance thereof.
	 * @param data The information to send, in a table. For example: { param = "param" }.
	 * @return True if and only if the data was successfully converted to JSON
	 *  and send to the AdminPort.
	 * @note If the resulting JSON of your table is larger than 1450 bytes,
	 *   nothing will be sent (and false will be returned).
	 */
	static bool Send(table data);
#endif /* DOXYGEN_API */
};

#endif /* SCRIPT_ADMIN_HPP */
