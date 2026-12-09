/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file 8bpp_simple.hpp Simple (and slow) 8 bpp blitter. */

#ifndef BLITTER_8BPP_SIMPLE_HPP
#define BLITTER_8BPP_SIMPLE_HPP

#include "8bpp_base.hpp"
#include "factory.hpp"

/* [ESTUDO - INTERFACE DO BLITTER 8BPP SIMPLES E FABRICA]
 * Define a classe concreta Blitter_8bppSimple e sua fabrica FBlitter_8bppSimple,
 * seguindo o padrao Strategy (familia de algoritmos de desenho trocaveis em
 * tempo de execucao sob a interface Blitter / Blitter_8bppBase).
 * Conceitos de C++ moderno aplicados:
 * - final na classe e override nos metodos virtuais (Draw, Encode, GetName)
 *   para checagem estatica de assinatura pelo compilador.
 * - std::string_view em GetName() para retorno sem alocacao de memoria.
 * - FBlitter_8bppSimple implementa o Factory Method retornando std::unique_ptr<Blitter>
 *   com std::make_unique, integrando-se ao registro global de blitters do motor.
 */

/** Most trivial 8bpp blitter. */
class Blitter_8bppSimple final : public Blitter_8bppBase {
public:
	void Draw(Blitter::BlitterParams *bp, BlitterMode mode, ZoomLevel zoom) override;
	Sprite *Encode(SpriteType sprite_type, const SpriteLoader::SpriteCollection &sprite, SpriteAllocator &allocator) override;

	std::string_view GetName() override { return "8bpp-simple"; }
};

/** Factory for the most trivial 8bpp blitter. */
class FBlitter_8bppSimple : public BlitterFactory {
public:
	FBlitter_8bppSimple() : BlitterFactory("8bpp-simple", "8bpp Simple Blitter (relative slow, but never wrong)") {}
	std::unique_ptr<Blitter> CreateInstance() override { return std::make_unique<Blitter_8bppSimple>(); }
};

#endif /* BLITTER_8BPP_SIMPLE_HPP */
