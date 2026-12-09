/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file makeindexed.h Base for converting sprites from another source from 32bpp RGBA to indexed 8bpp. */

#ifndef SPRITELOADER_MAKEINDEXED_H
#define SPRITELOADER_MAKEINDEXED_H

#include "spriteloader.hpp"

/*
 * [ESTUDO - DECORATOR DE CARREGAMENTO DE SPRITES 32BPP PARA 8BPP]
 * Este cabecalho declara SpriteLoaderMakeIndexed, um adaptador/decorator que
 * herda da interface polimorfica SpriteLoader e encapsula uma referencia para
 * outro carregador (SpriteLoader &baseloader). Em vez de duplicar a logica de
 * leitura de arquivos GRF/PNG, ele delega a carga original ao baseloader e
 * converte sprites 32bpp RGBA em paleta indexada de 8bpp quando necessario.
 * Em C++, guardar uma referencia como membro obriga sua inicializacao na lista
 * de inicializacao do construtor e garante que o carregador base nunca seja
 * nulo durante o ciclo de vida do objeto. O especificador override assegura em
 * tempo de compilacao que a assinatura de LoadSprite coincide com a classe base.
 */
/** Sprite loader for converting graphics coming from another source. */
class SpriteLoaderMakeIndexed : public SpriteLoader {
	SpriteLoader &baseloader;
public:
	SpriteLoaderMakeIndexed(SpriteLoader &baseloader) : baseloader(baseloader) {}
	ZoomLevels LoadSprite(SpriteLoader::SpriteCollection &sprite, SpriteFile &file, size_t file_pos, SpriteType sprite_type, bool load_32bpp, SpriteCacheCtrlFlags control_flags, ZoomLevels &avail_8bpp, ZoomLevels &avail_32bpp) override;
};

#endif /* SPRITELOADER_MAKEINDEXED_H */
