/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file dedicated_v.h Base for the dedicated video driver. */

#ifndef VIDEO_DEDICATED_H
#define VIDEO_DEDICATED_H

/*
 * [ESTUDO - DRIVER DE SERVIDOR DEDICADO E PRIORIDADE CONDICIONAL (`#ifdef DEDICATED`)]
 * Semelhante ao driver `null`, `VideoDriver_Dedicated` executa o jogo sem
 * interface grafica (`HasGUI() == false`), mas mantendo o ritmo de tempo real
 * da rede e aceitando comandos pelo terminal do servidor.
 *
 * Observe a compilacao condicional `#ifdef DEDICATED`:
 * - Em builds dedicados (sem SDL/OpenGL), `PRIORITY = 10` faz a fabrica
 *   selecionar este driver automaticamente como padrao.
 * - Em builds desktop normais, `PRIORITY = 0` deixa o driver grafico vencer,
 *   mas ainda permite iniciar um servidor dedicado pela linha de comando (`-D`).
 */
#include "video_driver.hpp"

/** The dedicated server video driver. */
class VideoDriver_Dedicated : public VideoDriver {
public:
	std::optional<std::string_view> Start(const StringList &param) override;

	void Stop() override;

	void MakeDirty(int left, int top, int width, int height) override;

	void MainLoop() override;

	bool ChangeResolution(int w, int h) override;

	bool ToggleFullscreen(bool fullscreen) override;
	std::string_view GetName() const override { return "dedicated"; }
	bool HasGUI() const override { return false; }
};

/** Factory for the dedicated server video driver. */
class FVideoDriver_Dedicated : public DriverFactoryBase {
public:
#ifdef DEDICATED
	/* Automatically select this dedicated driver when making a dedicated
	 * server build. */
	static const int PRIORITY = 10;
#else
	static const int PRIORITY = 0;
#endif
	FVideoDriver_Dedicated() : DriverFactoryBase(Driver::Type::Video, PRIORITY, "dedicated", "Dedicated Video Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<VideoDriver_Dedicated>(); }
};

#endif /* VIDEO_DEDICATED_H */
