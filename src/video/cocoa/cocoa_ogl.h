/*
 * This file is part of OpenTTD.
 * OpenTTD is free software; you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, version 2.
 * OpenTTD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details. You should have received a copy of the GNU General Public License along with OpenTTD. If not, see <https://www.gnu.org/licenses/old-licenses/gpl-2.0>.
 */

/** @file cocoa_ogl.h The Cocoa OpenGL video driver. */

#ifndef VIDEO_COCOA_OGL_H
#define VIDEO_COCOA_OGL_H

#include "cocoa_v.h"

/* [ESTUDO - CABECALHO OBJECTIVE-C++ DO DRIVER OPENGL NO MACOS (COCOA)]
 * Declara VideoDriver_CocoaOpenGL (subclasse de VideoDriver_Cocoa) e sua fabrica
 * FVideoDriver_CocoaOpenGL, ilustrando a ponte entre C++ moderno e Objective-C
 * usada nos arquivos .h/.mm do macOS.
 * Destaques tecnicos:
 * - Interoperabilidade Objective-C++: @class OTTD_OpenGLView faz declaracao
 *   avancada (forward declaration) de uma classe Objective-C, e AllocateDrawView()
 *   retorna NSView *, permitindo compor a hierarquia AppKit dentro de uma classe C++.
 * - Recursos de C++17: std::optional<std::string_view> para propagar erros em
 *   Start()/AllocateContext(), std::string_view para metadados sem copias, e
 *   CGLContextObj inicializado inline com nullptr.
 * - Prioridade de fabrica: FVideoDriver_CocoaOpenGL registra prioridade 9 e
 *   sobrescreve UsesHardwareAcceleration() retornando true para selecao automatica.
 */

@class OTTD_OpenGLView;

class VideoDriver_CocoaOpenGL : public VideoDriver_Cocoa {
	CGLContextObj gl_context = nullptr; ///< The OpenGL context.

	std::string driver_info; ///< Information string about selected driver.

	std::optional<std::string_view> AllocateContext(bool allow_software);

public:
	VideoDriver_CocoaOpenGL() : VideoDriver_Cocoa(true, true), driver_info(this->GetName()) {}

	std::optional<std::string_view> Start(const StringList &param) override;
	void Stop() override;

	bool HasEfficient8Bpp() const override { return true; }

	bool UseSystemCursor() override { return true; }

	void ClearSystemSprites() override;

	void PopulateSystemSprites() override;

	std::string_view GetName() const override { return "cocoa-opengl"; }

	std::string_view GetInfoString() const override { return this->driver_info; }

	void AllocateBackingStore(bool force = false) override;

protected:
	void Paint() override;

	void *GetVideoPointer() override;
	void ReleaseVideoPointer() override;

	NSView *AllocateDrawView() override;
};

class FVideoDriver_CocoaOpenGL : public DriverFactoryBase {
public:
	FVideoDriver_CocoaOpenGL() : DriverFactoryBase(Driver::Type::Video, 9, "cocoa-opengl", "Cocoa OpenGL Video Driver") {}
	std::unique_ptr<Driver> CreateInstance() const override { return std::make_unique<VideoDriver_CocoaOpenGL>(); }

protected:
	bool UsesHardwareAcceleration() const override { return true; }
};

#endif /* VIDEO_COCOA_OGL_H */
