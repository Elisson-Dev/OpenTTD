# OpenTTD

> **[ESTUDO — AVISO DE CÓPIA MODIFICADA PARA FINS DIDÁTICOS (GPLv2, Seção 2.a)]**
> - **Aviso de modificação e data:** Este repositório é uma **cópia derivada/anotada** do OpenTTD oficial, modificada em **2026-12-08** com a adição de comentários didáticos em Português (PT-BR) marcados com `[ESTUDO]` em **100% dos arquivos de código próprio em `src/`** (1.288 arquivos C/C++/ObjC++, excluindo `src/3rdparty/` e `src/table/`), além da criação do [GUIA_DE_ESTUDOS.md](./GUIA_DE_ESTUDOS.md). Nenhum código executável nem comentário/licença original foi alterado ou removido.
> - **Licença e garantia (GPLv2, Seções 1 e 2.b):** Em conformidade com [COPYING.md](./COPYING.md), toda esta obra derivada (incluindo os comentários didáticos adicionados e o guia de estudos) permanece licenciada sob a **GNU General Public License version 2.0**, distribuída **sem qualquer garantia**, preservando integralmente os créditos originais ([CREDITS.md](./CREDITS.md)), as licenças de terceiros listadas na seção 3.0 e o texto inalterado de [COPYING.md](./COPYING.md).
> - **Por onde começar a estudar:** Abra o [GUIA_DE_ESTUDOS.md](./GUIA_DE_ESTUDOS.md) (trilha progressiva com 314 itens / 300 etapas) ou busque diretamente por `git grep "\[ESTUDO"` no código-fonte.

## Table of contents

