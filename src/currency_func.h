/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file currency_func.h Functions to handle different currencies. */

#ifndef CURRENCY_FUNC_H
#define CURRENCY_FUNC_H

#include "currency_type.h"
#include "settings_type.h"

/* [ESTUDO - INTERFACE FUNCIONAL E REFERENCIAS CONSTANTES]
 * Seguindo a convenção arquitetural do OpenTTD de separar tipos (`*_type.h`) de funções
 * (`*_func.h`), este cabeçalho expõe a API pública para consulta e reinicialização das
 * moedas do jogo sem acoplar os chamadores aos detalhes de implementação de `currency.cpp`.
 * Observe o contraste de const-correctness nas funções `inline` de custo zero:
 * `GetCurrency()` retorna `const CurrencySpec &` (acesso somente leitura à moeda ativa,
 * evitando cópia da struct com `std::string`s), enquanto `GetCustomCurrency()` retorna
 * `CurrencySpec &` mutável para permitir que a tela de opções edite a moeda personalizada.
 * O `extern` compartilha a tabela global `_currency_specs` entre unidades de tradução e
 * `ResetCurrencies(bool preserve_custom = true)` usa argumento padrão para simplificar chamadas.
 */

extern EnumIndexArray<CurrencySpec, Currency, Currency::End> _currency_specs;

/**
 * Get the custom currency.
 * @return Reference to custom currency.
 */
inline CurrencySpec &GetCustomCurrency()
{
	return _currency_specs[Currency::Custom];
}

/**
 * Get the currently selected currency.
 * @return Read-only reference to the current currency.
 */
inline const CurrencySpec &GetCurrency()
{
	return _currency_specs[GetGameSettings().locale.currency];
}

Currencies GetMaskOfAllowedCurrencies();
void ResetCurrencies(bool preserve_custom = true);
Currency GetNewgrfCurrencyIdConverted(uint8_t grfcurr_id);

#endif /* CURRENCY_FUNC_H */
