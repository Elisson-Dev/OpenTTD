/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file newgrf_stringmapping.h NewGRF string mapping definition. */

#ifndef NEWGRF_STRINGMAPPING_H
#define NEWGRF_STRINGMAPPING_H

#include "../strings_type.h"
#include "../newgrf_text_type.h"

/*
 * [ESTUDO - INTERFACE DE MAPEAMENTO ADIADO DE STRINGS E SOBRECARGA EM C++]
 * Este cabeçalho expõe a pequena API interna responsável por traduzir GRFStringIDs locais
 * de NewGRFs para StringIDs globais do OpenTTD ao término do carregamento (duas fases),
 * resolvendo referências adiantadas (forward references) entre Actions.
 *
 * Padrão de design de API em C++ ilustrado aqui:
 * - Sobrecarga ergonômica (function overloading) de AddStringForMapping(): oferece uma
 *   versão flexível que aceita qualquer callback via rvalue std::function<void(StringID)>&&
 *   (para lógica customizada de atribuição) e uma versão de conveniência para o caso mais
 *   frequente de escrita direta em um ponteiro StringID *target;
 * - Separação clara entre registro (AddStringForMapping) e efetivação (FinaliseStringMapping),
 *   mantendo os detalhes de armazenamento e tabelas de tradução encapsulados no .cpp.
 */

void AddStringForMapping(GRFStringID source, std::function<void(StringID)> &&func);
void AddStringForMapping(GRFStringID source, StringID *target);
void FinaliseStringMapping();

#endif /* NEWGRF_STRINGMAPPING_H */
