/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file sprite_file_type.hpp Random Access File specialised for accessing sprites. */

#ifndef SPRITE_FILE_TYPE_HPP
#define SPRITE_FILE_TYPE_HPP

#include "../random_access_file_type.h"

/* [ESTUDO - ARQUIVO DE SPRITES E CLASSE NAO-COPIAVEL]
 * SpriteFile estende RandomAccessFile por heranca publica ("is-a") para
 * encapsular metadados especificos de arquivos GRF de graficos:
 * - palette_remap: indica se o arquivo usa paleta Windows que precisa ser
 *   remapeada para a paleta DOS interna do OpenTTD.
 * - container_version: versao do formato de conteiner GRF (v1 ou v2),
 *   detectada automaticamente na construcao.
 * - content_begin: deslocamento em bytes onde comecam os dados reais apos o
 *   cabecalho do conteiner.
 *
 * Em C++11+, marcar o construtor de copia e o operador de atribuicao como
 * "= delete" impede copias acidentais de um recurso de arquivo aberto, pois
 * dois objetos compartilhando o mesmo descritor causariam conflitos de leitura.
 * Os metodos marcados com "const" prometem ao compilador que nao alteram o
 * estado interno do objeto.
 */
/**
 * RandomAccessFile with some extra information specific for sprite files.
 * It automatically detects and stores the container version upload opening the file.
 */
class SpriteFile : public RandomAccessFile {
	bool palette_remap;     ///< Whether or not a remap of the palette is required for this file.
	uint8_t container_version; ///< Container format of the sprite file.
	size_t content_begin;   ///< The begin of the content of the sprite file, i.e. after the container metadata.
public:
	SpriteFile(const std::string &filename, Subdirectory subdir, bool palette_remap);
	SpriteFile(const SpriteFile&) = delete;
	void operator=(const SpriteFile&) = delete;

	/**
	 * Whether a palette remap is needed when loading sprites from this file.
	 * @return True when needed, otherwise false.
	 */
	bool NeedsPaletteRemap() const { return this->palette_remap; }

	/**
	 * Get the version number of container type used by the file.
	 * @return The version.
	 */
	uint8_t GetContainerVersion() const { return this->container_version; }

	/**
	 * Seek to the begin of the content, i.e. the position just after the container version has been determined.
	 */
	void SeekToBegin() { this->SeekTo(this->content_begin, SEEK_SET); }
};

#endif /* SPRITE_FILE_TYPE_HPP */
