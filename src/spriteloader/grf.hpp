/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file grf.hpp Base for reading sprites from (New)GRFs. */

#ifndef SPRITELOADER_GRF_HPP
#define SPRITELOADER_GRF_HPP

#include "spriteloader.hpp"

/* [ESTUDO - POLIMORFISMO DE CARREGADORES E ENCAPSULAMENTO DE VERSAO DE CONTEINER]
 * Este cabecalho enxuto exemplifica o padrao Strategy/Adapter no subsistema
 * grafico do OpenTTD: SpriteLoaderGrf especializa a interface abstrata
 * SpriteLoader para decodificar sprites vindos de arquivos GRF/NewGRF.
 * - Estado minimo: guarda apenas container_ver (uint8_t, versao 1 ou 2 do
 *   formato de conteiner GRF), inicializado via lista de inicializacao no
 *   construtor.
 * - O especificador override em LoadSprite() faz o compilador checar que a
 *   assinatura bate com a classe base (incluindo parametros de saida por
 *   referencia como SpriteCollection & e ZoomLevels & para 8bpp/32bpp),
 *   mantendo o cache de sprites desacoplado dos detalhes binarios do formato.
 */

/** Sprite loader for graphics coming from a (New)GRF. */
class SpriteLoaderGrf : public SpriteLoader {
	uint8_t container_ver;
public:
	SpriteLoaderGrf(uint8_t container_ver) : container_ver(container_ver) {}
	ZoomLevels LoadSprite(SpriteLoader::SpriteCollection &sprite, SpriteFile &file, size_t file_pos, SpriteType sprite_type, bool load_32bpp, SpriteCacheCtrlFlags control_flags, ZoomLevels &avail_8bpp, ZoomLevels &avail_32bpp) override;
};

#endif /* SPRITELOADER_GRF_HPP */