- 1.0) [About](#10-about)
    - 1.1) [Downloading OpenTTD](#11-downloading-openttd)
    - 1.2) [OpenTTD gameplay manual](#12-openttd-gameplay-manual)
    - 1.3) [Supported platforms](#13-supported-platforms)
    - 1.4) [Installing and running OpenTTD](#14-installing-and-running-openttd)
    - 1.5) [Add-on content / mods](#15-add-on-content--mods)
    - 1.6) [OpenTTD directories](#16-openttd-directories)
    - 1.7) [Compiling OpenTTD](#17-compiling-openttd)
- 2.0) [Contact and community](#20-contact-and-community)
    - 2.1) [Multiplayer games](#21-multiplayer-games)
    - 2.2) [Contributing to OpenTTD](#22-contributing-to-openttd)
    - 2.3) [Reporting bugs](#23-reporting-bugs)
    - 2.4) [Translating](#24-translating)
- 3.0) [Licensing](#30-licensing)
- 4.0) [Credits](#40-credits)

## 1.0) About

OpenTTD is a transport simulation game based upon the popular game Transport Tycoon Deluxe, written by Chris Sawyer.
It attempts to mimic the original game as closely as possible while extending it with new features.

OpenTTD is licensed under the GNU General Public License version 2.0, but includes some 3rd party software under different licenses.
See the section ["Licensing"](#30-licensing) below for details.

> **[ESTUDO — Arquitetura e Histórico]** O OpenTTD é um caso real de engenharia reversa limpa e evolução contínua em C++20/23 de um jogo clássico de 1995. Ao longo do código comentado em `src/`, você verá desde o loop principal (`src/openttd.cpp`) até o motor de simulação determinístico para multiplayer (*Lockstep*).

## 1.1) Downloading OpenTTD

OpenTTD can be downloaded for free from the [official OpenTTD website](https://www.openttd.org/).

Both 'stable' and 'nightly' versions are available for download:

- most people should choose the 'stable' version, as this has been more extensively tested
- the 'nightly' version includes the latest changes and features, but may sometimes be less reliable

OpenTTD is also available on [Steam](https://store.steampowered.com/app/1536610/OpenTTD/), [GOG.com](https://www.gog.com/game/openttd), and the [Microsoft Store](https://www.microsoft.com/p/openttd-official/9ncjg5rvrr1c). On some platforms OpenTTD will be available via your OS package manager or a similar service.

## 1.2) OpenTTD gameplay manual

OpenTTD has a [community-maintained wiki](https://wiki.openttd.org/), including a gameplay manual and tips.

## 1.3) Supported platforms

OpenTTD has been ported to several platforms and operating systems.

The currently supported platforms are:

- Linux (SDL (OpenGL and non-OpenGL))
- macOS (universal) (Cocoa)
- Windows (Win32 GDI / OpenGL)

Other platforms may also work (in particular various BSD systems), but we don't actively test or maintain these.

### 1.3.1) Legacy support

Platforms, languages and compilers change.
We'll keep support going on old platforms as long as someone is interested in supporting them, except where it means the project can't move forward to keep up with language and compiler features.

We guarantee that every revision of OpenTTD will be able to load savegames from every older revision (excepting where the savegame is corrupt).
Please report a bug if you find a save that doesn't load.

> **[ESTUDO — Portabilidade e Compatibilidade Retroativa no Código]** A camada multiplataforma vive em `src/os/` (Unix, Windows, macOS, Emscripten) e nos drivers abstratos (`src/video/`, `src/sound/`, `src/music/`). Já a garantia de carregar savegames de mais de 20 anos atrás está implementada em `src/saveload/` e nas tabelas legadas `src/saveload/compat/` via descritores declarativos versionados.

## 1.4) Installing and running OpenTTD

OpenTTD is usually straightforward to install, but for more help the wiki [includes an installation guide](https://wiki.openttd.org/en/Manual/Installation).

OpenTTD needs some additional graphics and sound files to run.

For some platforms these will be downloaded during the installation process if required.

For some platforms, you will need to refer to [the installation guide](https://wiki.openttd.org/en/Manual/Installation).

### 1.4.1) Free graphics and sound files

The free data files, split into OpenGFX for graphics, OpenSFX for sounds and
OpenMSX for music can be found at:

- [OpenGFX](https://www.openttd.org/downloads/opengfx-releases/latest)
- [OpenSFX](https://www.openttd.org/downloads/opensfx-releases/latest)
- [OpenMSX](https://www.openttd.org/downloads/openmsx-releases/latest)

Please follow the readme of these packages about the installation procedure.
The Windows installer can optionally download and install these packages.

> **[ESTUDO — Pacotes Base (`BaseMedia`)]** O carregamento, descoberta dentro de `.tar` e verificação MD5 dos pacotes OpenGFX, OpenSFX e OpenMSX são implementados via templates CRTP e *Type Traits* em `src/base_media_base.h`, `src/base_media_graphics.h` e `src/base_media_music.h`.

### 1.4.2) Original Transport Tycoon Deluxe graphics and sound files

If you want to play with the original Transport Tycoon Deluxe data files you have to copy the data files from the CD-ROM into the baseset/ directory.
It does not matter whether you copy them from the DOS or Windows version of Transport Tycoon Deluxe.
The Windows install can optionally copy these files.

You need to copy the following files:
- sample.cat
- trg1r.grf or TRG1.GRF
- trgcr.grf or TRGC.GRF
- trghr.grf or TRGH.GRF
- trgir.grf or TRGI.GRF
- trgtr.grf or TRGT.GRF

### 1.4.3) Original Transport Tycoon Deluxe music

If you want the Transport Tycoon Deluxe music, copy the appropriate files from the original game into the baseset folder.
- TTD for Windows: All files in the gm/ folder (gm_tt00.gm up to gm_tt21.gm)
- TTD for DOS: The GM.CAT file
- Transport Tycoon Original: The GM.CAT file, but rename it to GM-TTO.CAT

## 1.5) Add-on content / mods

OpenTTD features multiple types of add-on content, which modify gameplay in different ways.

Most types of add-on content can be downloaded within OpenTTD via the 'Check Online Content' button in the main menu.

Add-on content can also be installed manually, but that's more complicated; the [OpenTTD wiki](https://wiki.openttd.org/) may offer help with that, or the [OpenTTD directory structure guide](./docs/directory_structure.md).

### 1.5.1) Social Integration

OpenTTD has the ability to load plugins to integrate with Social Platforms like Steam, Discord, etc.

To enable such integration, the plugin for the specific platform has to be downloaded and stored in the `social_integration` folder.

See [OpenTTD's website](https://www.openttd.org), under Downloads, for what plugins are available.

> **[ESTUDO — Mods, BaNaNaS e Plugins Sociais no Código]**
> - **Conteúdo online (BaNaNaS):** cliente híbrido TCP/HTTP com grafo reverso de dependências em `src/network/network_content.h`.
> - **Mods (NewGRF) e Scripts:** motor modular em `src/newgrf/` e VM Squirrel sandboxed em `src/script/`, `src/ai/` e `src/game/`.
> - **Integração Social (GPLv2):** para manter o núcleo 100% livre (GPLv2) sem linkar SDKs proprietários (Steam/Discord/GOG), o jogo usa plugins carregados dinamicamente via `src/library_loader.h` e `src/social_integration.h`.

### 1.6) OpenTTD directories

OpenTTD uses its own directory structure to store game data, add-on content etc.

For more information, see the [directory structure guide](./docs/directory_structure.md).

### 1.7) Compiling OpenTTD

If you want to compile OpenTTD from source, instructions can be found in [COMPILING.md](./COMPILING.md).

## 2.0) Contact and Community

'Official' channels

- [OpenTTD website](https://www.openttd.org)
- [OpenTTD official Discord](https://discord.gg/openttd)
- IRC chat using #openttd on irc.oftc.net [more info about our irc channel](https://wiki.openttd.org/en/Development/IRC%20channel)
- [OpenTTD on Github](https://github.com/OpenTTD/) for code repositories and for reporting issues
- [forum.openttd.org](https://forum.openttd.org/) - the primary community forum site for discussing OpenTTD and related games
- [OpenTTD wiki](https://wiki.openttd.org/) community-maintained wiki, including topics like gameplay guide, detailed explanation of some game mechanics, how to use add-on content (mods) and much more

'Unofficial' channels

- the OpenTTD wiki has a [page listing OpenTTD communities](https://wiki.openttd.org/en/Community/Community) including some in languages other than English


### 2.1) Multiplayer games

You can play OpenTTD with others, either cooperatively or competitively.

See the [multiplayer documentation](./docs/multiplayer.md) for more details.

### 2.2) Contributing to OpenTTD

We welcome contributors to OpenTTD.  More information for contributors can be found in [CONTRIBUTING.md](./CONTRIBUTING.md)

### 2.3) Reporting bugs

Good bug reports are very helpful.  We have a [guide to reporting bugs](./CONTRIBUTING.md#bug-reports) to help with this.

Desyncs in multiplayer are complex to debug and report (some software development skils are required).
Instructions can be found in [debugging and reporting desyncs](./docs/debugging_desyncs.md).

> **[ESTUDO — Por que Desyncs Acontecem?]** No modelo *Deterministic Lockstep* (`src/network/`), apenas os comandos do jogador (`src/command.cpp`) trafegam pela rede, e cada máquina simula o mundo inteiro localmente. Por isso o código evita ponto flutuante na simulação (`src/core/math_func.cpp`), usa PRNG determinístico (`src/core/random_func.hpp`) e valida caches periodicamente (`src/debug.h`, `src/network/network_server.h`).

### 2.4) Translating

OpenTTD is translated into many languages.  Translations are added and updated via the [online translation tool](https://translator.openttd.org).

## 3.0) Licensing

OpenTTD is licensed under the GNU General Public License version 2.0.
For the complete license text, see the file '[COPYING.md](./COPYING.md)'.
This license applies to all files in this distribution, except as noted below.

The squirrel implementation in `src/3rdparty/squirrel` is licensed under the Zlib license.
See `src/3rdparty/squirrel/COPYRIGHT` for the complete license text.

The md5 implementation in `src/3rdparty/md5` is licensed under the Zlib license.
See the comments in the source files in `src/3rdparty/md5` for the complete license text.

The fmt implementation in `src/3rdparty/fmt` is licensed under the MIT license.
See `src/3rdparty/fmt/LICENSE.rst` for the complete license text.

The nlohmann json implementation in `src/3rdparty/nlohmann` is licensed under the MIT license.
See `src/3rdparty/nlohmann/LICENSE.MIT` for the complete license text.

The OpenGL API in `src/3rdparty/opengl` is licensed under the MIT license.
See `src/3rdparty/opengl/khrplatform.h` for the complete license text.

The catch2 implementation in `src/3rdparty/catch2` is licensed under the Boost Software License, Version 1.0.
See `src/3rdparty/catch2/LICENSE.txt` for the complete license text.

The icu scriptrun implementation in `src/3rdparty/icu` is licensed under the Unicode license.
See `src/3rdparty/icu/LICENSE` for the complete license text.

The monocypher implementation in `src/3rdparty/monocypher` is licensed under the 2-clause BSD and CC-0 license.
See `src/3rdparty/monocypher/LICENSE.md` for the complete license text.

The OpenTTD Social Integration API in `src/3rdparty/openttd_social_integration_api` is licensed under the MIT license.
See `src/3rdparty/openttd_social_integration_api/LICENSE` for the complete license text.

The atomic datatype support detection in `cmake/3rdparty/llvm/CheckAtomic.cmake` is licensed under the Apache 2.0 license.
See `cmake/3rdparty/llvm/LICENSE.txt` for the complete license text.

> **[ESTUDO — Respeito ao Licenciamento (`COPYING.md` e `3rdparty/`)]**
> - O texto da licença em [COPYING.md](./COPYING.md) **não foi modificado**, respeitando a cláusula *"changing it is not allowed"*.
> - As bibliotecas de terceiros em `src/3rdparty/` (Squirrel, MD5, `{fmt}`, nlohmann/json, OpenGL, Catch2, ICU, Monocypher, Social Integration API) mantêm integralmente seus arquivos originais e respectivas licenças (Zlib, MIT, Boost, Unicode, BSD-2/CC-0) sem modificações.
> - Todos os comentários `[ESTUDO]` adicionados neste repositório seguem a licença **GPLv2** do OpenTTD e não conferem endosso oficial do time upstream (OpenTTD Team).

## 4.0) Credits

See [CREDITS.md](./CREDITS.md)
