# Guia de Estudos — OpenTTD em C++ Moderno (PT-BR)

Bem-vindo(a)! Este repositório do **OpenTTD** foi anotado com comentários didáticos em **Português (PT-BR)** pensados para quem está aprendendo **C++** e **arquitetura de jogos / engenharia de software** em um projeto real de produção.

> **Garantia de integridade:** nenhum código executável ou comentário original (licença / Doxygen) foi removido ou alterado. Todos os blocos didáticos adicionados começam com a marca `[ESTUDO` para você diferenciá-los facilmente dos comentários originais em inglês.

---

## Como estudar este repositório

### 1. Encontrando todos os comentários didáticos
No terminal, na raiz do projeto, você pode listar ou buscar blocos específicos:

```bash
# Listar todos os arquivos comentados
git grep -l "\[ESTUDO"

# Buscar um tema específico (ex.: RAII, CRTP, mutex, A*, bitmap)
git grep -n -i "RAII" -- src/
git grep -n -i "CRTP" -- src/
```

### 2. Dica de leitura
Leia sempre o cabeçalho `[ESTUDO - VISÃO GERAL DO ARQUIVO]` no topo de cada arquivo antes de descer para as funções. Em C++, arquivos `*_type.h` trazem os tipos/constantes, `*_base.h` trazem as classes principais, `*_func.h` trazem as funções auxiliares e `*.cpp` trazem a implementação.

---

## Mapa Visual da Arquitetura do OpenTTD

```mermaid
flowchart TD
    Main["Entrada do SO (src/os/unix/unix_main.cpp)"] --> OttdMain["openttd_main() (src/openttd.cpp)"]
    OttdMain --> Drivers["Drivers & Factories (src/driver.h, src/blitter/, src/sound/, src/music/)"]
    OttdMain --> Video["VideoDriver::MainLoop() (src/video/video_driver.hpp)"]
    Drivers --> Audio["Mixer PCM Lock-Free & MIDI (src/mixer.cpp, src/music/midifile.hpp)"]

    Video -->|"Thread de Vídeo (60+ FPS)"| GUI["Janelas, Widgets & Dirty Blocks (window_gui.h, widget_type.h, gfx_func.h)"]
    GUI --> Viewport["Viewport 2.5D, Zoom & Projeção Isométrica (viewport_func.h, landscape.h)"]
    GUI --> Blitter["Blitter 8bpp/32bpp & SpriteCache LRU"]
    GUI --> I18n["Strings UTF-8 & i18n (utf8.hpp, strings_type.h, strings_func.h)"]

    Video -->|"Thread do Jogo (~37 ticks/s)"| GameLoop["GameLoop() (src/openttd.cpp)"]
    GameLoop -->|"Singleplayer"| StateLoop["StateGameLoop()"]
    GameLoop -->|"Multiplayer Lockstep"| Net["NetworkGameLoop() (src/network/)"]
    Net --> StateLoop

    GUI -->|"Ações do Jogador"| Cmd["Sistema de Comandos (command_func.h / command.cpp)"]
    Cmd -->|"Multiplayer"| Net
    Cmd -->|"Execução Determinística"| StateLoop

    StateLoop --> World["Mundo Vivo: Mapa/Tiles, Pools, Empresas, Economia, Cargas, Veículos, Cidades, Estações, Indústrias"]
    World --> GenWorld["Geração Procedural TGP / Perlin (src/genworld.h, src/tgp.cpp)"]
    World --> LinkGraph["LinkGraph / CargoDist Paralelo (src/linkgraph/)"]
    World --> Scripts["Scripts & IA: Squirrel VM Sandbox (src/script/, src/ai/)"]
    World --> NewGRF["Mods NewGRF: Callbacks & AST SpriteGroup (src/newgrf*.h)"]
    World --> PF["Pathfinding A* / Dijkstra & PBS (src/pathfinder/yapf/, src/pbs.h, src/signal_func.h)"]
    World --> Orders["Ordens Compartilhadas & Horários (src/order_type.h, src/order_base.h)"]
    World --> Random["PRNG Determinístico (src/core/random_func.hpp)"]
    World --> SaveLoad["Save/Load Versionado & Filtros (src/saveload/)"]
```

---

## Trilha Progressiva por Nível de C++

Se você está começando em C++, siga esta ordem gradual de complexidade:

### Nível 1 — Fundamentos de C++ e Estrutura de um Jogo
1. `src/os/unix/unix_main.cpp` — `main(argc, argv)`, `#include`, `std::vector`, `std::string_view`, `nullptr`.
2. `src/openttd.h` — *include guards* (`#ifndef`), `enum class`, `using`, `struct`, `extern`, `std::optional`, `std::span`.
3. `src/map_type.h` e `src/tile_type.h` — `typedef`, `constexpr`, potências de 2 com `<<`, *Strong Typedefs*.
4. `src/map_func.h` e `src/map.cpp` — arrays compactos 1D para mapas 2D, operações bit-a-bit (`&`, `>>`, `<<`), `static_cast`, métricas de distância.
5. `src/tile_map.h` e `src/tile_map.cpp` — empacotamento de bits (`GB`/`SB`), `std::tuple`, ponteiro de saída opcional (`int *h = nullptr`).
6. `src/timer/timer_game_tick.h` e `src/timer/timer_game_tick.cpp` — `class` vs `struct`, `static`, `operator<=>` (C++20), `assert`.

### Nível 2 — Orientação a Objetos, Memória (RAII) e Estruturas de Dados
7. `src/core/backup_type.hpp` — padrão **RAII** em sua forma mais pura (`Backup` e `AutoRestoreBackup`), referências (`T &`) e `= delete`.
8. `src/core/pool_type.hpp`, `src/core/pool_func.hpp` e `src/core/pool_func.cpp` — pools de memória, herança abstrata (`virtual ~PoolBase()`, `= 0`), bitmaps de ocupação, *placement new* e *free list* intrusiva.
9. `src/company_type.h`, `src/company_base.h`, `src/company_func.h` — herança múltipla separando dados salvos vs caches em RAM (`NOSAVE`), `std::array`, `std::accumulate`.
10. `src/economy_type.h`, `src/economy_base.h`, `src/economy_func.h` — dinheiro inteiro seguro (`OverflowSafeInt64`), ponto fixo (`<< 16`) e arredondamento probabilístico.
11. `src/cargopacket.h` — `std::list` vs `MultiMap`, visibilidade `protected` e vetor anti-exploit de distância.
12. `src/vehicle_type.h`, `src/vehicle_base.h`, `src/vehicle_func.h` — polimorfismo clássico (`virtual Tick()`), listas duplamente encadeadas intrusivas, `Vehicle **`, `mutable`, `union`, `std::default_sentinel_t`.
13. `src/town_type.h`, `src/town.h`, `src/station_type.h`, `src/base_station_base.h`, `src/station_base.h`, `src/industrytype.h`, `src/industry.h` — busca binária C++20 (`std::ranges::lower_bound`), janela deslizante em bitmap, amostragem ponderada (`FlowStat`), *Lazy Allocation* (`std::unique_ptr`), `final` e padrão **Type Object / Flyweight**.
14. `src/signal_type.h`, `src/signal_func.h`, `src/pbs.h`, `src/order_type.h`, `src/order_func.h`, `src/order_base.h` — sinais de bloco/caminho (PBS com reserva granular de `TrackBits`), *Lookup Tables* em O(1), buffer de atualização em lote, bit-packing encapsulado em `Order`, listas de ordens compartilhadas (`OrderList`), proteção de invariantes com `std::span` e proteção contra loops em ordens condicionais.

### Nível 3 — Algoritmos, C++20 Avançado, Arquitetura e Concorrência
15. `src/openttd.cpp` — ciclo de vida completo, máquina de estados (`SwitchToMode`), `std::unique_ptr`, lambdas e `StateGameLoop()`.
16. `src/command_type.h`, `src/command_func.h`, `src/command.cpp` — padrão **Command** em 2 fases (teste + execução), `if constexpr`, *fold expressions*, `std::apply` e tabelas `constexpr`.
17. `src/core/random_func.hpp` e `src/core/random_func.cpp` — determinismo multiplayer, `std::source_location`, `std::rotr` e código multiplataforma (`#if defined(...)`).
18. `src/core/strong_typedef_type.hpp` e `src/core/enum_type.hpp` — mixins variádicos, **CRTP**, SFINAE (`std::enable_if_t`), `std::hash` (*functor*) e `EnumIndexArray`.
19. `src/pathfinder/pathfinder_type.h`, `src/pathfinder/pathfinder_func.h`, `src/pathfinder/yapf/*` — algoritmo **A\*** e **Dijkstra**, `std::deque` + `HashTable` + `CBinaryHeapT`, **Policy-Based Design**, distância Octil e compressão de segmentos.
20. `src/window_type.h`, `src/window_func.h`, `src/window_gui.h`, `src/widget_type.h`, `src/widgets/intro_widget.h`, `src/intro_gui.cpp` — GUI orientada a eventos, padrão **Composite**, layout em 2 passagens, *Tagged Union*, exclusão diferida e `std::regex`.
21. `src/saveload/*` — serialização versionada (20+ anos de compatibilidade), padrão **Decorator** (`std::shared_ptr`), `[[noreturn]]`, reflexão manual com `+[]` e *type erasure*.
22. `src/driver.h`, `src/video/video_driver.hpp`, `src/blitter/*`, `src/gfx_type.h`, `src/gfx_func.h`, `src/spritecache.h` — **Abstract Factory**, `std::thread`/`std::mutex`/`std::lock_guard` (padrão *swap* sob mutex), *Dirty Blocks*, `std::endian`, `std::variant` e cache **LRU**.
23. `src/network/*` — multiplayer **Deterministic Lockstep**, *framing* TCP não-bloqueante, transferência *zero-copy* com `std::span`, DNS assíncrono em thread e segurança de rede.
24. `src/genworld.h`, `src/tgp.h`, `src/tgp.cpp` — geração procedural de terrenos (TerraGenesis Perlin), aritmética de ponto fixo, grade 2D achatada, histograma do nível do mar com aritmética de ponteiros, interpolação bilinear, lambdas e suavização de encostas em 2 passagens O(N).
25. `src/linkgraph/*` — grafos direcionados de distribuição de carga (CargoDist), busca binária com `operator<=>`, paralelismo determinístico com **snapshot imutável** (`std::thread`, `std::atomic` com `acquire`/`release`, `join_date`), interface *stateless* (`ComponentHandler`) e Singleton.
26. `src/script/*` e `src/ai/*` — embedding de linguagem de script (**Squirrel VM**), multitarefa cooperativa via exceções (`Script_Suspend`, `Script_FatalError`), sandbox de CPU (orçamento de opcodes) e memória (`ScriptAllocatorScope` RAII), FFI/binding com templates (`DefSQClass`), `std::variant`, **Template Method** (`ScriptInstance` -> `AIInstance`) e **Facade** (`AI`).
27. `src/newgrf_type.h`, `src/newgrf_config.h`, `src/newgrf.h`, `src/newgrf_callbacks.h`, `src/newgrf_storage.h`, `src/newgrf_spritegroup.h` — motor de mods **NewGRF**, integridade via MD5, carregador em 6 fases + tabelas de tradução entre mods, registradores com **Copy-on-Write** e limpeza em O(1) via contador de geração (`init_key`), cláusula `requires` (C++20), padrão **Interpreter / AST** (`SpriteGroup`), `std::variant` + `std::monostate` + `std::get_if`, *perfect forwarding* e herança de construtores.
28. `src/mixer.h`, `src/mixer.cpp`, `src/sound_type.h`, `src/sound_func.h`, `src/sound/sound_driver.hpp`, `src/music/music_driver.hpp`, `src/music/midifile.hpp` — áudio digital PCM em tempo real, concorrência **lock-free** com bitmasks atômicas (`fetch_or`/`fetch_and`), `std::byte`, reamostragem em ponto fixo 16.16 (`RateConversion<T>`), psicoacústica (curva cúbica `x^3` e pan senoidal), padrão **Null Object** e parser de partituras MIDI.
29. `src/core/utf8.hpp`, `src/string_type.h`, `src/string_base.h`, `src/string_func.h`, `src/strings_type.h`, `src/strings_func.h` — decodificação UTF-8 e pares substitutos UTF-16, iterador bidirecional customizado (`Utf8View::iterator`), *grapheme clusters*, busca heterogênea sem alocação (`is_transparent`), sobrecarga *move-aware* (`std::string &&`), `EncodedString` para tradução adiada no multiplayer, `MakeParameters` com `std::array` na stack via templates variádicos (`sizeof...(args)`) e detecção automática de glifos ausentes.
30. `src/fileio_type.h`, `src/fileio_func.h`, `src/ini_type.h`, `src/console_type.h`, `src/console_func.h`, `src/console_internal.h` — `FileHandle` RAII com `AutoRelease<FILE, fclose>` + `std::optional` + `operator bool() = delete`, sistema de arquivos virtual com `.tar` transparente e herança privada (`TarScanner`), parser `.ini` preservando comentários em `std::list`, `fmt::format_string` validado na compilação e idioma *Construct-on-First-Use* no registro do console.
31. `src/tests/test_main.cpp`, `src/tests/mock_environment.h`, `src/tests/bitmath_func.cpp`, `src/tests/overflowsafe_type.cpp`, `src/tests/math_func.cpp`, `src/tests/tilearea.cpp`, `src/tests/utf8.cpp` — testes unitários automatizados com **Catch2** (`TEST_CASE`, `REQUIRE` vs `CHECK`), **Mocks** com *Meyers' Singleton*, lambdas genéricas (`auto`), análise de valores limite (`std::numeric_limits`, `INT32_MIN`/`INT64_MIN`), literal `""sv` (C++17) e casos de borda de UTF-8 corrompido.
32. `src/core/bitmath_func.hpp`, `src/core/math_func.hpp`, `src/core/overflowsafe_type.hpp`, `src/core/flatset_type.hpp`, `src/core/multimap.hpp`, `src/core/geometry_type.hpp` — livro de receitas de `src/core/`: `<bit>` em hardware (`std::countr_zero`, `std::popcount`), truque de Kernighan (`x & (x - 1)`), `SetBitIterator`, `ClampTo` com `if constexpr`, `IsInsideMM` em 1 comparação, `OverflowSafeInt` com intrínsecos + `[[unlikely]]`, `FlatSet` amigo do cache (prévia do C++23), `MultiMap` com iterador composto e `Rect` fluente imutável com `[[nodiscard]]`.
33. `src/zoom_type.h`, `src/zoom_func.h`, `src/viewport_type.h`, `src/viewport_func.h`, `src/landscape.h` — zoom em 1 ciclo por deslocamento de bits (`<<`/`>>`), câmera 2.5D com dois espaços de coordenadas, índice espacial **K-d Tree** (`TrackedViewportSign`), **Algoritmo do Pintor** com *Bounding Boxes* 3D (`AddSortableSpriteToDraw`), especialização explícita de template (`template <>`) e álgebra linear da projeção isométrica 2:1 (`RemapCoords` / `InverseRemapCoords`).
34. `src/ground_vehicle.hpp`, `src/train.h`, `src/roadveh.h`, `src/aircraft.h`, `src/ship.h` — polimorfismo estático (CRTP sem vtable) vs dinâmico (`virtual` + `final`), física realista compartilhada (peso, potência, atrito aço vs pneu, efeito pistão em túneis), código *branchless* com `assert` oráculo (`UpdateZPosition`), acumulador fracionário `subspeed`, `PreDestructor()` em classes `final` e máquina de estados de aeroportos.
35. `src/settings_type.h`, `src/settings_internal.h`, `src/game/game.hpp`, `src/game/game_instance.hpp`, `src/rail_map.h`, `src/road_map.h` — separação `_settings_client` vs `_settings_game` vs `_settings_newgame`, definição explícita de **`concept`** (C++20), polimorfismo sem heap via `std::variant` + `std::visit` (`SettingVariant`), `std::function`, fachada de **GameScript** (`Game` / `GameInstance`) e *Map Accessors* com *Design by Contract* em tiles ferroviários/rodoviários.
36. `src/depot_cmd.cpp`, `src/signs_cmd.cpp`, `src/terraform_cmd.cpp` — implementações completas de comandos em 2 fases na prática: anatomia simples (`CmdRenameDepot`), CRUD com Pool + `std::tuple` + callback de rede (`CmdPlaceSign`/`CcPlaceSign`) e algoritmo transacional de terraplanagem (*Shadow State* em `TerraformerState`, propagação recursiva de encostas, regra anti-desync para `RandomRange`, `Backup<bool>` e `std::tie`/`std::ignore`).
37. `src/timer/timer.h`, `src/timer/timer_manager.h`, `src/timer/timer_game_common.h`, `src/timer/timer_game_calendar.h`, `src/timer/timer_game_economy.h`, `src/timer/timer_game_realtime.h`, `src/timer/timer_window.h` — padrão **Observer + RAII** (auto-registro/desregistro sem *dangling pointers*), `[[nodiscard]]` em construtores, manutenção de invariante de chave em `std::set`, **Phantom Types** (`DateTag<Calendar>` vs `DateTag<Economy>`), prioridades determinísticas e `<chrono>` (`std::chrono::milliseconds`).
38. `src/engine_type.h`, `src/engine_base.h`, `src/group_type.h`, `src/group.h`, `src/news_type.h`, `src/news_func.h` — padrão **Type Object** (`Engine` vs `Vehicle`) com `std::variant`, iterador filtrado de Pool (`IterateType`), árvore de grupos com `FlatSet` + estatísticas incrementais (`GroupStatistics`), e `NewsItem` unindo `EncodedString`, `NewsReference` (`std::variant`), relógios Calendário/Economia e RAII polimórfico (`CompanyNewsInformation`).
39. `src/fontcache.h`, `src/fontcache/truetypefontcache.h`, `src/gfx_layout.h` — **Chain of Responsibility** em fontes, `std::any` (C++17) para handles nativos do SO, *Lazy Caching* de glifos TrueType, `std::transform_reduce`, `LRUCache` com consulta *zero-copy* (`LineCacheKey` vs `LineCacheQuery`) e `std::unique_ptr<void, void(*)(void *)>` com deleter customizado.
40. `src/subsidy_type.h`, `src/subsidy_base.h`, `src/goal_base.h`, `src/league_base.h`, `src/framerate_type.h` — entidades enxutas em Pools (`Subsidy`, `Goal`, relação 1-para-N em `LeagueTable`/`LeagueTableElement`) e profiler in-game com **Scoped RAII** (`PerformanceMeasurer` e `PerformanceAccumulator`).
41. `src/misc/autorelease.hpp`, `src/misc/lrucache.hpp`, `src/misc/binaryheap.hpp`, `src/misc/hashtable.hpp`, `src/core/kdtree.hpp` — estruturas de dados clássicas feitas à mão em C++: wrapper RAII genérico para handles C (`AutoRelease`), cache **LRU** O(1) com `std::list` + `std::unordered_map`, **Binary Heap** em array contíguo, **HashTable** intrusiva sem alocação extra por nó e **K-d Tree** 2D para buscas espaciais e *nearest neighbor*.
42. `src/airport.h`, `src/bridge.h`, `src/tunnelbridge_map.h`, `src/tilearea_type.h`, `src/tilearea_spiral.h` — máquina de estados finitos de aeroportos com bitmasks de blocos (`AirportBlocks`), especificações *Flyweight* de pontes (`BridgeSpec`), *Map Accessors* de túneis/pontes com invariantes de coordenadas e iteradores espaciais (`TileArea`, `OrthogonalTileIterator`, `SpiralTileIterator`) sobre retângulos e espirais no mapa.
43. `src/crashlog.h`, `src/provider_manager.h`, `src/hotkeys.h`, `src/effectvehicle_base.h`, `src/disaster_vehicle.h` — padrão **NVI / Template Method** multiplataforma em `CrashLog` (`= 0`, `std::function<bool()> &&`), registro genérico de provedores com *Meyers' Singleton* e `std::ranges::lower_bound` (`ProviderManager`), atalhos com **C++20 Concepts** (`requires is_scoped_enum_v`) e aritmética modular circular, além do reuso de `SpecializedVehicle` + `final` em efeitos visuais e desastres compostos.
44. `src/slope_type.h`, `src/direction_type.h`, `src/direction_func.h`, `src/track_type.h`, `src/pathfinder/water_regions.h` — empacotamento de encostas em 1 byte (`Slope`), macro temporária com `#undef`, álgebra *branchless* de 8 direções / 4 bordas / 2 eixos via XOR e `%` sem sinal, distinção `Track` vs `TrackBits` vs `Trackdir`, e pathfinding hierárquico para navios em regiões de água 16×16 (`WaterRegions`).
45. `src/object_type.h`, `src/object_base.h`, `src/house.h`, `src/cargotype.h`, `src/story_base.h` — objetos de mapa em Pool com contadores estáticos O(1) e rastreio de demolição (`ClearedObjectArea`), *Flyweight* urbano (`HouseSpec`) com `static_assert`, especificações de carga (`CargoSpec`) com aritmética de ponteiros (`this - array`), `friend`, `static inline` e *Forward Iterator* filtrado, além do livro de histórias 1-para-N com `sort_value` estável (`StoryPage`/`StoryPageElement`).
46. `src/debug.h`, `src/thread.h`, `src/cpu.h`, `src/core/endian_func.hpp`, `src/core/string_builder.hpp` — logging *lazy* com `do { ... } while (false)` e `__VA_OPT__(,)` (C++20), profiler `TicToc` com `thread_local` e `std::erase`, criação segura de threads com *perfect forwarding* e barreira de startup (`StartNewThread`), detecção SIMD em tempo de execução (`CPUID`), conversão de endianness com `if constexpr` + `std::endian` + `std::byteswap` (C++23) e `StringBuilder` com `std::to_chars` (`<charconv>`).
47. `src/depot_base.h`, `src/waypoint_base.h`, `src/roadstop_base.h`, `src/timetable.h`, `src/autoreplace_type.h` — alinhamento de memória em `Depot`, reuso do `StationPool` com CRTP em `Waypoint final`, lista intrusiva + `friend` + sobrecarga `const` em `RoadStop`, separação de tipos de tempo com `std::pair` em `timetable.h` e herança para migração de savegames (`OldEngineRenew : EngineRenew`).
48. `src/sortlist_type.h`, `src/textbuf_type.h`, `src/querystring_gui.h`, `src/screenshot_type.h`, `src/transparency.h` — template `GUIList<T, P, F>` com `std::conditional_t`, SFINAE (`std::enable_if_t`), `std::reverse` O(N) e remoção segura em iteração; edição Unicode separando bytes/caracteres/pixels (`Textbuf` + composição em `QueryString`); provedor auto-registrado com streaming de linhas (`ScreenshotProvider`); e álgebra de bitsets em 3 camadas de transparência.
49. `src/core/format.hpp`, `src/core/base_bitset_type.hpp`, `src/error.h`, `src/social_integration.h`, `src/survey.h` — especialização genérica de `fmt::formatter` com **C++20 Concepts** (`std::is_enum_v`, `ConvertibleThroughBase`), motor CRTP `BaseBitSet` com interface fluente + `SetBitIterator`, fila de erros com *move semantics* (`EncodedString &&`), fachada de plugins dinâmicos (`SocialIntegration`) e telemetria modular JSON com especialização em tempo de link (`SurveyOS`).
50. `src/library_loader.h`, `src/spriteloader/spriteloader.hpp`, `src/base_media_base.h`, `src/tar_type.h`, `src/palette_func.h` — carregamento dinâmico de `.so`/`.dll` com RAII e operador de conversão restrito a ponteiros de função (`LibraryLoader::Function`), pipeline desacoplado `SpriteLoader -> CommonPixel -> SpriteEncoder + SpriteAllocator`, padrão **Type Traits** (`BaseSetTraits`) + herança privada (`BaseMedia : FileScanner`), índice `.tar` com `std::less<>` transparente e *fast-path inline* na paleta.
51. `src/network/core/address.h`, `src/network/core/udp.h`, `src/network/core/http.h`, `src/network/network_admin.h`, `src/network/network_content.h` — `NetworkAddress` IPv4/IPv6 com *Lazy DNS* + *Named Constructor* (`ServerAddress::Parse`), UDP com *type trait* de pacote, HTTP assíncrono com `std::unique_ptr<char[]>`, Admin Port com herança múltipla + `steady_clock` + iterador filtrado, e BaNaNaS usando **C++20 Ranges Pipe** (`infos | std::views::transform(...)`).
52. `src/core/alloc_type.hpp`, `src/core/convertible_through_base.hpp`, `src/dropdown_type.h`, `src/signs_base.h`, `src/cheat_type.h` — `ReusableBuffer<T>` preservando `capacity()` do `std::vector`, definição completa de **C++20 Concept** (`ConvertibleThroughBase`) + `TypedIndexContainer` deletando indexação por `size_t` cru, menus polimórficos com `unique_ptr<const T>` e *move semantics*, `Sign` integrado à K-d Tree do viewport e estabilidade binária de `Cheats` em savegames.
53. `src/void_map.h`, `src/object_map.h`, `src/depot_map.h`, `src/tree_map.h`, `src/clear_map.h` — anel sentinela de borda (`TileType::Void`), divisão de ID de 24 bits entre dois campos do tile (`m2` e `m5`), abstração de hangares vs depósitos (`GetDepotDestinationIndex`), economia de bits (`0..3 -> 1..4` árvores) e `static_assert` de largura de bits + bit ortogonal de neve/cercas em `clear_map.h`.
54. `src/cargomonitor.h`, `src/tilehighlight_type.h`, `src/vehiclelist.h`, `src/articulated_vehicles.h`, `src/animated_tile_func.h` — chave composta de 32 bits em `CargoMonitorMap` com `OverflowSafeInt32`, *double-buffering* de seleção no viewport (`TileHighlightData`), **Abbreviated Function Template** com concept C++20 (`ConvertibleThroughBase auto`) em `VehicleListIdentifier`, álgebra união/interseção de bitmasks em veículos articulados e lista esparsa de tiles animados com remoção diferida.
55. `src/core/container_func.hpp`, `src/video/null_v.h`, `src/video/dedicated_v.h`, `src/newgrf_badge.h`, `src/newgrf_sound.h` — algoritmo `Slide` de Sean Parent com `std::rotate` e tipo de retorno pós-fixado, padrão **Null Object** no `VideoDriver_Null`, prioridade condicional `#ifdef DEDICATED` no servidor dedicado, sistema de badges NewGRF com `std::span` + `FlatSet`, e tradução de IDs de som orientados a eventos (`VehicleSoundEvent`).
56. `src/core/geometry_func.hpp`, `src/core/label_type.hpp`, `src/core/string_inplace.hpp`, `src/core/utf8.cpp` — `[[nodiscard]]` e geometria bitwise, *Phantom Types* com `std::array`/`std::ranges` e `operator<=>`, substituição *in-place* com `std::span` e `output_iterator` customizado, além de UTF-8 com *structured bindings* e rejeição de sequências *overlong*.
57. `src/misc/alternating_iterator.hpp`, `src/misc/endian_buffer.hpp`, `src/misc/getoptdata.h`, `src/misc/dbg_helpers.h` — `std::ranges::view_interface` (CRTP + *concepts* C++20), serialização binária little-endian com *fold expressions*, `if constexpr` e `requires`, parser CLI sem alocação (`std::span`/`std::string_view`) e despejo de grafos de depuração sem RTTI com detecção de ciclos.
58. `src/misc/history_type.hpp`, `src/misc/history_func.hpp`, `src/misc/history.cpp`, `src/tests/history_func.cpp` — histórico financeiro em janelas multi-resolução `constexpr` sobre `std::array`, rotação com `std::move_backward`, preenchimento variádico com *fold expressions*, compressão não-linear (`RxCompress`/`RxDecompress`), máscara de validade 64 bits e testes em Catch2.
59. `src/blitter/32bpp_base.hpp`, `src/blitter/32bpp_anim.hpp`, `src/blitter/32bpp_sse_type.h`, `src/blitter/32bpp_sse2.hpp` — *alpha blending* 32bpp em ponto fixo, buffer auxiliar de animação RAII (`std::unique_ptr<uint16_t[]>`), intrínsecos SIMD (`__m128i`, `alignas(16)`, `union` vetorial), *flexible array members*, especialização combinatória por templates e detecção SSE2 via `CPUID`.
60. `src/video/opengl.h`, `src/video/sdl3_v.h`, `src/video/sdl3_default_v.h`, `src/video/sdl3_opengl_v.h` — backend OpenGL multiplataforma (Singleton, ponteiros de função C, PBOs com `GLsync`, `LRUCache` e Regra dos Cinco com `= delete` para handles de GPU) e hierarquia SDL3 via *Template Method*, ponte Emscripten e prioridade automática de fábricas.
61. `src/sound/null_s.h`, `src/sound/sdl_s.h`, `src/music/null_m.h`, `src/music/fluidsynth.h` — padrão **Null Object** (`SoundDriver_Null`, `MusicDriver_Null`), polimorfismo via `SoundDriver`/`MusicDriver`, prioridades em `DriverFactoryBase` + `std::unique_ptr`, `std::optional<std::string_view>` e backends externos (SDL e FluidSynth).
62. `src/fontcache/spritefontcache.h`, `src/fontcache/spritefontcache.cpp`, `src/fontcache/truetypefontcache.cpp`, `src/tests/mock_fontcache.h` — fontes por bitmap (`SpriteFontCache`) com `char32_t`, `EnumIndexArray<std::unordered_map<...>>` e auto-registro de fábrica; cache sob demanda e *move semantics* em `TrueTypeFontCache`; e *Mock Object* determinístico (`MockFontCache`) para testes sem GUI.
63. `src/linkgraph/demands.h`, `src/linkgraph/flowmapper.h`, `src/linkgraph/mcf.h`, `src/linkgraph/refresh.h` — pipeline *stateless* do CargoDist (`ComponentHandler`, `DemandCalculator`, `FlowMapper`), solver *Multi-Commodity Flow* em duas fases (`MCF1stPass`/`MCF2ndPass` + `MCFHandler<Tpass>`) e `LinkRefresher` com `std::set<Hop>` + `operator<=> = default` contra loops em ordens condicionais.
64. `src/network/network_crypto.h`, `src/network/network_coordinator.h`, `src/network/network_query.h`, `src/network/network_gamelist.h` — interfaces puras (`= 0`) de criptografia X25519/PAKE com `std::span<std::uint8_t>` e `std::shared_ptr` assíncrono, coordenação STUN/TURN com `std::map<..., std::less<>>` + `steady_clock`, consultas paralelas com `std::unique_ptr`/`std::move` e estabilidade de ponteiros em `NetworkGameList`.
65. `src/network/network_client.h`, `src/network/network_server.h`, `src/network/core/os_abstraction.h`, `src/network/core/network_game_info.h` — máquinas de estado cliente/servidor, herança múltipla + `PoolItem` + CRTP `TCPListenHandler` no *lockstep*, abstração WinSock/POSIX com `mutable`, `static_assert` e *functors* (`SocketSender`/`SocketReceiver`), e protocolo versionado de `NetworkGameInfo`.
66. `src/saveload/cheat_sl.cpp`, `src/saveload/depot_sl.cpp`, `src/saveload/goal_sl.cpp`, `src/saveload/compat/company_sl_compat.h` — persistência declarativa com descritores `SaveLoad`, resolução de ponteiros de pools em 2 fases (`Load` + `FixPointers`), `std::move` e tabela de compatibilidade legada (`SLC_VAR`/`SLC_NULL`) descartando bytes obsoletos.
67. `src/script/script_config.hpp`, `src/script/script_info.hpp`, `src/script/script_scanner.hpp`, `src/script/squirrel_std.hpp` — camada base de scripts Squirrel (`EnumBitSet`, `std::unique_ptr`, *Template Method*), orçamento de opcodes e contagem de referências para metadados, e ponte C++/Squirrel com proteção `#undef` contra macros de plataforma.
68. `src/ai/ai_config.hpp`, `src/ai/ai_info.hpp`, `src/game/game_config.hpp`, `src/game/game_text.hpp` — especialização polimórfica de `ScriptConfig`/`ScriptInfo` para IAs e GameScripts, tabelas `static constexpr std::string_view`, prevenção de ponteiros pendentes (`ResetInfo`), `TypedIndexContainer` e Regra dos Cinco com cópia/movimento `= delete` em `GameStrings`.
69. `src/script/api/script_accounting.hpp`, `src/script/api/script_asyncmode.hpp`, `src/script/api/script_base.hpp`, `src/script/api/script_admin.hpp` — RAII/Scope Guard com destrutores `override` na API de scripts (`ScriptAccounting`, `ScriptAsyncMode`), compilação condicional `#ifndef DOXYGEN_API` conciliando `HSQUIRRELVM` com documentação limpa e utilitários determinísticos `static` em `ScriptBase`.
70. `src/timer/timer_game_common.cpp`, `src/timer/timer_game_calendar.cpp`, `src/timer/timer_game_economy.cpp`, `src/timer/timer_window.cpp` — lookup `constexpr` com bit-packing e instanciação explícita de templates em `.cpp`, especializações totais `template <>` separando calendário e economia com cópia defensiva e validação sob `WITH_ASSERT`, e timers de UI com guarda de reentrância.
71. `src/spriteloader/sprite_file_type.hpp`, `src/spriteloader/sprite_file.cpp`, `src/spriteloader/makeindexed.cpp`, `src/spriteloader/grf.cpp` — herança não-copiável (`= delete`) e assinatura binária `std::array` em `SpriteFile`, padrão **Decorator** *in-place* 32bpp→8bpp em `SpriteLoaderMakeIndexed`, e descompressão LZ77 com RAII (`std::unique_ptr<uint8_t[]>`) em contêineres GRF v1/v2.
72. `src/base_media_graphics.h`, `src/base_media_music.h`, `src/autocompletion.h`, `src/autocompletion.cpp` — especialização de *traits* (`BaseSetTraits`), CRTP (`BaseSet<T>`/`BaseMedia<T>`), `mutable std::unique_ptr` e `static inline` em pacotes base de gráficos/música, mais padrão **Template Method** (`= 0`) e fatiamento *zero-copy* (`std::string_view`) em `AutoCompletion`.
73. `src/base_consist.h`, `src/autoslope.h`, `src/autoreplace_func.h`, `src/textfile_gui.h` — propriedades compartilhadas de composições (`BaseConsist`), verificações geométricas `inline` de *autoslope*, sobrecargas com curto-circuito contra `nullptr` em *autoreplace*, e herança múltipla + *reflow* incremental por iteradores alternados em `TextfileWindow`.
74. `src/animated_tile_map.h`, `src/industry_map.h`, `src/town_map.h`, `src/water_map.h` — empacotamento de bits (`GB`/`SB`/`AB`) com pré-condições `assert`, campos divididos entre bytes (`m5`+`m6`) com tradução NewGRF em indústrias, reaproveitamento temporal de `m5` em casas urbanas e preservação de `WaterClass` + eclusas multi-tile.
75. `src/rail.h`, `src/road.h`, `src/pathfinder/follow_track.hpp`, `src/airport.cpp` — especificações orientadas a dados (`RailTypeInfo`/`RoadTypeInfo`) com `EnumIndexArray` e ponto fixo determinístico, especialização em tempo de compilação por parâmetros não-tipo e lambda em `assert` (`CFollowTrackT`), e construção do autômato finito de aeroportos (FTA) com `reserve`/`emplace_back`/`unique_ptr`.
76. `src/widgets/company_widget.h`, `src/widgets/genworld_widget.h`, `src/widgets/graph_widget.h`, `src/widgets/group_widget.h` — `enum` com tipo subjacente explícito (`: WidgetID`), reserva de faixas contíguas de IDs com `to_underlying` em tempo de compilação e contratos desacoplados entre janelas e widgets de gameplay.
77. `src/picker_gui.h`, `src/tilehighlight_func.h`, `src/vehiclelist_func.h`, `src/animated_tile.cpp` — padrão **Strategy** (`PickerCallbacks`) + `operator<=>` + `typename T::spec_type`, funções template de ordem superior em `FindVehiclesWithOrder`, e remoção O(1) *swap-and-pop* com exclusão preguiçosa e profiler RAII (`PerformanceAccumulator`) em tiles animados.
78. `src/tests/alternating_iterator.cpp`, `src/tests/flatset_type.cpp`, `src/tests/string_builder.cpp`, `src/tests/string_inplace.cpp` — suítes Catch2 usando `std::ranges::equal`, `std::span` com sentinelas anti-UB, `FlatSet` com `std::to_array`, serialização binária little-endian/UTF-8 com literais `sv` e edição *in-place* com dois cursores sobre `std::array`.
79. `src/tests/test_network_crypto.cpp`, `src/tests/test_script_admin.cpp`, `src/tests/test_window_desc.cpp`, `src/tests/enum_over_optimisation.cpp` — testes Catch2 (`SECTION`, `GENERATE`, *structured bindings*) cobrindo criptografia X25519/PAKE, *Raw String Literals* (`R"sq(...)sq"`, `R"json(...)json"`) na ponte Squirrel↔JSON, auto-registro de `WindowDesc` com `source_location` e prevenção de otimizações agressivas em `enum` (GCC PR43680).
80. `src/core/geometry_func.cpp`, `src/core/math_func.cpp`, `src/core/string_builder.cpp`, `src/core/string_inplace.cpp` — geometria 2D com suporte RTL, aritmética inteira determinística para *lockstep* (`DivideApprox` e raiz quadrada bit a bit `IntSqrt` sem ponto flutuante), serialização little-endian portátil em `BaseStringBuilder` e Regra dos Três/Cinco no construtor de cópia customizado de `InPlaceReplacement`.
81. `src/core/label.cpp`, `src/core/string_consumer.cpp`, `src/core/string_consumer.hpp`, `src/timer/timer_game_realtime.cpp` — Labels binários com std::ranges::all_of (C++20), parser zero-copy (std::string_view, std::from_chars, endianness portátil e taxonomia Peek/TryRead/Read/Skip) e especializações de templates de temporizadores em tempo real com std::chrono e iteração segura contra auto-remoção.
82. `src/misc/dbg_helpers.cpp`, `src/misc/getoptdata.cpp`, `src/fontcache/freetypefontcache.cpp`, `src/spriteloader/grf.hpp` — Serialização de depuração com proteção anti-recursão por pilha e mapa de ponteiros, parser portátil de argumentos com std::span/std::string_view, integração RAII com FreeType em ponto fixo 26.6 e adaptação polimórfica de carregadores de sprites GRF.
83. `src/strgen/strgen.cpp`, `src/strgen/strgen.h`, `src/strgen/strgen_base.cpp`, `src/settingsgen/settingsgen.cpp` — Geradores de build com interfaces polimórficas de leitura e escrita, lookup heterogêneo em std::unordered_map, operator<=> e std::rotl (C++20), atributo [[noreturn]], bufferização em blocos fixos e reuso desacoplado do parser INI.
84. `src/tests/landscape_partial_pixel_z.cpp`, `src/tests/mock_spritecache.cpp`, `src/tests/mock_spritecache.h`, `src/tests/string_consumer.cpp` — Testes unitários em Catch2 combinando invariantes algébricos e tabelas de referência (std::array), test double headless do cache de sprites com blitter null e posse via smart pointer, além de literais "sv" para casos de borda binários e UTF-8.
85. `src/newgrf/newgrf_act0.cpp`, `src/newgrf/newgrf_act0_aircraft.cpp`, `src/newgrf/newgrf_act0_airports.cpp`, `src/newgrf/newgrf_act0_badges.cpp` — Despacho modular de NewGRF Action 0x00 por tabela static constexpr de ponteiros de função e especializações explícitas de templates, decodificação binária fortemente tipada, clonagem Prototype com std::unique_ptr e mapeamento de IDs locais para globais.
86. `src/newgrf/newgrf_act0_bridges.cpp`, `src/newgrf/newgrf_act0_canals.cpp`, `src/newgrf/newgrf_act0_cargo.cpp`, `src/newgrf/newgrf_act0_globalvar.cpp` — Especialização explícita de GrfChangeInfoHandler nas fases Reserve e Activation, templates com lambdas para tabelas de tradução, máscaras fortemente tipadas com to_underlying e leitura binária segura via ByteReader para pontes, canais, cargas e variáveis globais.
87. `src/newgrf/newgrf_act0_houses.cpp`, `src/newgrf/newgrf_act0_industries.cpp`, `src/newgrf/newgrf_act0_objects.cpp`, `src/newgrf/newgrf_act0_railtypes.cpp` — Clonagem de especificações no padrão Prototype com std::make_unique, descarte defensivo de propriedades para sincronizar o stream binário, init-capture em lambdas C++14 e pipeline Reserve/Activation com [[fallthrough]] em casas, indústrias, objetos e trilhos.
88. `src/newgrf/newgrf_act0_roadstops.cpp`, `src/newgrf/newgrf_act0_roadtypes.cpp`, `src/newgrf/newgrf_act0_roadvehs.cpp`, `src/newgrf/newgrf_act0_ships.cpp` — Reuso parametrizado de handlers entre estradas e bondes, alocação RAII com lambdas de mapeamento tardio de strings, acesso genérico via VehInfo<T>(), estado intermediário de carregamento (_gted) e invariantes bitwise em paradas, vias, veículos rodoviários e navios.
89. `src/newgrf/newgrf_act0_sounds.cpp`, `src/newgrf/newgrf_act0_stations.cpp`, `src/newgrf/newgrf_act0_trains.cpp`, `src/newgrf/newgrf_act1.cpp` — Sobrescrita por cópia de structs de som, construção eficiente de layouts de estações com emplace_back, std::move e lookahead binário, transições de tração em trens e o pipeline de 6 estágios de GrfActionHandler com skip de sprites na Action 0x01.
90. `src/newgrf/newgrf_act10.cpp`, `src/newgrf/newgrf_act11.cpp`, `src/newgrf/newgrf_act12.cpp`, `src/newgrf/newgrf_act13.cpp` — Especialização seletiva dos estágios de carregamento NewGRF (LabelScan, SafetyScan, Init e Activation) para rótulos GOTO com emplace_back, offsets e importação de sons por versão de contêiner, glifos Unicode de fontes e tradução entre GRFs com std::string_view.
91. `src/newgrf/newgrf_act14.cpp`, `src/newgrf/newgrf_act2.cpp`, `src/newgrf/newgrf_act3.cpp`, `src/newgrf/newgrf_act4.cpp` — Metadados estáticos (Action 0x14), construção e vinculação polimórfica de SpriteGroups (Actions 0x02/0x03) e strings localizadas (Action 0x04), explorando std::string_view, constexpr, máscaras de bits, to_underlying, std::vector::reserve e herança virtual.
92. `src/newgrf/newgrf_act5.cpp`, `src/newgrf/newgrf_act6.cpp`, `src/newgrf/newgrf_act7_9.cpp`, `src/newgrf/newgrf_act8.cpp` — Substituição de sprites do motor (Action 0x05), patching dinâmico de pseudo-sprites (Action 0x06), saltos condicionais com bitset de flags TTDPatch (Actions 0x07/0x09) e identificação de GRFs (Action 0x08), usando std::to_array, std::span, std::array, lookahead em SpriteFile e especialização explícita de templates.
93. `src/newgrf/newgrf_acta.cpp`, `src/newgrf/newgrf_actb.cpp`, `src/newgrf/newgrf_actc.cpp`, `src/newgrf/newgrf_actd.cpp` — Substituição de sprites base com verificação GRM (Action 0x0A), mensagens de erro deduplicadas (Action 0x0B), comentários no fluxo binário (Action 0x0C) e cálculo de parâmetros/GRM (Action 0x0D), destacando std::ranges::find com projeção de membro, emplace, std::span, std::array::fill e despacho por estágios.
94. `src/newgrf/newgrf_acte.cpp`, `src/newgrf/newgrf_actf.cpp`, `src/newgrf/newgrf_bytereader.cpp`, `src/newgrf/newgrf_bytereader.h` — Inibição segura de GRFs incompatíveis (Action 0x0E), gramáticas probabilísticas de nomes de cidades (Action 0x0F) e o leitor binário ByteReader, demonstrando SafetyScan, emplace_back() do C++17, padrão Adapter sobre StringConsumer, exceção sentinela e cláusula requires do C++20.
95. `src/newgrf/newgrf_internal.h`, `src/newgrf/newgrf_internal_vehicle.h`, `src/newgrf/newgrf_stringmapping.cpp`, `src/newgrf/newgrf_stringmapping.h` — Arquitetura interna do carregador NewGRF, estado temporário de veículos e mapeamento adiado de strings em duas fases, combinando despacho estático via templates não-tipo, EnumIndexArray, TypedIndexContainer, operator<=> padrão do C++20, std::function com lambdas/movimento e static_assert.
96. `src/pathfinder/water_regions.cpp`, `src/pathfinder/yapf/yapf.hpp`, `src/pathfinder/yapf/yapf_cache.h`, `src/pathfinder/yapf/yapf_costcache.hpp` — Particionamento espacial de água (CCL por flood-fill e alocação sob demanda com std::unique_ptr), separação .h/.hpp como barreira de compilação e cache de segmentos do YAPF com Policy-Based Design, Null Object, CRTP, std::deque estável e Meyers' Singleton.
97. `src/pathfinder/yapf/yapf_costrail.hpp`, `src/pathfinder/yapf/yapf_destrail.hpp`, `src/pathfinder/yapf/yapf_node_rail.hpp`, `src/pathfinder/yapf/yapf_node_ship.hpp` — Políticas de custo e destino ferroviário com CRTP, pré-computação de penalidades (Horner), degradação de A* para Dijkstra, atributos C++17 ([[maybe_unused]]/[[fallthrough]]), bit-packing em chaves de hash intrusivo, union de flags e parâmetros de template não-tipo.
98. `src/pathfinder/yapf/yapf_rail.cpp`, `src/pathfinder/yapf/yapf_river_builder.cpp`, `src/pathfinder/yapf/yapf_river_builder.h`, `src/pathfinder/yapf/yapf_ship.cpp` — Reserva transacional de trilhos PBS com rollback, std::string_view/std::optional em diagnósticos, reuso do motor A* na geração procedural de rios via traits struct, e pathfinding hierárquico de navios com corredor de regiões filtrado por std::ranges::find (C++20).
99. `src/linkgraph/demands.cpp`, `src/linkgraph/flowmapper.cpp`, `src/linkgraph/init.h`, `src/linkgraph/linkgraph.cpp` — Cálculo de demandas simétricas/assimétricas por polimorfismo estático (Strategy inline), pipeline CargoDist com handlers stateless/const e override, mapeamento de caminhos MCF para fluxos mensais, e grafo em Pool com decaimento exponencial, swap-and-pop e structured bindings (C++17).
100. `src/linkgraph/linkgraph_base.h`, `src/linkgraph/linkgraph_gui.cpp`, `src/linkgraph/linkgraph_gui.h`, `src/linkgraph/linkgraphjob.cpp` — Aliases de tipo contextuais com const-correctness, overlay de visualização com Dirty Flag, recorte Cohen-Sutherland via lambda C++11 e std::shared_ptr na GUI, além de jobs assíncronos por snapshot livre de mutexes com prevenção de data race e reconciliação RAII no destrutor.
101. `src/linkgraph/linkgraphjob_base.h`, `src/linkgraph/linkgraphschedule.cpp`, `src/linkgraph/mcf.cpp`, `src/linkgraph/refresh.cpp` — Escalonamento assíncrono e pipeline polimórfico com `std::unique_ptr` e sincronização atômica (`memory_order_release`), design baseado em políticas com functors no solver Multi-Commodity-Flow, simulação recursiva de refits e ordens condicionais, e aliases de tipos aninhados no CargoDist.
102. `src/ai/ai_config.cpp`, `src/ai/ai_core.cpp`, `src/ai/ai_gui.cpp`, `src/ai/ai_gui.hpp` — Fachada de ciclo de vida das IAs com RAII de contexto (`AutoRestoreBackup`), escalonamento determinístico por máscara de bits e telemetria `constexpr`, posse única sob demanda com `std::unique_ptr` em configurações por empresa, além de UI declarativa `constexpr` em C++17 com cabeçalho minimalista.
103. `src/ai/ai_info.cpp`, `src/ai/ai_instance.cpp`, `src/ai/ai_scanner.cpp`, `src/ai/ai_scanner.hpp` — Binding C++/Squirrel via templates especializados com transferência segura de posse para `std::unique_ptr`, execução de scripts com callbacks assíncronos de comandos e `std::move`, além de escaneamento e sorteio determinístico com C++20 `std::views::filter`/`std::ranges`, `std::string_view` e Template Method.
104. `src/game/game_config.cpp`, `src/game/game_core.cpp`, `src/game/game_gui.cpp`, `src/game/game_gui.hpp` — Fachada do GameScript global sob contexto `OWNER_DEITY` com RAII e contagem de referências para eventos (`ScriptObjectRef`), configuração singleton reutilizando `ScriptConfig`, e janela redimensionável em C++17 com structured bindings, filtragem dinâmica de opções e suporte a layout RTL.
105. `src/game/game_info.cpp`, `src/game/game_info.hpp`, `src/game/game_instance.cpp`, `src/game/game_scanner.cpp` — Metadados e tabelas `static constexpr std::string_view` de versões da API GS validadas com `std::ranges::find`, registro de traduções dinâmicas e callbacks assíncronos na instância Squirrel, além de indexação e resolução de versões compatíveis para GameScripts e bibliotecas.
106. `src/blitter/32bpp_anim.cpp`, `src/blitter/32bpp_anim_sse2.cpp`, `src/blitter/32bpp_anim_sse2.hpp`, `src/blitter/32bpp_anim_sse4.cpp` — Especialização de templates por modo de desenho, compressão RLE de sprites, buffer paralelo de animação de paleta e vetorização SIMD com SSE2/SSE4.1 e seleção dinâmica por CPUID.
107. `src/blitter/32bpp_anim_sse4.hpp`, `src/blitter/32bpp_base.cpp`, `src/blitter/32bpp_optimized.cpp`, `src/blitter/32bpp_optimized.hpp` — Herança múltipla com desambiguação via using/static_cast e final, primitivas de framebuffer 32bpp com pitch, lambdas e std::copy_n, e sprites compactados com Flexible Array Member e dois fluxos RLE.
108. `src/blitter/32bpp_simple.cpp`, `src/blitter/32bpp_simple.hpp`, `src/blitter/32bpp_sse2.cpp`, `src/blitter/32bpp_sse4.cpp` — Implementação de referência de modos de blitting 32bpp com fábrica estática, layout de sprites orientado a SIMD (SoA parcial com margens transparentes e flags) e unidades de tradução dedicadas por alvo SSE.
109. `src/blitter/32bpp_sse4.hpp`, `src/blitter/32bpp_sse_func.hpp`, `src/blitter/32bpp_ssse3.cpp`, `src/blitter/32bpp_ssse3.hpp` — Hierarquia progressiva SSE2/SSSE3/SSE4.1 com verificação CPUID, núcleos SIMD multi-versão protegidos contra violação da ODR via INTERNAL_LINKAGE (static) e despachante runtime-para-template com ponto fixo e SWAR.
110. `src/blitter/40bpp_anim.cpp`, `src/blitter/40bpp_anim.hpp`, `src/blitter/8bpp_base.cpp`, `src/blitter/8bpp_base.hpp` — Arquitetura 40bpp (32bpp RGBA + 8bpp de animação negociado com o VideoDriver/OpenGL via IsUsable) e classe base de framebuffer indexado 8bpp com recoloração por tabela LUT, std::fill_n e animação delegada ao backend.
111. `src/blitter/8bpp_optimized.cpp`, `src/blitter/8bpp_optimized.hpp`, `src/blitter/8bpp_simple.cpp`, `src/blitter/8bpp_simple.hpp` — Blitters 8bpp simples e otimizado com compressão RLE por linha, cache multi-zoom em flexible array member, reuso de buffers na heap, final/override, std::string_view e fábricas com std::unique_ptr.
112. `src/video/allegro_v.cpp`, `src/video/allegro_v.h`, `src/video/d3d11_v.cpp`, `src/video/dedicated_v.cpp` — Drivers de vídeo Allegro, Direct3D 11 e servidor dedicado explorando dirty rectangles, animação de paleta, Microsoft::WRL::ComPtr (RAII/COM), shaders HLSL alinhados em 16 bytes, std::optional e entrada de console concorrente multiplataforma.
113. `src/video/null_v.cpp`, `src/video/sdl3_default_v.cpp`, `src/video/sdl3_opengl_v.cpp`, `src/video/sdl3_v.cpp` — Driver nulo (padrão Null Object determinístico) e arquitetura SDL3 (software e OpenGL) com wrapper RAII variádico SDLRange compatível com std::ranges, shadow surfaces 8bpp e injeção de callback de ponteiros OpenGL.
114. `src/video/video_driver.cpp`, `src/video/win32_v.h`, `src/video/cocoa/cocoa_keys.h`, `src/video/cocoa/cocoa_ogl.h` — Loop principal multi-thread com std::chrono::steady_clock e duplo std::mutex anti-starvation, hierarquia abstrata Win32 com friend callback, tabela orientada a dados de scancodes Quartz e interface Objective-C++ (@class/NSView) para OpenGL no macOS.
115. `src/video/cocoa/cocoa_ogl.mm`, `src/video/cocoa/cocoa_v.h`, `src/video/cocoa/cocoa_v.mm`, `src/video/cocoa/cocoa_wnd.h` — Implementação Objective-C++ dos drivers Cocoa (Quartz e OpenGL via CAOpenGLLayer) combinando dlopen/dlsym, protocolos delegate do AppKit (NSWindowDelegate e NSTextInputClient), buffers RAII com std::unique_ptr e inversão de controle em [NSApp run].
116. `src/sound/allegro_s.cpp`, `src/sound/allegro_s.h`, `src/sound/cocoa_s.cpp`, `src/sound/cocoa_s.h` — Contrasta áudio por polling (Allegro com contagem de referências compartilhada e conversão PCM via XOR bit a bit) e callback assíncrono no macOS (CoreAudio com `if constexpr` e `std::endian`), usando fábricas polimórficas com `std::make_unique` e `std::optional<std::string_view>`.
117. `src/sound/null_s.cpp`, `src/sound/sdl3_s.cpp`, `src/sound/win32_s.cpp`, `src/sound/win32_s.h` — Explora o padrão Null Object com registro estático, áudio por streams na SDL3 com alocação temporária na pilha e o backend Win32 WaveOut com double buffering (`std::unique_ptr<CHAR[]>`), thread dedicada por eventos e rollback via `try`/`catch` de `std::string_view`.
118. `src/sound/xaudio2_s.cpp`, `src/sound/xaudio2_s.h`, `src/music/allegro_m.cpp`, `src/music/allegro_m.h` — Aborda carregamento dinâmico de DLL, smart pointers COM (`ComPtr`), callbacks `IXAudio2VoiceCallback` com destrutor virtual e proteção SEH (`__try`/`__except`) no XAudio2, além da interface `MusicDriver` no Allegro com prioridade condicional de compilação.
119. `src/music/bemidi.cpp`, `src/music/bemidi.h`, `src/music/cocoa_m.cpp`, `src/music/cocoa_m.h` — Mostra reprodução MIDI nativa em BeOS/Haiku (ciclo de vida defensivo, inicializadores padrão de membros e sincronização contra corrida) e macOS via AudioToolbox (`AUGraph`, RAII com `CFAutoRelease` e cálculo de duração por trilhas), destacando encapsulamento de headers.
120. `src/music/dmusic.cpp`, `src/music/dmusic.h`, `src/music/extmidi.cpp`, `src/music/extmidi.h` — Analisa o parser RIFF/DLS e a concorrência híbrida (`std::thread`, `std::mutex`, eventos Win32 e COM) com destrutor virtual `override` no DirectMusic, em contraste com a execução de player POSIX externo via `fork`/`execvp`, `std::_Exit`, `waitpid` não-bloqueante e tokenização com `std::string_view`.
121. `src/music/fluidsynth.cpp`, `src/music/midi.h`, `src/music/midifile.cpp`, `src/music/null_m.cpp` — Síntese MIDI via FluidSynth com std::mutex e try_to_lock em callbacks de áudio, constantes do protocolo MIDI com enums tipados, parser binário SMF com RAII e decodificação VLQ bit a bit, e driver silencioso aplicando Null Object com fábrica auto-registrada.
122. `src/os/macosx/crashlog_osx.cpp`, `src/os/macosx/font_osx.cpp`, `src/os/macosx/font_osx.h`, `src/os/macosx/macos.h` — Tratamento de sinais POSIX e recuperação de falhas aninhadas com setjmp/longjmp no macOS, rasterização de fontes CoreText com pares substitutos UTF-16 e conversão big-endian TrueType, e encapsulamento RAII de handles CoreFoundation com std::unique_ptr, deleter customizado e std::remove_pointer.
123. `src/os/macosx/macos.mm`, `src/os/macosx/macos_objective_c.h`, `src/os/macosx/osx_main.cpp`, `src/os/macosx/osx_stdafx.h` — Interoperabilidade C++/Objective-C++ (.mm) com APIs Cocoa, toll-free bridging e NSAutoreleasePool, isolamento de colisões de nomes do SDK via #define/#undef e #import, ponto de entrada macOS usando std::string_view::starts_with (C++20) e validação de ABI 32/64 bits no pré-processador.
124. `src/os/macosx/string_osx.cpp`, `src/os/macosx/string_osx.h`, `src/os/macosx/survey_osx.cpp`, `src/os/unix/crashlog_unix.cpp` — Layout de texto CoreText com std::span e std::ranges::upper_bound (C++20), iteradores Unicode com bit-fields e traits de fábrica, telemetria de ambiente com structured bindings em std::tuple e crash handler Unix/Linux resiliente com suporte condicional a glibc e Breakpad.
125. `src/os/unix/font_unix.cpp`, `src/os/unix/font_unix.h`, `src/os/unix/library_loader_unix.cpp`, `src/os/unix/survey_unix.cpp` — Descoberta e fallback de fontes Unix via FontConfig e FreeType com RAII genérico (AutoRelease) e std::span, carregamento dinâmico POSIX (dlopen/dlsym) com stubs para Emscripten e telemetria portável de SO/hardware usando uname, sysconf e std::thread::hardware_concurrency.
126. `src/os/unix/unix.cpp`, `src/os/windows/crashlog_win.cpp`, `src/os/windows/font_win32.cpp`, `src/os/windows/font_win32.h` — Portabilidade Unix/Windows para sistema de arquivos, conversao de codificacao com iconv, captura de crashes com SEH/setjmp e adaptacao de fontes TrueType via GDI com callbacks C, std::optional, std::ranges e gerenciamento RAII de handles nativos.
127. `src/os/windows/library_loader_win.cpp`, `src/os/windows/string_uniscribe.cpp`, `src/os/windows/string_uniscribe.h`, `src/os/windows/survey_win.cpp` — Carregamento dinamico de DLLs no Windows, layout de texto complexo e RTL com Uniscribe (std::span, mutable, pares substitutos UTF-16 e bitfields) e telemetria de sistema com versionamento de structs Win32 e std::thread::hardware_concurrency.
128. `src/network/network.cpp`, `src/network/network_admin.cpp`, `src/network/network_base.h`, `src/network/network_chat_gui.cpp` — Nucleo multijogador lockstep com static_assert e pools tipados (PoolItem), protocolo de administracao remota com EnumIndexArray, std::chrono::steady_clock e posse exclusiva de pacotes via std::unique_ptr, alem de overlay de chat com std::deque e backing store.
129. `src/network/network_client.cpp`, `src/network/network_content.cpp`, `src/network/network_content_gui.cpp`, `src/network/network_content_gui.h` — Protocolo cliente com adaptador de stream de savegame (std::span, std::ranges::copy) e exclusao adiada, cliente de conteudo online BaNaNaS com std::byteswap e despacho por ponteiros de funcao, e janelas de download com widgets declarativos, heranca multipla e padrao Observer.
130. `src/network/network_coordinator.cpp`, `src/network/network_crypto.cpp`, `src/network/network_crypto_internal.h`, `src/network/network_gamelist.cpp` — Game Coordinator e travessia de NAT via conectores polimorficos (TCPConnecter e std::move), criptografia autenticada X25519/BLAKE2b/AEAD com tipagem forte, heranca protected e limpeza segura de memoria em destrutores (crypto_wipe), alem de lista de servidores com std::ranges::find por projecao e idioma Erase-Remove.
131. `src/network/network_gui.h`, `src/network/network_internal.h`, `src/network/network_query.cpp`, `src/network/network_stun.cpp` — Fronteira GUI-rede com `std::string_view` e referências rvalue, estado interno de lockstep determinístico com `enum class`, consultas assíncronas com `std::unique_ptr` e `std::chrono::steady_clock`, e travessia de NAT via STUN com callbacks polimórficos.
132. `src/network/network_stun.h`, `src/network/network_survey.cpp`, `src/network/network_survey.h`, `src/network/network_turn.cpp` — Fábricas estáticas com `std::unique_ptr` e `std::shared_ptr`, telemetria JSON opt-in com `if constexpr`, `std::mutex`, `std::atomic` e `std::condition_variable`, além de relay TURN com inicialização em duas fases e transferência de descritor de socket.
133. `src/network/network_turn.h`, `src/network/network_udp.cpp`, `src/network/network_udp.h`, `src/network/core/address.cpp` — Encapsulamento de handlers TURN e fachada procedural minimalista para descoberta LAN via UDP com linkage interno `static`, além de abstração portável de endereços IPv4/IPv6 com conversão de endianness, resolução preguiçosa e validação de máscaras CIDR.
134. `src/network/core/config.cpp`, `src/network/core/config.h`, `src/network/core/core.cpp`, `src/network/core/core.h` — Configuração de endpoints por variáveis de ambiente com `std::optional::value_or`, constantes de MTU e enquadramento de pacotes, inicialização condicional multiplataforma (Winsock/POSIX) e classe base polimórfica de sockets com destrutor virtual e `friend` para criptografia.
135. `src/network/core/host.cpp`, `src/network/core/host.h`, `src/network/core/http_curl.cpp`, `src/network/core/http_none.cpp` — Enumeração multiplataforma de interfaces de broadcast com `std::none_of` e lambdas, cliente HTTP/HTTPS assíncrono em thread produtor-consumidor com libcurl e templates abreviados de C++20 (`auto`), e backend nulo (stub) selecionado em tempo de ligação.
136. `src/network/core/http_shared.h`, `src/network/core/http_winhttp.cpp`, `src/network/core/network_game_info.cpp`, `src/network/core/os_abstraction.cpp` — Fila produtor-consumidor thread-safe com std::mutex, std::condition_variable e std::atomic, máquina de estados assíncrona WinHTTP, metadados e compatibilidade de servidor com std::string_view (C++20) e abstração de sockets entre Windows, POSIX e Emscripten.
137. `src/network/core/packet.cpp`, `src/network/core/tcp.cpp`, `src/network/core/tcp_admin.cpp`, `src/network/core/tcp_admin.h` — Serialização binária Little-Endian e uso de std::span (C++20) em pacotes, enquadramento TCP não-bloqueante em duas fases com std::unique_ptr, validação de ABI via static_assert com to_underlying(), type traits IsEnumPacketType e EnumBitSet na Admin Port.
138. `src/network/core/tcp_connect.cpp`, `src/network/core/tcp_content.cpp`, `src/network/core/tcp_content.h`, `src/network/core/tcp_content_type.h` — Conexão TCP assíncrona com algoritmo Happy Eyeballs (IPv6/IPv4) e RAII de threads de DNS, protocolo online BaNaNaS com std::optional, std::byteswap (C++23) e throttling de pacotes para a GUI, além da separação de modelos de dados em cabeçalhos de tipos.
139. `src/network/core/tcp_coordinator.cpp`, `src/network/core/tcp_coordinator.h`, `src/network/core/tcp_game.cpp`, `src/network/core/tcp_listen.h` — Orquestração de conectividade no Game Coordinator (Direct, STUN e TURN), protocolo de partida multiplayer com padrão Deferred Deletion evitando use-after-free e servidor TCP genérico com CRTP, parâmetros de template não-tipo e multiplexação select().
140. `src/network/core/tcp_stun.cpp`, `src/network/core/tcp_stun.h`, `src/network/core/tcp_turn.cpp`, `src/network/core/tcp_turn.h` — Descoberta de NAT via protocolo STUN unidirecional com handlers fail-closed e fallback de retransmissão TURN com parada imediata de leitura para handoff seguro do socket TCP ao protocolo de jogo.
141. `src/saveload/ai_sl.cpp`, `src/saveload/airport_sl.cpp`, `src/saveload/animated_tile_sl.cpp`, `src/saveload/autoreplace_sl.cpp` — Descritores declarativos de saveload com versionamento, herança de handlers de mapeamento NewGRF, migração somente-leitura (ChunkType::ReadOnly), static inline const (C++17) e retrocompatibilidade multi-era de formatos binários.
142. `src/saveload/cargomonitor_sl.cpp`, `src/saveload/company_sl.cpp`, `src/saveload/economy_sl.cpp`, `src/saveload/engine_sl.cpp` — Serialização de mapas associativos via structs adaptadoras e bit-packing, std::ranges::find_if (C++20) e if-init (C++17), resolução de ponteiros em duas fases (FixPointers), descarte compatível de chunks obsoletos e staging buffer tipado (TypedIndexContainer).
143. `src/saveload/game_sl.cpp`, `src/saveload/gamelog_sl.cpp`, `src/saveload/group_sl.cpp`, `src/saveload/industry_sl.cpp` — Sub-handlers CRTP (DefaultSaveLoadHandler e VectorSaveLoadHandler), serialização polimórfica discriminada com LoadCheck, transição de SoA para AoS com listas aninhadas e migração de posse com std::ranges::sort e projeção de membro (C++20).
144. `src/saveload/labelmaps_sl.cpp`, `src/saveload/league_sl.cpp`, `src/saveload/linkgraph_sl.cpp`, `src/saveload/misc_sl.cpp` — Remapeamento de labels NewGRF com EnumRange e std::ranges::reverse, chunks tabulares puros sem legado, evolução de grafos (matriz densa para esparsa e lista de adjacência) com padrão Proxy, e persistência determinística de timers, RNG e viewport.
145. `src/saveload/newgrf_sl.cpp`, `src/saveload/newgrf_sl.h`, `src/saveload/object_sl.cpp`, `src/saveload/oldloader.cpp` — Injeção de dependência por referência em classe base de mapeamento NewGRF, posse exclusiva com std::unique_ptr e std::move, saneamento de pools pós-load e motor de leitura legado (TTO/TTD/TTDP) com I/O bufferizado, descompressão RLE e interpretador orientado a tabela.
146. `src/saveload/oldloader.h`, `src/saveload/order_sl.cpp`, `src/saveload/randomizer_sl.cpp`, `src/saveload/saveload_internal.h` — Carregador binário declarativo de saves legados TTO/TTD com bitmasks e lambdas de offset sem captura, migração versionada de ordens com range-for C++20, persistência determinística de PRNGs de scripts e contrato interno de hooks pós-carga.
147. `src/saveload/saveload_oldpool.h`, `src/saveload/settings_sl.cpp`, `src/saveload/signs_sl.cpp`, `src/saveload/station_sl.cpp` — Adaptador template para converter pools legados em listas encadeadas para std::vector, serialização de configurações orientada a metadados com validação e LoadCheck, evolução de esquema por versão em placas e migração polimórfica com reconstrução de caches de estações.
148. `src/saveload/storage_sl.cpp`, `src/saveload/story_sl.cpp`, `src/saveload/strings_sl.cpp`, `src/saveload/subsidy_sl.cpp` — Arrays fixos versionados via parâmetros de template não-tipo para registradores NewGRF, chunks acoplados com reconstrução de sequência derivada, migração de strings legadas para UTF-8 usando RAII com std::unique_ptr<T[]> e serialização de sub-structs com ampliação de largura inteira.
149. `src/saveload/town_sl.cpp`, `src/saveload/vehicle_sl.cpp`, `src/saveload/water_regions_sl.cpp`, `src/saveload/waypoint_sl.cpp` — Reconstrução de caches espaciais de cidades com sub-handlers CRTP (C++17 static inline const), pareamento determinístico de locomotivas multiheaded contra desyncs, padrão tombstone ReadOnly para chunks depreciados e migração de waypoints com C++20 std::ranges e std::optional.
150. `src/saveload/compat/ai_sl_compat.h`, `src/saveload/compat/animated_tile_sl_compat.h`, `src/saveload/compat/autoreplace_sl_compat.h`, `src/saveload/compat/cargomonitor_sl_compat.h` — Tabelas estáticas de compatibilidade posicional (SaveLoadCompat e SLC_VAR) com ligação interna const para decodificar layouts anteriores aos cabeçalhos tabulares autodescritivos (TableChunks) em chunks de IA, tiles animados, autoreplace e monitores de carga.
151. `src/saveload/compat/cargopacket_sl_compat.h`, `src/saveload/compat/cheat_sl_compat.h`, `src/saveload/compat/depot_sl_compat.h`, `src/saveload/compat/economy_sl_compat.h` — Inicialização agregada com std::string_view (C++17), arrays const de tamanho deduzido convertidos para std::span (C++20), achatamento de structs e migração de largura de tipos (32 para 64 bits) em tabelas posicionais de compatibilidade.
152. `src/saveload/compat/engine_sl_compat.h`, `src/saveload/compat/game_sl_compat.h`, `src/saveload/compat/gamelog_sl_compat.h`, `src/saveload/compat/goal_sl_compat.h` — Evolução de schemas com intervalos de SaveLoadVersion, composição hierárquica de sub-tabelas, serialização de variantes discriminadas em log de auditoria e referências polimórficas leves sem herança virtual.
153. `src/saveload/compat/group_sl_compat.h`, `src/saveload/compat/industry_sl_compat.h`, `src/saveload/compat/labelmaps_sl_compat.h`, `src/saveload/compat/linkgraph_sl_compat.h` — Hierarquias achatadas por ID pai, refatoração de arrays paralelos para structs coesas, tabelas de tradução de labels de 4 bytes e serialização determinística de grafos CargoDist com snapshots para execução multithread.
154. `src/saveload/compat/map_sl_compat.h`, `src/saveload/compat/misc_sl_compat.h`, `src/saveload/compat/newgrf_sl_compat.h`, `src/saveload/compat/object_sl_compat.h` — Arquitetura planar (Structure of Arrays) para compressão do mapa, leitura seletiva de pré-visualização com SLC_NULL, persistência determinística de PRNG, integridade de NewGRFs via MD5 e achatamento de value objects.
155. `src/saveload/compat/order_sl_compat.h`, `src/saveload/compat/settings_sl_compat.h`, `src/saveload/compat/signs_sl_compat.h`, `src/saveload/compat/station_sl_compat.h` — Listas encadeadas em pool com padrão Memento, evolução append-only em formatos posicionais, depreciação em massa motivando TableChunks e serialização composicional de hierarquia de classes frente a formatos monolíticos legados.
156. `src/saveload/compat/storage_sl_compat.h`, `src/saveload/compat/story_sl_compat.h`, `src/saveload/compat/subsidy_sl_compat.h`, `src/saveload/compat/town_sl_compat.h` — Desserialização orientada a dados e evolução de esquema retrocompatível para chunks legados com tabelas constantes SLC_VAR, subestruturas aninhadas e descarte versionado de bytes obsoletos via SLC_NULL.
157. `src/script/script_cmd.h`, `src/script/script_config.cpp`, `src/script/script_gui.h`, `src/script/script_info.cpp` — Callbacks de comando por alias de função, fachada de GUI com forward declaration, gerenciamento de configurações em C++17 (std::optional, std::from_chars, unique_ptr) e inspeção de metadados Squirrel com limites de operações e EnumBitSet.
158. `src/script/script_info_dummy.cpp`, `src/script/script_instance.cpp`, `src/script/script_scanner.cpp`, `src/script/squirrel.cpp` — Padrão Null Object com geração dinâmica de script em memória, ciclo de vida e compatibilidade de API com guardas RAII e std::span, descoberta de scripts com hash MD5 por XOR e sandbox de memória via alocador customizado da VM Squirrel.
159. `src/script/squirrel_helper.hpp`, `src/script/squirrel_helper_type.hpp`, `src/script/squirrel_std.cpp`, `src/script/api/ai_changelog.hpp` — Metaprogramação de binding automático C++/Squirrel com templates variádicos, std::index_sequence, if constexpr e concepts C++20, alias template com alocador STL em sandbox, convenção de pilha da biblioteca padrão e documentação versionada de API em Doxygen.
160. `src/script/api/game_changelog.hpp`, `src/script/api/script_accounting.cpp`, `src/script/api/script_admin.cpp`, `src/script/api/script_airport.cpp` — Versionamento documental da API de Game Scripts, idioma RAII/Scope Guard para contabilização de custos, serialização recursiva segura Squirrel-para-JSON com limite de profundidade e fachada estática com pré-condições contratuais e despacho tipado de comandos.
161. `src/script/api/script_airport.hpp`, `src/script/api/script_asyncmode.cpp`, `src/script/api/script_base.cpp`, `src/script/api/script_basestation.cpp` — Fachada estática de fronteira com espelhamento de enums, RAII com invariante LIFO sobre a pilha da VM Squirrel, PRNG determinístico com clamping e consultas polimórficas usando std::optional, ScriptObjectRef e despacho de comandos.
162. `src/script/api/script_basestation.hpp`, `src/script/api/script_bridge.cpp`, `src/script/api/script_bridge.hpp`, `src/script/api/script_bridgelist.cpp` — Herança de interface com constantes static constexpr e filtros @api, códigos de erro hierárquicos via bit-shift, encadeamento assíncrono de comandos por callbacks com estado persistido e listas populadas ansiosamente no construtor.
163. `src/script/api/script_bridgelist.hpp`, `src/script/api/script_cargo.cpp`, `src/script/api/script_cargo.hpp`, `src/script/api/script_cargolist.cpp` — Especialização de coleções ScriptList por construtor, ponte entre enum class/EnumBitSet internos e enums da API via to_underlying e .base(), consultas econômicas de carga e iteração moderna com range-based for e EnumRange.
164. `src/script/api/script_cargolist.hpp`, `src/script/api/script_cargomonitor.cpp`, `src/script/api/script_cargomonitor.hpp`, `src/script/api/script_client.cpp` — Baixo acoplamento de cabeçalhos com tipos leves, empacotamento de chaves compostas em monitoramento stateful de leitura-e-reset exclusivo de Game Scripts (@api game) e guarda de rede com ligação interna static e std::optional.
165. `src/script/api/script_client.hpp`, `src/script/api/script_clientlist.cpp`, `src/script/api/script_clientlist.hpp`, `src/script/api/script_company.cpp` — Enums com tipo subjacente explícito (uint32_t), iteração de pools de rede com tratamento de espectadores, tradução bidirecional de IDs de companhia com OverflowSafeInt64, segregação CompanyMode/DeityMode e mutações via Command<T>::Do.
166. `src/script/api/script_company.hpp`, `src/script/api/script_companymode.cpp`, `src/script/api/script_companymode.hpp`, `src/script/api/script_controller.cpp` — Fachada de empresas com to_underlying, std::optional e anotações @api, guardião de escopo RAII para troca temporária de empresa em Game Scripts e controle de suspensão por exceções e importação de bibliotecas na pilha da VM Squirrel.
167. `src/script/api/script_controller.hpp`, `src/script/api/script_date.cpp`, `src/script/api/script_date.hpp`, `src/script/api/script_depot.cpp` — Ciclo de vida do controlador com classes friend e #ifndef DOXYGEN_API, conversão de datas entre Economy-Time e Calendar-Time com ClampTo e validação de pré-condições com despacho de comandos de renomeação de depósitos.
168. `src/script/api/script_depot.hpp`, `src/script/api/script_depotlist.cpp`, `src/script/api/script_depotlist.hpp`, `src/script/api/script_engine.cpp` — Categorização de códigos de erro por deslocamento de bits, especialização de ScriptList percorrendo pools distintos de depósitos e hangares de estações e consulta de modelos de veículos com algoritmos da STL e máscaras de refit.
169. `src/script/api/script_engine.hpp`, `src/script/api/script_enginelist.cpp`, `src/script/api/script_enginelist.hpp`, `src/script/api/script_error.cpp` — Interface fortemente tipada do catálogo de motores, lista filtrada por tipo de veículo via iterador especializado e bitset de disponibilidade por empresa, e registro global de erros com std::string_view, [[fallthrough]] e bitshift.
170. `src/script/api/script_error.hpp`, `src/script/api/script_event.cpp`, `src/script/api/script_event.hpp`, `src/script/api/script_event_types.cpp` — Macros de guarda de pré-condição e mapeamento automático de StringIDs para erros, hierarquia de eventos com discriminador explícito e fila FIFO com transferência de posse via release(), e ponte recursiva JSON-para-Squirrel com structured bindings.
171. `src/script/api/script_execmode.cpp`, `src/script/api/script_execmode.hpp`, `src/script/api/script_game.cpp`, `src/script/api/script_game.hpp` — Padrão RAII (Scope Guard) com pilha implícita e FinalRelease() fora do destrutor para alternância segura do modo de execução, fachada estática de controle global da partida com despacho de comandos por template e conversão de enum class via to_underlying().
172. `src/script/api/script_gamesettings.cpp`, `src/script/api/script_gamesettings.hpp`, `src/script/api/script_goal.cpp`, `src/script/api/script_goal.hpp` — Acesso dinâmico a metadados de configurações inteiras com controle granular de API (@api -ai), checagem de sincronia em rede e clamp de limites, além de gestão de metas e diálogos interativos com constexpr, contagem de referências RAII (ScriptObjectRef) e bitmasks de botões.
173. `src/widgets/ai_widget.h`, `src/widgets/airport_widget.h`, `src/widgets/autoreplace_widget.h`, `src/widgets/bootstrap_widget.h` — Isolamento de contratos de interface em enum : WidgetID leves, reserva dinâmica de faixas contíguas de IDs via to_underlying(), agrupamento de janelas coesas por prefixo, widgets condicionais em janela polimórfica e contratos mínimos do fluxo de bootstrap.
174. `src/widgets/bridge_widget.h`, `src/widgets/build_vehicle_widget.h`, `src/widgets/cheat_widget.h`, `src/widgets/console_widget.h` — Contratos padronizados de listas roláveis e ordenáveis com índices densos em WidgetID, composição de filtros dinâmicos e seletores (NWID_SELECTION), além do contraste arquitetural entre árvores declarativas, painéis desenhados proceduralmente e janelas de canvas único.
175. `src/widgets/date_widget.h`, `src/widgets/depot_widget.h`, `src/widgets/dock_widget.h`, `src/widgets/dropdown_widget.h` — Coesão de diálogos reutilizáveis, padrão de containers seletores (NWID_SELECTION) para adaptação multi-modal em depósitos e menus suspensos com filtro e rolagem adaptativos, e organização hierárquica de barra de ferramentas com subjanelas auxiliares por domínio.
176. `src/widgets/engine_widget.h`, `src/widgets/error_widget.h`, `src/widgets/fios_widget.h`, `src/widgets/framerate_widget.h` — Contratos de widgets com enumerações de tipo subjacente explícito (: WidgetID) para preview de veículos, diálogos de erro, layouts adaptativos de salvar/carregar (FIOS) e janelas de telemetria de desempenho em tempo real.
177. `src/widgets/game_widget.h`, `src/widgets/goal_widget.h`, `src/widgets/help_widget.h`, `src/widgets/highscore_widget.h` — Reserva de faixas de IDs em tempo de compilação com to_underlying, valores sentinela (INVALID_WIDGET), layouts dinâmicos para Game Scripts, despacho O(1) via enumeradores densos e desenho customizado em painel único.
178. `src/widgets/industry_widget.h`, `src/widgets/league_widget.h`, `src/widgets/link_graph_legend_widget.h`, `src/widgets/main_widget.h` — Coesão de contratos no domínio de indústrias e ligas, aritmética de constantes de compilação para faixas contíguas de empresas e cargas na legenda do grafo de distribuição e abstração uniforme da janela raiz do mapa.
179. `src/widgets/misc_widget.h`, `src/widgets/music_widget.h`, `src/widgets/network_chat_widget.h`, `src/widgets/network_content_widget.h` — Diálogos transversais reutilizáveis com seletores de visibilidade, convenção de prefixos em enums não escopados para áudio e chat em rede, e reserva de slots de documentação com to_underlying e NWID_SELECTION no catálogo BaNaNaS.
180. `src/widgets/network_widget.h`, `src/widgets/newgrf_debug_widget.h`, `src/widgets/newgrf_widget.h`, `src/widgets/news_widget.h` — Contratos do ciclo de vida multiplayer e do ecossistema NewGRF, combinando faixas de zoom e documentação calculadas em compile-time, sentinelas de dropdown dinâmico, seletores de modo edição/leitura e contratos multilayout de notícias.
181. `src/aircraft_cmd.h`, `src/aircraft_gui.cpp`, `src/airport_cmd.h`, `src/airport_gui.cpp` — Padrão Command com callbacks assíncronos e baixo acoplamento de cabeçalhos, listas encadeadas de partes de aeronaves, downcasts seguros, lambdas com captura por valor e janelas Window com override e [[maybe_unused]].
182. `src/articulated_vehicles.cpp`, `src/autoreplace.cpp`, `src/autoreplace_cmd.cpp`, `src/autoreplace_cmd.h` — Veículos articulados via callbacks NewGRF com structured bindings (C++17), listas ordenadas com algoritmos C++20 Ranges e projeções de ponteiro-para-membro, templates de metadados VehInfo<T> e metaprogramação de Command Traits (DEF_CMD_TRAIT).
183. `src/autoreplace_gui.cpp`, `src/autoreplace_gui.h`, `src/base_consist.cpp`, `src/base_media_func.h` — Janelas de autossubstituição com std::array, FlatSet e invalidação orientada a eventos, guarda de autocópia e EnumBitSet em composições, além de templates CRTP, constexpr, std::string_view e std::optional no parsing de base sets.
184. `src/base_media_sounds.h`, `src/bmp.cpp`, `src/bmp.h`, `src/bootstrap_gui.cpp` — Especialização completa de traits com CRTP e static inline (C++17), decodificação binária defensiva de BMP com std::vector (RAII) e tipos inteiros fixos, e interface mínima de bootstrap com widgets constexpr e compilação condicional.
185. `src/bridge_gui.cpp`, `src/bridge_map.cpp`, `src/bridge_map.h`, `src/bridge_type.h` — Semântica de movimento (&&/std::move) e GUIList ordenável na construção de pontes, travessia de mapa por deslocamento linear, acessores inline de bit-packing em tiles e tipos de domínio com enum class e EnumBitSet constexpr.
186. `src/cachecheck.cpp`, `src/cargo_type.h`, `src/cargoaction.cpp`, `src/cargoaction.h` — Verificação determinística de caches contra desync (snapshot e recálculo), tipagem forte de cargas com phantom types, EnumBitSet e C++20 std::ranges, além de functores e especialização de templates (Strategy estático) para movimentação de pacotes.
187. `src/cargomonitor.cpp`, `src/cargopacket.cpp`, `src/cargotype.cpp`, `src/cheat.cpp` — Monitoramento de cargas com remoção segura por iteradores em mapas associativos, pool allocator e ciclo de vida de CargoPacket, registro por clima usando std::visit, projeções de std::ranges e std::span, e reinicialização agregada de cheats.
188. `src/cheat_func.h`, `src/cheat_gui.cpp`, `src/clear_cmd.cpp`, `src/clear_func.h` — Separação de interfaces mínimas (_func.h) com const-correctness, janela de cheats baseada em callbacks tabelados, padrão Command e sincronização de relógios duplos (calendário/economia), além de comando em duas fases, lookup constexpr e renderização isométrica de terreno livre.
189. `src/company_cmd.h`, `src/company_gui.h`, `src/company_manager_face.h`, `src/console.cpp` — Forward declarations de enum class e Command Traits (DEF_CMD_TRAIT) para empresas, fronteira de invalidação de GUI, empacotamento de bits com std::variant, std::span e structured bindings para retratos, e núcleo do console com Construct-On-First-Use, std::optional RAII e try_emplace.
190. `src/console_gui.cpp`, `src/console_gui.h`, `src/cpu.cpp`, `src/crashlog.cpp` — GUI do console com std::deque, move semantics e auto-completar (final/override e starts_with), detecção portável de CPU em runtime via CPUID e assembly inline com preservação de EBX em PIC, e sistema de crashlog resiliente em JSON usando Template Method com isolamento de falhas por seção.
191. `src/currency.cpp`, `src/currency_func.h`, `src/currency_type.h`, `src/date_gui.cpp` — Especificações de moedas com EnumIndexArray, EnumBitSet, strong typedefs e IntervalTimer anual, além de janela modal de seleção de data com move semantics e widgets declarativos.
192. `src/date_gui.h`, `src/debug.cpp`, `src/debug_type.h`, `src/dedicated.cpp` — Callbacks com std::function (type erasure), subsistema de logging concorrente com std::atomic/mutex, std::ranges::find e parsing transacional, e daemonização POSIX com std::optional<FileHandle>.
193. `src/depot.cpp`, `src/depot_cmd.h`, `src/depot_func.h`, `src/depot_type.h` — Ciclo de vida de depósitos em Object Pool com limpeza em cascata no destrutor, strong typedef com phantom type, registro de comandos por traits e validação de encostas via bitmasks.
194. `src/dock_cmd.h`, `src/dock_gui.cpp`, `src/driver.cpp`, `src/dropdown.cpp` — Callbacks de construção aquática e barra de ferramentas com structured bindings e gui_scope, fábrica abstrata de drivers com autoprobe/rollback e widget dropdown dinâmico via std::unique_ptr.
195. `src/dropdown_common_type.h`, `src/dropdown_func.h`, `src/economy_cmd.h`, `src/effectvehicle.cpp` — Composição estática de menus por mixins e perfect forwarding, API C++20 com std::span e cláusulas requires, comando econômico tipado por trait e efeitos visuais com despacho por tabela em std::array.
196. `src/effectvehicle_func.h`, `src/elrail.cpp`, `src/elrail_func.h`, `src/engine_cmd.h` — Fábricas de veículos de efeito com enums de tamanho fixo, renderização data-driven de catenária ferroviária usando bitmasks tipados e [[likely]] (C++20), funções inline de fachada e o padrão Command com traits em tempo de compilação.
197. `src/engine_func.h`, `src/engine_gui.cpp`, `src/engine_gui.h`, `src/error.cpp` — Ciclo de vida determinístico de modelos de veículos, janelas polimórficas com layouts constexpr declarativos, ViewModel linearizado de variantes com std::span (C++20) e asserções fatais com [[noreturn]], std::source_location e std::string_view.
198. `src/error_func.h`, `src/error_gui.cpp`, `src/fios.cpp`, `src/fios.h` — Relato de erros com formatação validada em compilação e __VA_OPT__ (C++20), janelas de erro com move semantics, herança múltipla e timers via lambda, além do subsistema de arquivos usando std::filesystem sem exceções, unique_ptr, std::optional e std::tuple.
199. `src/fontcache.cpp`, `src/gamelog.cpp`, `src/gamelog.h`, `src/gamelog_internal.h` — Gerenciamento multi-provedor de caches de fonte com EnumIndexArray, std::any e std::ranges::any_of (C++20), e arquitetura de auditoria de partidas aplicando o idioma PIMPL, friend seletivo e hierarquia polimórfica de eventos.
200. `src/genworld.cpp`, `src/gfx_layout.cpp`, `src/gfx_layout_fallback.cpp`, `src/gfx_layout_fallback.h` — Orquestração determinística de geração de mapas com static inline (C++17), RAII e exceção de aborto, aliada ao sistema de layout de parágrafos com templates de policy, deleter type-erased e backend fallback expondo dados via std::span.
201. `src/spriteloader/makeindexed.h`, `src/tests/string_func.cpp`, `src/pathfinder/yapf/yapf_ship_regions.cpp`, `src/pathfinder/yapf/yapf_ship_regions.h` — Padrão Decorator em carregadores de sprites 32bpp para 8bpp, testes unitários com Catch2 destacando armadilhas de terminação nula em std::string_view, busca hierárquica A* (YAPF) em regiões aquáticas com CRTP e forward declarations para desacoplamento.
202. `src/pathfinder/yapf/yapf_type.hpp`, `src/game/game_scanner.hpp`, `src/game/game_text.cpp`, `src/blitter/common.hpp` — EnumBitSet tipado e máscaras constexpr no YAPF, padrão Template Method na descoberta de Game Scripts, reuso polimórfico do compilador strgen em tempo de execução e rasterização inteira de linhas com polimorfismo de custo zero via templates de callable.
203. `src/blitter/null.cpp`, `src/blitter/null.hpp`, `src/video/cocoa/cocoa_wnd.mm`, `src/video/opengl.cpp` — Padrões Null Object, Factory com auto-registro estático e std::unique_ptr em servidores dedicados, ponte Objective-C++/Cocoa com conversão UTF-8/UTF-16/UTF-32 no macOS e carregamento dinâmico de ponteiros OpenGL usando decltype e std::optional.
204. `src/video/win32_v.cpp`, `src/music/win32_m.cpp`, `src/music/win32_m.h`, `src/os/windows/win32.cpp` — Driver de vídeo Win32 com tabela compacta de mapeamento de teclas, reprodução MIDI em tempo real com std::unique_lock não-bloqueante e transferência de posse RAII para callbacks assíncronos, fábrica de driver com std::optional e camada PAL para chamadas Win32.
205. `src/os/windows/win32.h`, `src/os/windows/win32_main.cpp`, `src/network/core/udp.cpp`, `src/network/network_gui.cpp` — Interfaces seguras com std::string_view e std::span na camada Windows, ponto de entrada WinMain com parsing de linha de comando sem cópias, sockets UDP dual-stack com inversão de controle e proteção contra flood, e cabeçalho responsivo de GUI multiplayer com C++20.
206. `src/network/network_server.cpp`, `src/saveload/afterload.cpp`, `src/saveload/compat/vehicle_sl_compat.h`, `src/saveload/oldloader_sl.cpp`, `src/saveload/saveload.cpp` — Servidor multiplayer com streaming multi-thread via `std::mutex`, `std::condition_variable` e `std::span`, somado ao motor de serialização e retrocompatibilidade de savegames (buffers de 128 KiB, tabelas declarativas `SLC_VAR`/`SLC_NULL`, adaptadores TTO/TTD e migração pós-carregamento).
207. `src/script/api/ai/ai_controller.sq.hpp`, `src/script/api/game/game_controller.sq.hpp`, `src/script/api/script_event_types.hpp`, `src/script/api/script_group.cpp` — Bindings C++/Squirrel com especialização de templates por `ScriptType`, hierarquia polimórfica de eventos com downcast seguro via `dynamic_cast` e fachada estática de grupos usando padrão Command, RAII (`ScriptObjectRef`) e `std::optional`.
208. `src/script/api/script_group.hpp`, `src/script/api/script_grouplist.cpp`, `src/script/api/script_grouplist.hpp`, `src/script/api/script_industry.cpp` — Contratos estáticos com `static constexpr` e anotações Doxygen, preenchimento genérico de listas via templates com predicados lambda, dualidade `#ifdef DOXYGEN_API` para construtores variádicos da VM e consultas seguras ao pool de indústrias com iteradores e `const`-correctness.
209. `src/script/api/script_industry.hpp`, `src/script/api/script_industrylist.cpp`, `src/script/api/script_industrylist.hpp`, `src/script/api/script_industrytype.cpp` — Restrição de visibilidade de API por contexto (`@api -ai`), extração de flags tipadas para Squirrel, sobrecarga de templates com lambdas nativas em listas especializadas e padrão Type Object (`IndustrySpec`) integrado a callbacks NewGRF e PRNG determinístico.
210. `src/script/api/script_industrytype.hpp`, `src/script/api/script_industrytypelist.cpp`, `src/script/api/script_industrytypelist.hpp`, `src/script/api/script_info_docs.hpp` — Separação entre tipo/fábrica e instância com sentinelas hexadecimais, contraste entre iteração em tabela fixa e pools dinâmicos, especialização minimalista por herança de listas e protocolo puramente documental de metadados e versionamento de plugins/scripts.
211. `src/script/api/script_infrastructure.cpp`, `src/script/api/script_infrastructure.hpp`, `src/script/api/script_league.cpp`, `src/script/api/script_league.hpp` — Consultas estáticas de infraestrutura e custos de manutenção com EnumRange e tipo forte Money, combinadas à API de tabelas de liga em modo Deity usando constexpr, to_underlying, RAII com ScriptObjectRef e despacho determinístico de comandos.
212. `src/script/api/script_list.cpp`, `src/script/api/script_list.hpp`, `src/script/api/script_log.cpp`, `src/script/api/script_log.hpp` — Contêiner duplamente indexado (std::map e std::set) com ordenadores polimórficos (Strategy/Iterator) estáveis sob remoção, concepts C++20, ponte direta com a pilha Squirrel e logging limitado por std::deque com encapsulamento via friend class.
213. `src/script/api/script_log_types.hpp`, `src/script/api/script_map.cpp`, `src/script/api/script_map.hpp`, `src/script/api/script_marine.cpp` — Isolamento de tipos de log em header leve, adaptador defensivo de geometria de grade 2D (TileIndex e métricas Manhattan, Chebyshev e quadrática) e navegação aquática com bitmasks TrackBits e comandos de obra/remoção.
214. `src/script/api/script_marine.hpp`, `src/script/api/script_newgrf.cpp`, `src/script/api/script_newgrf.hpp`, `src/script/api/script_news.cpp` — Catálogo de erros bit-shifted para infraestrutura marítima, filtragem determinística de NewGRFs com std::byteswap (C++23), std::ranges (C++20) e std::optional, e criação de notícias personalizadas em modo Deity com fábrica de referências.
215. `src/script/api/script_news.hpp`, `src/script/api/script_object.cpp`, `src/script/api/script_object.hpp`, `src/script/api/script_objecttype.cpp` — Espelhamento seguro de enums de notícias, núcleo base da API Squirrel (contagem de referências intrusiva segura contra exceções, escopos RAII, metaprogramação variádica de comandos, ponteiro inteligente e alocador STL contabilizado) e resolução de objetos NewGRF.
216. `src/script/api/script_objecttype.hpp`, `src/script/api/script_objecttypelist.cpp`, `src/script/api/script_objecttypelist.hpp`, `src/script/api/script_order.cpp` — Fachada estatica e especializacao de ScriptList para tipos de objetos NewGRF com std::optional (C++17), range-based for e adaptacao de ordens manuais de veiculos usando C++20 Ranges (std::views::filter e std::ranges::next).
217. `src/script/api/script_order.hpp`, `src/script/api/script_priorityqueue.cpp`, `src/script/api/script_priorityqueue.hpp`, `src/script/api/script_rail.cpp` — Bitmasks e to_underlying na API de ordens, fila de prioridade em min-heap da STL com alocador customizado e contagem de referencias da VM Squirrel (RAII/refcounting), alem de validacao defensiva e despacho deterministico de comandos ferroviarios.
218. `src/script/api/script_rail.hpp`, `src/script/api/script_railtypelist.cpp`, `src/script/api/script_railtypelist.hpp`, `src/script/api/script_road.cpp` — Projecao de bitsets fortemente tipados (TrackBits, EnumBitSet) e enums dinamicos NewGRF, iteracao segura com EnumRange em listas de trilhos e geometria de conexoes rodoviarias usando distancia de Manhattan, XOR de direcoes e enum class local.
219. `src/script/api/script_road.hpp`, `src/script/api/script_roadtypelist.cpp`, `src/script/api/script_roadtypelist.hpp`, `src/script/api/script_sign.cpp` — Enums com tipo subjacente fixo e contexto ativo para estradas e bondes, filtragem por bitset tipado em construtor parametrizado de lista, e gestao de placas no mapa com RAII (ScriptObjectRef), validacao UTF-8 e callback de retorno de comando.
220. `src/script/api/script_sign.hpp`, `src/script/api/script_signlist.cpp`, `src/script/api/script_signlist.hpp`, `src/script/api/script_station.cpp` — Controle granular de exposicao AI/GameScript via diretivas de API, construtores variadicos via HSQUIRRELVM com FillList e lambdas sobre pools de entidades, e consultas de carga e CargoDist unificadas por templates com parametros booleanos nao-tipo.
221. `src/script/api/script_station.hpp`, `src/script/api/script_stationlist.cpp`, `src/script/api/script_stationlist.hpp`, `src/script/api/script_story_page.cpp` — Fachada estatica de estacoes e CargoDist com bitmasks, listas com lambdas, RAII em CargoCollector, templates por valor de enum com [[fallthrough]] e despacho de comandos de Story Book via ScriptObjectRef.
222. `src/script/api/script_story_page.hpp`, `src/script/api/script_storypageelementlist.cpp`, `src/script/api/script_storypageelementlist.hpp`, `src/script/api/script_storypagelist.cpp` — Constantes static constexpr, enums de largura fixa (: uint8_t) via to_underlying e bit-packing para botoes do Story Book, alem de listas filtraveis de paginas e elementos com guard clauses e lambdas.
223. `src/script/api/script_storypagelist.hpp`, `src/script/api/script_subsidy.cpp`, `src/script/api/script_subsidy.hpp`, `src/script/api/script_subsidylist.cpp` — Controle de exposicao de API (@api -ai), pares discriminados tipo/indice para subsidios, calculo de datas no relogio economico (TimerGameEconomy), comandos deterministicos e listas com filtragem direta pela VM Squirrel.
224. `src/script/api/script_subsidylist.hpp`, `src/script/api/script_testmode.cpp`, `src/script/api/script_testmode.hpp`, `src/script/api/script_text.cpp` — Compilacao condicional DOXYGEN_API para construtores variadicos, padrao RAII Scope Guard com disciplina LIFO e callback no modo teste, e manipulacao da pilha Squirrel com std::string_view, starts_with (C++20) e std::optional.
225. `src/script/api/script_text.hpp`, `src/script/api/script_tile.cpp`, `src/script/api/script_tile.hpp`, `src/script/api/script_tilelist.cpp` — Hierarquia polimorfica de textos com std::variant, std::span (C++20) e static inline, fachada topografica com validacao de bitmasks de declive e TileArea, e suspensao cooperativa por orcamento de opcodes com BitmapTileArea e std::none_of.
226. `src/script/api/script_tilelist.hpp`, `src/script/api/script_town.cpp`, `src/script/api/script_town.hpp`, `src/script/api/script_townlist.cpp` — Execução suspendível com std::optional<iterator>, fachada estática de cidades com RAII (ScriptObjectRef), to_underlying em enums, padrão Command e preenchimento genérico de listas via templates e EnumRange.
227. `src/script/api/script_townlist.hpp`, `src/script/api/script_tunnel.cpp`, `src/script/api/script_tunnel.hpp`, `src/script/api/script_types.hpp` — Construtores variádicos via pilha HSQUIRRELVM com #ifdef DOXYGEN_API, C++17 structured bindings, encadeamento assíncrono de comandos por callbacks, erros particionados por bitshift e ciclo de vida de handles opacos (using).
228. `src/script/api/script_vehicle.cpp`, `src/script/api/script_vehicle.hpp`, `src/script/api/script_vehiclelist.cpp`, `src/script/api/script_vehiclelist.hpp` — Simulação de custos com DoCommandFlag::QueryCost e structured bindings, constantes constexpr de sentinela, mapeamento N-para-1 de erros e consultas de frota com lambdas composáveis e leitura manual da pilha Squirrel.
229. `src/script/api/script_viewport.cpp`, `src/script/api/script_viewport.hpp`, `src/script/api/script_waypoint.cpp`, `src/script/api/script_waypoint.hpp` — Segregação de API por @api game para controle de câmera local versus comandos sincronizados em rede, herança de fachada de estações-base, validação bitwise com HasExactlyOneBit e macros de enum como bitset.
230. `src/script/api/script_waypointlist.cpp`, `src/script/api/script_waypointlist.hpp`, `src/script/api/script_window.cpp`, `src/script/script_gui.cpp` — Filtragem de waypoints por lambdas e iteração range-based sobre ordens de veículos, proteção single-player com Clamp e GetWidget<NWidgetBase> na manipulação de janelas e polimorfismo de configuração na GUI de scripts.
231. `src/widgets/object_widget.h`, `src/widgets/order_widget.h`, `src/widgets/osk_widget.h`, `src/widgets/picker_widget.h` — Contratos de widgets com enums tipados (WidgetID), painéis seletores dinâmicos (NWID_SELECTION), aritmética em enumeradores para faixas contíguas de teclas e particionamento de IDs com deslocamento de bits (1 << 16) em janelas base reutilizáveis.
232. `src/widgets/rail_widget.h`, `src/widgets/road_widget.h`, `src/widgets/screenshot_widget.h`, `src/widgets/script_widget.h` — Desambiguação de prefixos em enums sem escopo entre subsistemas ferroviário e rodoviário, constantes de offset para dimensões de plataforma, sentinela INVALID_WIDGET para dropdowns dinâmicos e dimensionamento de faixas em tempo de compilação com MAX_COMPANIES.
233. `src/widgets/settings_widget.h`, `src/widgets/sign_widget.h`, `src/widgets/smallmap_widget.h`, `src/widgets/station_widget.h` — Conversão segura de enum class em tempo de compilação com to_underlying, acoplamento posicional de enumeradores para máscaras de bits de facilidades de estação, controles condicionais por camada do minimapa e desambiguação de prefixos de listas.
234. `src/widgets/statusbar_widget.h`, `src/widgets/story_widget.h`, `src/widgets/subsidy_widget.h`, `src/widgets/terraform_widget.h` — Particionamento de barra de status para redesenho seletivo, paginação desacoplada para conteúdo dinâmico de Game Scripts, virtualização leve com painel e barra de rolagem e aliasing de enumeradores para intervalos semi-abertos de ferramentas.
235. `src/widgets/timetable_widget.h`, `src/widgets/toolbar_widget.h`, `src/widgets/town_widget.h`, `src/widgets/transparency_widget.h` — Painéis sincronizados sob rolagem compartilhada, marcadores de offset e sentinela de contagem em barras principais responsivas, reuso condicional de janelas entre jogo e editor de cenários e mapeamento posicional O(1) de camadas de transparência.
236. `src/widgets/tree_widget.h`, `src/widgets/vehicle_widget.h`, `src/widgets/viewport_widget.h`, `src/widgets/waypoint_widget.h` — Contratos de enums tipados (`: WidgetID`) para janelas de árvores, veículos, viewports auxiliares e waypoints, destacando seletores empilhados (`NWidgetStacked`), IDs dinâmicos por deslocamento base e widgets puramente lógicos de atalhos.
237. `src/aircraft_cmd.cpp`, `src/build_vehicle_gui.cpp`, `src/company_cmd.cpp`, `src/company_gui.cpp` — Máquina de estados finitos de aeroportos com especialização de templates, layouts declarativos `constexpr` com comparadores memoizados, Object Pools com `PostDestructor` e tabelas financeiras orientadas a dados com `std::initializer_list`.
238. `src/console_cmds.cpp`, `src/depot_gui.cpp`, `src/disaster_vehicle.cpp`, `src/economy.cpp` — Comandos de console com `std::span`/`std::optional` e timers baseados em lambda, reuso de layout em depósitos com padrão Command assíncrono, RAII de contexto global em desastres e motor econômico determinístico com containers fortemente indexados.
239. `src/engine.cpp`, `src/fileio.cpp`, `src/fios_gui.cpp`, `src/framerate_gui.cpp` — Polimorfismo fechado com `std::variant` e `static_assert` em modelos de veículos, VFS multiplataforma com `<filesystem>` sem exceções e `std::string_view`, pré-inspeção de savegames e profiler em tempo real com ring buffer `std::array` e sincronização `std::mutex`/`std::atomic`.
240. `src/genworld_gui.cpp`, `src/gfx.cpp`, `src/gfx_layout_icu.cpp`, `src/gfx_layout_icu.h` — Interface de geração procedural com painéis condicionais por clima, núcleo gráfico 2D com `std::variant`, Strategy/Factory de blitters e dirty blocks, além de layout tipográfico ICU/HarfBuzz com Policy/Traits estáticos, `std::span` e semântica de movimento.
241. `src/gfxinit.cpp`, `src/gfxinit.h`, `src/goal.cpp`, `src/goal_cmd.h` — Carregamento de gráficos base com std::span, RAII via std::unique_ptr, verificação MD5, Object Pool de metas, comandos determinísticos em duas fases com std::tuple e registro via DEF_CMD_TRAIT.
242. `src/goal_gui.cpp`, `src/goal_gui.h`, `src/goal_type.h`, `src/graph_gui.cpp` — Polimorfismo de janelas e árvores de widgets declarativos/dinâmicos, tipagem forte com enum class, EnumBitSet e PoolID com phantom tag, além de segurança numérica com OverflowSafeInt64 e invalidação cruzada em gráficos.
243. `src/graph_gui.h`, `src/ground_vehicle.cpp`, `src/group_cmd.cpp`, `src/group_cmd.h` — CRTP com instanciação explícita de templates para física inteira determinística em 64 bits, fachadas minimalistas de GUI, cache O(1) de estatísticas hierárquicas de grupos, forward declaration de enum class e callbacks assíncronos de rede.
244. `src/group_gui.cpp`, `src/group_gui.h`, `src/gui.h`, `src/heightmap.cpp` — Achatamento recursivo de árvores em listas planas com View-Model constexpr e std::ranges::sort com lambda com cache, contraste entre cabeçalho agregador legado e modularização, e leitura defensiva de heightmaps com ponto fixo e std::span.
245. `src/heightmap.h`, `src/help_gui.cpp`, `src/help_gui.h`, `src/highscore.cpp` — APIs desacopladas com std::string_view e cabeçalhos zero-dependência, busca de manuais com std::optional e std::string::starts_with (C++20), e ranking com std::ranges::find_if, std::move_backward, FileHandle RAII e compatibilidade binária legada.
246. `src/highscore.h`, `src/highscore_gui.cpp`, `src/hotkeys.cpp`, `src/house_type.h` — Tabelas de recordes com std::array aninhado e contrato binário, herança de janelas com override e interceptação de teclado, parsing zero-copy de atalhos com std::string_view, std::optional e proteção contra Static Initialization Order Fiasco, além de forward declarations e EnumBitSet para gatilhos de casas.
247. `src/industry_cmd.cpp`, `src/industry_cmd.h`, `src/industry_gui.cpp`, `src/industry_type.h` — Simulação de indústrias com Pool Allocator, FlatSet indexado por tipo e destrutor seguro, padrão Command com DEF_CMD_TRAIT, interface GUI-NewGRF usando std::bitset e std::span (C++20), e tipagem forte de identificadores via Phantom Tag (PoolID) com constantes constexpr.
248. `src/ini.cpp`, `src/ini_load.cpp`, `src/landscape.cpp`, `src/landscape_cmd.h` — Persistência atômica de configurações INI (fdatasync e std::filesystem::rename sem exceções), parser em memória desacoplado por Template Method com lambdas e const-correctness, despacho O(1) de tiles via EnumIndexArray com std::unique_ptr e projeção 2D para 3D por ponto fixo, além de comandos com std::tuple e CommandFlag::NoTest.
249. `src/landscape_type.h`, `src/language.h`, `src/league_cmd.cpp`, `src/league_cmd.h` — Enumeradores compactos de clima e bordas com EnumBitSet constexpr, layout binário de pacotes de idioma verificado por static_assert e buscas C++20 com std::ranges::find e suporte opcional a ICU, além de pools acoplados e comandos CRUD de tabelas de liga para GameScripts (OWNER_DEITY) retornando std::tuple.
250. `src/league_gui.cpp`, `src/league_gui.h`, `src/league_type.h`, `src/livery.h` — Janelas de liga com GUIList de reconstrução sob demanda, layout adaptado a RTL e tabela de lookup com bit-shift, fachada enxuta de GUI para mínimo acoplamento, referências discriminadas (Link) com PoolID dimensionados por capacidade e sistema de pinturas 2CC usando enums iteráveis, EnumBitSet limitado e to_underlying().
251. `src/main_gui.cpp`, `src/misc.cpp`, `src/misc_cmd.cpp`, `src/misc_cmd.h` — Controle do viewport principal com zoom em potências de 2, inicialização determinística de partidas com hash BLAKE2b (std::chrono e std::array) e comandos financeiros e de pausa em duas fases registrados via DEF_CMD_TRAIT e enum class compacto.
252. `src/misc_gui.cpp`, `src/music.cpp`, `src/music_gui.cpp`, `src/newgrf.cpp` — Layout declarativo de janelas auxiliares (NWidgetPart), carregamento BaseMedia de música com std::optional e especialização explícita de templates, gerenciamento de playlists com EnumIndexArray e std::move e núcleo NewGRF usando std::ranges::find com projeções (C++20) e std::span.
253. `src/newgrf_act5.h`, `src/newgrf_airport.cpp`, `src/newgrf_airport.h`, `src/newgrf_airporttiles.cpp` — Metadados de Action 5 com std::string_view e std::span, registro e override de aeroportos e tiles NewGRF com semântica de movimento (std::move), encapsulamento via friend, provas de limite em compilação (static_assert), padrão Resolver/Scope com std::optional e protocolo binário NFO.
254. `src/newgrf_airporttiles.h`, `src/newgrf_animation_base.h`, `src/newgrf_animation_type.h`, `src/newgrf_badge.cpp` — Composição de escopos Self/Parent em tiles de aeroporto, motor genérico de animação NewGRF com CRTP, policies e ponteiro de função como parâmetro de template, especialização total AnimationInfo<void> e registro recursivo de Badges com proteção contra invalidação de iteradores.
255. `src/newgrf_badge_config.cpp`, `src/newgrf_badge_config.h`, `src/newgrf_badge_gui.cpp`, `src/newgrf_badge_gui.h` — Persistência de preferências de Badges com static inline const e StringConsumer, desacoplamento via forward declarations, ordenação de colunas na GUI com operator<=> (C++20), structured bindings, FlatSet e fábricas de itens/filtros combinando std::unique_ptr e std::shared_ptr.
256. `src/newgrf_badge_type.h`, `src/newgrf_canal.cpp`, `src/newgrf_canal.h`, `src/newgrf_cargo.cpp` — Tipagem forte com StrongType::Typedef e especialização de std::hash para badges, resolvers polimórficos de canais e cargas NewGRF com EnumIndexArray, máscaras bitwise de conectividade e tabelas de tradução via std::span.
257. `src/newgrf_cargo.h`, `src/newgrf_class.h`, `src/newgrf_class_func.h`, `src/newgrf_commons.cpp` — Templates genéricos com static_assert, static inline e algoritmos std::ranges para classes NewGRF, declarações antecipadas de cargas e gerenciamento de overrides com mapeamento estável de IDs e semântica de movimento.
258. `src/newgrf_commons.h`, `src/newgrf_config.cpp`, `src/newgrf_debug.h`, `src/newgrf_debug_gui.cpp` — Layouts dinâmicos de sprites com union e pré-processamento por registradores, configuração de NewGRFs com cópia profunda e std::optional, e GUI de depuração usando Concepts C++20, FlatSet, std::variant, bit-packing e interface polimórfica de introspecção.
259. `src/newgrf_engine.cpp`, `src/newgrf_engine.h`, `src/newgrf_generic.cpp`, `src/newgrf_generic.h` — Motor NewGRF de veículos com wagon overrides, composição de múltiplos escopos em cadeia, adaptação de estados de aeronaves para compatibilidade TTDPatch e callbacks genéricos em Chain of Responsibility com ordem LIFO em std::list e fast-path inline.
260. `src/newgrf_gui.cpp`, `src/newgrf_house.cpp`, `src/newgrf_house.h`, `src/newgrf_industries.cpp` — GUI de configuração NewGRF com if com inicializador e buffers na pilha, gestão de casas com padrão Null Object, designated initializers e composição hierárquica casa-cidade, além de overrides de indústrias com codificação bitwise NFO, [[fallthrough]] e consultas espaciais Manhattan.
261. `src/newgrf_industries.h`, `src/newgrf_industrytiles.cpp`, `src/newgrf_industrytiles.h`, `src/newgrf_object.cpp` — Resolvedores NewGRF de indústrias, tiles e objetos com std::optional para escopo pai lazy, [[fallthrough]], std::span, empacotamento bit a bit, fallback seguro (Null Object) e instanciação explícita de templates.
262. `src/newgrf_object.h`, `src/newgrf_profiling.cpp`, `src/newgrf_profiling.h`, `src/newgrf_properties.h` — Strong IDs com PoolID e EnumBitSet em objetos NewGRF, profiling de Action 2 com std::chrono, std::visit sobre std::variant e TimeoutTimer com lambda, além de enum PropertyID : uint8_t para propriedades de Action 0 e Callback 0x36.
263. `src/newgrf_railtype.cpp`, `src/newgrf_railtype.h`, `src/newgrf_roadstop.cpp`, `src/newgrf_roadstop.h` — Resolução de sprites e tradução bidirecional por labels de tipos ferroviários com pseudoaleatoriedade sem estado e paradas rodoviárias NewGRF usando lambdas locais, std::array, std::optional, EnumBitSet e downcasts verificados.
264. `src/newgrf_roadtype.cpp`, `src/newgrf_roadtype.h`, `src/newgrf_sound.cpp`, `src/newgrf_spritegroup.cpp` — Tipos rodoviários e de bonde com if-inicializador (C++17), pool encapsulado e leitura binária versionada de sons NewGRF, e motor central de SpriteGroups (Action 2) com std::ranges::find projetado e operator<=> (C++20).
265. `src/newgrf_station.cpp`, `src/newgrf_station.h`, `src/newgrf_storage.cpp`, `src/newgrf_text.cpp` — Estações ferroviárias NewGRF com bit-stuffing (SB), cache mutable para memoização em métodos const e mapas de layouts, armazenamento persistente anti-desync com singleton imortal e conversão de textos Action 04 com TypedIndexContainer e std::string_view.
266. `src/newgrf_text.h`, `src/newgrf_text_type.h`, `src/newgrf_town.cpp`, `src/newgrf_town.h` — Internacionalização NewGRF com std::string_view, std::optional, std::span, StrongType::Typedef e std::shared_ptr, além de resolvers de variáveis de cidades usando templates abreviados (auto), std::invoke com ponteiros-para-membro e polimorfismo de escopos.
267. `src/newgrf_townname.cpp`, `src/newgrf_townname.h`, `src/news_cmd.h`, `src/news_gui.cpp` — Geração recursiva determinística de nomes de cidades com std::ranges::find por projeção e emplace_back, combinada a comandos tipados (DEF_CMD_TRAIT) e interface de notícias com std::visit sobre std::variant, iteradores sentinela e árvores de widgets constexpr.
268. `src/news_gui.h`, `src/object.h`, `src/object_cmd.cpp`, `src/object_cmd.h` — Fachadas públicas de baixo acoplamento com cabeçalhos *_type.h, argumentos padrão e const-correctness, ao lado do padrão Object Pool para objetos multi-tile iterados via TileArea, callbacks NewGRF tipados e flags de comando (NoTest, Deity e Auto).
269. `src/object_gui.cpp`, `src/order_backup.cpp`, `src/order_backup.h`, `src/order_cmd.cpp` — Seletor gráfico baseado em templates de callbacks (PickerWindow) e std::span, padrão Memento com std::move, herança múltipla e friend seletivo para backup de ordens por ClientID, e núcleo de OrderList validado por static_assert e bitsets tipados.
270. `src/order_cmd.h`, `src/order_gui.cpp`, `src/osk_gui.cpp`, `src/palette.cpp` — Serialização de rede via sobrecarga de operator<< e operator>> independente de endianness, tabelas de consulta data-driven na GUI de ordens, teclado virtual com EnumBitSet e static inline (C++17), e quantização de paletas com std::recursive_mutex, memoização em std::array, if com inicializador e técnica SWAR.
271. `src/pbs.cpp`, `src/picker_func.h`, `src/picker_gui.cpp`, `src/progress.cpp` — Despacho polimórfico por tipo de tile com bitsets tipados na sinalização PBS, desacoplamento de interfaces non-GUI, registro RAII com Meyer's Singleton e parsing moderno (std::from_chars, std::ranges::find), e controle de estado modal respeitando a ODR.
272. `src/progress.h`, `src/rail.cpp`, `src/rail_cmd.cpp`, `src/rail_cmd.h` — Funções inline com declaração extern local, aritmética de ponteiros e recursão de ponto fixo em bitsets ferroviários, projeções com std::ranges::find e EnumIndexArray, além do padrão Command determinístico com traits (DEF_CMD_TRAIT) e callbacks.
273. `src/rail_gui.cpp`, `src/rail_gui.h`, `src/rail_type.h`, `src/random_access_file.cpp` — Interface de construção ferroviária com tabelas static constexpr e disparo via Command::Post, strong typing com phantom tags e bitsets de 64 bits, forward declarations em cabeçalhos de GUI e leitor binário bufferizado independente de endianness com suporte a arquivos tar.
274. `src/random_access_file_type.h`, `src/rev.h`, `src/road.cpp`, `src/road_cmd.cpp` — Semântica não-copiável (= delete) com destrutor virtual e buffer embutido, isolamento de metadados de build via extern const std::string_view, extração tipada com std::get na conectividade viária e unificação de estradas e bondes por bitsets particionados com C++20 Ranges.
275. `src/road_cmd.h`, `src/road_func.h`, `src/road_gui.cpp`, `src/road_gui.h` — Comandos rodoviários com retorno composto em std::tuple e flags Deity/NoTest, álgebra de bits inline e cálculo inteiro determinístico sem ponto flutuante, além da GUI de estradas e bondes com callbacks encadeados, filtragem por RoadTramTypes e validações NewGRF.
276. `src/road_internal.h`, `src/road_map.cpp`, `src/road_type.h`, `src/roadstop.cpp` — Encapsulamento por cabeçalhos internos, acessores de mapa polimórficos por dados sobre enum class, tipagem forte com tags fantasma e EnumBitSet, e pool de objetos com posse compartilhada em paradas drive-through.
277. `src/roadveh_cmd.cpp`, `src/roadveh_cmd.h`, `src/roadveh_gui.cpp`, `src/safeguards.h` — Simulação e comandos de veículos rodoviários com static_assert, especialização de templates e DEF_CMD_TRAIT, renderização de GUI com RAII e reuso de buffers, além de barreira de macros bloqueando APIs inseguras de C.
278. `src/screensaver.cpp`, `src/screensaver.h`, `src/screenshot.cpp`, `src/screenshot.h` — Ciclo de vida de temporizadores via std::unique_ptr e RNG local anti-desync no modo screensaver, cabeçalhos de interface mínima e pipeline de capturas com ProviderManager, std::ranges::find e inicializadores designados do C++20.
279. `src/screenshot_bmp.cpp`, `src/screenshot_gui.cpp`, `src/screenshot_gui.h`, `src/screenshot_pcx.cpp` — Codificadores BMP e PCX auto-registrados com serialização binária portável (Little-Endian), streaming em faixas e compressão RLE, integrados à janela declarativa de capturas com widgets aninhados e dynamic_cast.
280. `src/screenshot_png.cpp`, `src/settingentry_gui.cpp`, `src/settingentry_gui.h`, `src/settings.cpp` — Interoperação C/C++ com libpng (setjmp/longjmp e if constexpr com std::endian do C++20), árvore de configurações nos padrões Composite e Template Method com static inline, e motor de persistência INI/savegame com Construct-On-First-Use e versionamento de esquema.
281. `src/settings_cmd.h`, `src/settings_func.h`, `src/settings_gui.cpp`, `src/settings_gui.h` — Comandos sincronizados em rede com `DEF_CMD_TRAIT`, API de persistência INI usando `std::string_view` e forward declarations, e janelas de configurações com templates estáticos, `std::ranges::find` (C++20) e `enum class` fortemente tipados.
282. `src/settings_table.cpp`, `src/settings_table.h`, `src/ship_cmd.cpp`, `src/ship_cmd.h` — Arquitetura orientada a tabelas de configuração (`SettingTable`, `extern` e `std::array`) com callbacks reativos, aliada à simulação e construção de navios com especialização explícita de templates, busca BFS com containers `static` reutilizados e retorno `CommandCost` com parâmetro de saída por ponteiro duplo.
283. `src/ship_gui.cpp`, `src/signal.cpp`, `src/signature.cpp`, `src/signature.h` — Renderização polimórfica de navios com suporte a RTL e zoom, propagação de sinais ferroviários com `static_assert`, tabelas `constexpr` e container plano cache-friendly (`SmallSet`), e fachada mínima de validação criptográfica Ed25519/BLAKE2b com buffers `std::array` na pilha.
284. `src/signs.cpp`, `src/signs_cmd.h`, `src/signs_func.h`, `src/signs_gui.cpp` — Ciclo de vida de placas em Object Pool com destrutor RAII e indexação espacial em k-d tree, comandos multi-valor via `std::tuple` e callbacks assíncronos, const-correctness e janela de listagem com herança múltipla (mixin), filtragem sem cópia (`std::string_view`) e ordenação natural.
285. `src/signs_type.h`, `src/slider.cpp`, `src/slider_func.h`, `src/slope_func.h` — Tipagem forte zero-cost com `PoolID` e tag struct, widget slider com `std::optional`, `std::array`, sobrecarga `inline` adaptadora e espelhamento RTL, além de operações bitwise `static constexpr` para manipulação de inclinações de terreno isométrico.
286. `src/smallmap_gui.cpp`, `src/smallmap_gui.h`, `src/social_integration.cpp`, `src/sound.cpp` — Minimapa com designated initializers (C++20) e `enum class`, plugins nativos com C ABI, RAII e templates variádicos, além de carregamento sob demanda de efeitos sonoros com `shared_ptr` e tabelas `constexpr`.
287. `src/soundloader.cpp`, `src/soundloader_func.h`, `src/soundloader_opus.cpp`, `src/soundloader_raw.cpp` — Pipeline de decodificação de áudio via Chain of Responsibility e `ProviderManager` com instanciação explícita de templates, `std::byte`, auto-registro estático, RAII sobre `opusfile` e fallback PCM com operações bitwise.
288. `src/soundloader_type.h`, `src/soundloader_wav.cpp`, `src/soundresampler_soxr.cpp`, `src/soundresampler_type.h` — Contratos polimórficos com CRTP e registro RAII, parser RIFF/WAVE com strong typing e `if constexpr` sobre `std::endian` (C++20), e reamostragem com `libsoxr`, `std::span` e `swap` sem cópia.
289. `src/source_type.h`, `src/sprite.cpp`, `src/sprite.h`, `src/spritecache.cpp` — Identificador de origem de carga com Concepts e `operator<=>` (C++20), composição polimórfica de sprites pai/filho com `std::span` e `constexpr`, e cache LRU de sprites com pool alinhado e `unique_ptr`.
290. `src/spritecache_internal.h`, `src/spritecache_type.h`, `src/station.cpp`, `src/station_cmd.cpp` — Cabeçalho interno para testes unitários, Flexible Array Member (`std::byte[]`) e `EnumBitSet`, ciclo de vida de estações com pool, k-d tree e limpeza em cascata, e comandos determinísticos genéricos com `CommandCost`.
291. `src/station_cmd.h`, `src/station_func.h`, `src/station_gui.cpp`, `src/station_gui.h` — Comandos de estações com Command Traits, cálculos de infraestrutura e interface de estações com Policy-Based Design e callbacks.
292. `src/station_kdtree.h`, `src/station_layout_type.h`, `src/station_map.h`, `src/statusbar_gui.cpp` — Índice espacial K-d Tree com functors para estações, layouts com `std::span` e sentinel C++20, bit-packing em `station_map.h` e barra de status com RAII de clipping.
293. `src/statusbar_gui.h`, `src/stdafx.h`, `src/story.cpp`, `src/story_cmd.h` — Contrato de invalidação da barra de status, cabeçalho pré-compilado (`stdafx.h`) multiplataforma, pools de `StoryPage` com destrutor em cascata e comandos Deity de GameScript.
294. `src/story_gui.cpp`, `src/story_type.h`, `src/string.cpp`, `src/stringfilter.cpp` — Janela do Livro de Histórias com `GUIList` e cache `mutable`, cabeçalho leve `story_type.h`, manipulação UTF-8 segura com `std::span`/`InPlaceReplacement` e tokenizador `StringFilter` com máquina de estados e lambda.
295. `src/stringfilter_type.h`, `src/strings.cpp`, `src/strings_internal.h`, `src/subsidy.cpp` — Proteção `= delete` contra `nullptr` em `std::string_view`, motor de tradução i18n com `std::visit` e structured bindings, fatias zero-copy `subspan` + concepts C++20 em `StringParameters` e ciclo de vida/cache de subsídios.
296. `src/subsidy_cmd.h`, `src/subsidy_func.h`, `src/subsidy_gui.cpp`, `src/survey.cpp` — Comando de subsídio com serialização endian-safe, scroll virtual e layout RTL na janela de subsídios e coleta de telemetria JSON com compilação condicional em `survey.cpp`.
297. `src/terraform_cmd.h`, `src/terraform_gui.cpp`, `src/terraform_gui.h`, `src/textbuf.cpp` — Comandos de terraplanagem com retorno em tupla, GUI com RAII e iteração em `TileArea`, fachada minimalista e buffer de texto UTF-8 com `std::optional` e IME.
298. `src/textbuf_gui.h`, `src/texteff.cpp`, `src/texteff.hpp`, `src/textfile_gui.cpp` — Diálogos de entrada com `EnumBitSet` e semântica de movimento, efeitos de texto no viewport com `std::ranges` C++20 e visualizador de textos/Markdown com reflow incremental.
299. `src/textfile_type.h`, `src/tile_cmd.h`, `src/tilearea.cpp`, `src/tilearea_airport.h` — Enum class com marcadores de intervalo, metadados de tile, função fábrica de áreas ortogonais/diagonais e iterador filtrante compatível com STL e sentinela C++20.
300. `src/tilearea_airportlayout.h`, `src/tilearea_bitmap.cpp`, `src/tilearea_bitmap.h`, `src/tilearea_diagonal.cpp` — Iterador sobre `std::span` para layouts de aeroporto, `BitmapTileArea` com `std::vector<bool>`, structured bindings e sentinela C++20, além de geometria diagonal com rotação de 45° e clipping.
301. `src/tilearea_diagonal.h`, `src/tilearea_orthogonal.cpp`, `src/tilearea_orthogonal.h`, `src/tilearea_spiral.cpp` — Áreas diagonais e ortogonais (AABB), iteradores inline de alta performance com sentinela C++20 e máquina de estados do percurso em espiral.
302. `src/tilearea_wrapper.h`, `src/timetable_cmd.cpp`, `src/timetable_cmd.h`, `src/timetable_gui.cpp` — Polimorfismo estático com concepts C++20 e `std::variant` em `tilearea_wrapper.h`, comandos de horários com `DEF_CMD_TRAIT` e previsão de horários desacoplada na GUI.
303. `src/toolbar_gui.cpp`, `src/toolbar_gui.h`, `src/town_cmd.cpp`, `src/town_cmd.h` — Barra principal com mixins de templates, *move semantics* e hotkeys, gerenciamento do pool e K-d Tree de cidades e comandos de cidade retornando `std::tuple`.
304. `src/town_gui.cpp`, `src/town_kdtree.h`, `src/townname.cpp`, `src/townname_func.h` — Janelas declarativas e bitsets de ações em cidades, K-d Tree com functor de coordenadas e geração procedural determinística de nomes de cidades com unicidade em O(log N).
305. `src/townname_type.h`, `src/track_func.h`, `src/train_cmd.cpp`, `src/train_cmd.h` — Conjunto de unicidade `std::set` para nomes de cidades, conversões inline de trilhos com bitmasks/`std::optional`, simulação ferroviária com cadeia de vagões e separação de comandos de rede vs sub-comandos.
306. `src/train_gui.cpp`, `src/transparency_gui.cpp`, `src/transparency_gui.h`, `src/transport_type.h` — GUI de trens com RAII e renderização de composições, janela de transparência com bitsets e widgets declarativos, e tipos fundamentais de transporte (`enum class`).
307. `src/tree_cmd.cpp`, `src/tree_cmd.h`, `src/tree_gui.cpp`, `src/tunnel_map.cpp` — Lógica de árvores com bitfields e geração de paisagem, traits de rede em `tree_cmd.h`, janela de plantio dinâmica e busca espacial em túneis sem armazenar tiles intermediários.
308. `src/tunnel_map.h`, `src/tunnelbridge.h`, `src/tunnelbridge_cmd.cpp`, `src/tunnelbridge_cmd.h` — Acessores bitwise inline de túneis, utilitários compartilhados de pontes/túneis, comandos usando `std::ranges`/`std::span` com customização NewGRF e callbacks.
309. `src/vehicle.cpp`, `src/vehicle_cmd.cpp`, `src/vehicle_cmd.h`, `src/vehicle_gui.cpp` — Núcleo da hierarquia `Vehicle` com Object Pool e hash espacial do viewport, comandos determinísticos retornando `std::tuple` e GUI base de veículos com templates e ordenação polimórfica.
310. `src/vehicle_gui.h`, `src/vehicle_gui_base.h`, `src/vehiclelist.cpp`, `src/vehiclelist_cmd.h` — Fachada e classe base de listas de veículos com algoritmos STL, construção de listas com lambdas/bit-packing/fallthrough e serialização binária via operadores `<<` e `>>`.
311. `src/viewport.cpp`, `src/viewport_cmd.h`, `src/viewport_gui.cpp`, `src/viewport_kdtree.h` — Motor de renderização isométrica (`viewport.cpp`), comandos de câmera, janela de viewport extra declarativa e K-d Tree espacial usando `std::variant` e `operator<=>` (C++20).
312. `src/viewport_sprite_sorter.h`, `src/viewport_sprite_sorter_sse4.cpp`, `src/void_cmd.cpp`, `src/water.h` — Ordenador de sprites 3D orientado a SIMD com intrínsecos SSE4.1 e `static_assert`, tiles `Void` com *designated initializers* (C++20) e aritmética determinística no subsistema de água.
313. `src/water_cmd.cpp`, `src/water_cmd.h`, `src/waypoint.cpp`, `src/waypoint_cmd.cpp` — Simulação de inundação com subcomandos tipados e lookup tables, comandos de construção aquática e ciclo de vida/comandos de waypoints com RAII e sincronização de pools.
314. `src/waypoint_cmd.h`, `src/waypoint_func.h`, `src/waypoint_gui.cpp`, `src/widget.cpp`, `src/window.cpp` — Comandos de waypoint com `std::tuple`/callbacks, GUI unificada em duas fases, motor de widgets com escalonamento e suporte RTL, e gerenciador de janelas (`window.cpp`) com deleção adiada e C++20 em `WindowDesc`.

---

## Catálogo Completo por Módulo (Etapas)

### Etapa 1 — Entrada, Loop Principal, Mapa, Tiles e Pools
- `src/os/unix/unix_main.cpp`
- `src/openttd.h` · `src/openttd.cpp`
- `src/timer/timer_game_tick.h` · `src/timer/timer_game_tick.cpp`
- `src/map_type.h` · `src/map_func.h` · `src/map.cpp`
- `src/tile_type.h` · `src/tile_map.h` · `src/tile_map.cpp`
- `src/core/pool_type.hpp` · `src/core/pool_func.hpp` · `src/core/pool_func.cpp`

### Etapa 2 — Comandos, Determinismo e Utilitários Centrais de C++
- `src/command_type.h` · `src/command_func.h` · `src/command.cpp`
- `src/core/random_func.hpp` · `src/core/random_func.cpp`
- `src/core/backup_type.hpp`
- `src/core/strong_typedef_type.hpp`
- `src/core/enum_type.hpp`

### Etapa 3 — Simulação de Negócios: Empresas, Economia, Cargas e Veículos
- `src/company_type.h` · `src/company_base.h` · `src/company_func.h`
- `src/economy_type.h` · `src/economy_base.h` · `src/economy_func.h`
- `src/cargopacket.h`
- `src/vehicle_type.h` · `src/vehicle_base.h` · `src/vehicle_func.h`

### Etapa 4 — Pathfinding (Algoritmo A\* / YAPF)
- `src/pathfinder/pathfinder_type.h` · `src/pathfinder/pathfinder_func.h`
- `src/pathfinder/yapf/yapf.h` · `src/pathfinder/yapf/yapf_node.hpp` · `src/pathfinder/yapf/nodelist.hpp`
- `src/pathfinder/yapf/yapf_base.hpp` · `src/pathfinder/yapf/yapf_common.hpp` · `src/pathfinder/yapf/yapf_costbase.hpp`
- `src/pathfinder/yapf/yapf_node_road.hpp` · `src/pathfinder/yapf/yapf_road.cpp`

### Etapa 5 — Interface Gráfica (Janelas e Widgets)
- `src/window_type.h` · `src/window_func.h` · `src/window_gui.h`
- `src/widget_type.h`
- `src/widgets/intro_widget.h` · `src/intro_gui.cpp`

### Etapa 6 — Save/Load (Serialização, Compressão e Versionamento)
- `src/saveload/saveload_type.h` · `src/saveload/saveload_func.h` · `src/saveload/saveload_error.hpp` · `src/saveload/saveload_filter.h`
- `src/saveload/saveload.h`
- `src/saveload/map_sl.cpp` · `src/saveload/cargopacket_sl.cpp`

### Etapa 7 — Motor Gráfico (Drivers, VideoDriver, Blitter e Cache LRU)
- `src/driver.h` · `src/video/video_driver.hpp`
- `src/blitter/base.hpp` · `src/blitter/factory.hpp`
- `src/gfx_type.h` · `src/gfx_func.h` · `src/spritecache.h`

### Etapa 8 — Rede e Multiplayer (*Deterministic Lockstep*)
- `src/network/network.h` · `src/network/network_type.h` · `src/network/network_func.h`
- `src/network/core/packet.h` · `src/network/core/tcp.h` · `src/network/core/tcp_game.h`
- `src/network/network_command.cpp`

### Etapa 9 — Mundo Vivo: Cidades, Estações e Indústrias
- `src/town_type.h` · `src/town.h`
- `src/station_type.h` · `src/base_station_base.h` · `src/station_base.h`
- `src/industrytype.h` · `src/industry.h`

### Etapa 10 — Geração Procedural de Mapas (TGP) e LinkGraph / CargoDist
- `src/genworld.h` · `src/tgp.h` · `src/tgp.cpp`
- `src/linkgraph/linkgraph_type.h` · `src/linkgraph/linkgraph.h` · `src/linkgraph/linkgraphjob.h` · `src/linkgraph/linkgraphschedule.h`

### Etapa 11 — Motor de Scripts e IA (Squirrel VM, Sandbox e FFI)
- `src/script/script_fatalerror.hpp` · `src/script/script_suspend.hpp` · `src/script/script_storage.hpp`
- `src/script/squirrel.hpp` · `src/script/squirrel_class.hpp` · `src/script/script_instance.hpp`
- `src/ai/ai.hpp` · `src/ai/ai_instance.hpp`

### Etapa 12 — Motor de NewGRF / Mods (Carregador, Callbacks, Registradores e AST)
- `src/newgrf_type.h` · `src/newgrf_config.h` · `src/newgrf.h`
- `src/newgrf_callbacks.h` · `src/newgrf_storage.h` · `src/newgrf_spritegroup.h`

### Etapa 13 — Áudio, Música e Mixagem PCM em Tempo Real
- `src/mixer.h` · `src/mixer.cpp`
- `src/sound_type.h` · `src/sound_func.h`
- `src/sound/sound_driver.hpp` · `src/music/music_driver.hpp` · `src/music/midifile.hpp`

### Etapa 14 — Strings, UTF-8 e Internacionalização (i18n)
- `src/core/utf8.hpp`
- `src/string_type.h` · `src/string_base.h` · `src/string_func.h`
- `src/strings_type.h` · `src/strings_func.h`

### Etapa 15 — Sinais Ferroviários, PBS e Máquina de Ordens
- `src/signal_type.h` · `src/signal_func.h` · `src/pbs.h`
- `src/order_type.h` · `src/order_func.h` · `src/order_base.h`

### Etapa 16 — Arquivos (FileIO), Configurações INI e Console In-Game
- `src/fileio_type.h` · `src/fileio_func.h`
- `src/ini_type.h`
- `src/console_type.h` · `src/console_func.h` · `src/console_internal.h`

### Etapa 17 — Testes Unitários Automatizados (Catch2 e Mocks)
- `src/tests/test_main.cpp` · `src/tests/mock_environment.h`
- `src/tests/bitmath_func.cpp` · `src/tests/overflowsafe_type.cpp` · `src/tests/math_func.cpp`
- `src/tests/tilearea.cpp` · `src/tests/utf8.cpp`

### Etapa 18 — Estruturas de Dados e Algoritmos em `src/core/`
- `src/core/bitmath_func.hpp` · `src/core/math_func.hpp`
- `src/core/overflowsafe_type.hpp` · `src/core/flatset_type.hpp`
- `src/core/multimap.hpp` · `src/core/geometry_type.hpp`

### Etapa 19 — Viewport, Câmera Isométrica e Projeção 3D ↔ 2D
- `src/zoom_type.h` · `src/zoom_func.h`
- `src/viewport_type.h` · `src/viewport_func.h`
- `src/landscape.h`

### Etapa 20 — Física e Especializações de Veículos
- `src/ground_vehicle.hpp`
- `src/train.h` · `src/roadveh.h` · `src/aircraft.h` · `src/ship.h`

### Etapa 21 — Configurações (Settings), GameScripts e Mapas de Infraestrutura
- `src/settings_type.h` · `src/settings_internal.h`
- `src/game/game.hpp` · `src/game/game_instance.hpp`
- `src/rail_map.h` · `src/road_map.h`

### Etapa 22 — Implementações de Comandos Reais (`*_cmd.cpp`)
- `src/depot_cmd.cpp` · `src/signs_cmd.cpp` · `src/terraform_cmd.cpp`

### Etapa 23 — Arquitetura de Timers e Relógios (`src/timer/`)
- `src/timer/timer.h` · `src/timer/timer_manager.h` · `src/timer/timer_game_common.h`
- `src/timer/timer_game_calendar.h` · `src/timer/timer_game_economy.h`
- `src/timer/timer_game_realtime.h` · `src/timer/timer_window.h`

### Etapa 24 — Catálogo de Modelos (`Engine`), Grupos de Frota e Notícias
- `src/engine_type.h` · `src/engine_base.h`
- `src/group_type.h` · `src/group.h`
- `src/news_type.h` · `src/news_func.h`

### Etapa 25 — Tipografia, Fontes TrueType e Layout de Texto
- `src/fontcache.h` · `src/fontcache/truetypefontcache.h` · `src/gfx_layout.h`

### Etapa 26 — Subsídios, Metas, Tabelas de Liga e Profiler RAII
- `src/subsidy_type.h` · `src/subsidy_base.h`
- `src/goal_base.h` · `src/league_base.h`
- `src/framerate_type.h`

### Etapa 27 — Estruturas de Dados Clássicas (`K-d Tree`, `LRUCache`, `BinaryHeap`, `HashTable`, `AutoRelease`)
- `src/misc/autorelease.hpp` · `src/misc/lrucache.hpp`
- `src/misc/binaryheap.hpp` · `src/misc/hashtable.hpp`
- `src/core/kdtree.hpp`

### Etapa 28 — Aeroportos, Pontes/Túneis e Iteradores Espaciais (`TileArea`)
- `src/airport.h` · `src/bridge.h` · `src/tunnelbridge_map.h`
- `src/tilearea_type.h` · `src/tilearea_spiral.h`

### Etapa 29 — CrashLog, Providers, Hotkeys e Veículos de Efeito/Desastre
- `src/crashlog.h` · `src/provider_manager.h` · `src/hotkeys.h`
- `src/effectvehicle_base.h` · `src/disaster_vehicle.h`

### Etapa 30 — Geometria do Terreno, Direções, Trilhos e WaterRegions
- `src/slope_type.h` · `src/direction_type.h` · `src/direction_func.h`
- `src/track_type.h` · `src/pathfinder/water_regions.h`

### Etapa 31 — Objetos de Mapa, Casas Urbanas, Cargas e Livro de Histórias
- `src/object_type.h` · `src/object_base.h`
- `src/house.h` · `src/cargotype.h` · `src/story_base.h`

### Etapa 32 — Infraestrutura de Sistema: Debug, Threads, CPU, Endianness e StringBuilder
- `src/debug.h` · `src/thread.h` · `src/cpu.h`
- `src/core/endian_func.hpp` · `src/core/string_builder.hpp`

### Etapa 33 — Infraestrutura de Operação: Depósitos, Waypoints, Paradas, Horários e Autoreplace
- `src/depot_base.h` · `src/waypoint_base.h` · `src/roadstop_base.h`
- `src/timetable.h` · `src/autoreplace_type.h`

### Etapa 34 — GUI Avançada, Captura de Tela e Transparência
- `src/sortlist_type.h` · `src/textbuf_type.h` · `src/querystring_gui.h`
- `src/screenshot_type.h` · `src/transparency.h`

### Etapa 35 — Núcleo Moderno (`fmt`, `BaseBitSet`) e Serviços Externos
- `src/core/format.hpp` · `src/core/base_bitset_type.hpp`
- `src/error.h` · `src/social_integration.h` · `src/survey.h`

### Etapa 36 — Carregamento Dinâmico, Sprites, Mídia Base, TAR e Paleta
- `src/library_loader.h` · `src/spriteloader/spriteloader.hpp`
- `src/base_media_base.h` · `src/tar_type.h` · `src/palette_func.h`

### Etapa 37 — Rede Avançada (IPv4/IPv6, UDP, HTTP, Admin Port e BaNaNaS)
- `src/network/core/address.h` · `src/network/core/udp.h` · `src/network/core/http.h`
- `src/network/network_admin.h` · `src/network/network_content.h`

### Etapa 38 — Núcleo Utilitário (`ReusableBuffer`, `Concept`) e UI (`DropDown`, `Sign`, `Cheat`)
- `src/core/alloc_type.hpp` · `src/core/convertible_through_base.hpp`
- `src/dropdown_type.h` · `src/signs_base.h` · `src/cheat_type.h`

### Etapa 39 — Map Accessors: Borda, Objetos, Depósitos, Árvores e Terreno Livre
- `src/void_map.h` · `src/object_map.h` · `src/depot_map.h`
- `src/tree_map.h` · `src/clear_map.h`

### Etapa 40 — Monitoramento de Cargas, Seleção de Tiles, Listas de Veículos e Animação
- `src/cargomonitor.h` · `src/tilehighlight_type.h` · `src/vehiclelist.h`
- `src/articulated_vehicles.h` · `src/animated_tile_func.h`

### Etapa 41 — Containers STL (`Slide`), Vídeo Headless e Recursos NewGRF (Badges & Sons)
- `src/core/container_func.hpp`
- `src/video/null_v.h` · `src/video/dedicated_v.h`
- `src/newgrf_badge.h` · `src/newgrf_sound.h`

### Etapa 42 — Núcleo Utilitário Extra (`core/`)
- `src/core/geometry_func.hpp` · `src/core/label_type.hpp`
- `src/core/string_inplace.hpp` · `src/core/utf8.cpp`

### Etapa 43 — Utilitários Avançados (`misc/`)
- `src/misc/alternating_iterator.hpp` · `src/misc/endian_buffer.hpp`
- `src/misc/getoptdata.h` · `src/misc/dbg_helpers.h`

### Etapa 44 — Histórico Financeiro e Métricas (`misc/history*`)
- `src/misc/history_type.hpp` · `src/misc/history_func.hpp`
- `src/misc/history.cpp` · `src/tests/history_func.cpp`

### Etapa 45 — Blitters 32bpp e SIMD (SSE2)
- `src/blitter/32bpp_base.hpp` · `src/blitter/32bpp_anim.hpp`
- `src/blitter/32bpp_sse_type.h` · `src/blitter/32bpp_sse2.hpp`

### Etapa 46 — Vídeo Moderno (SDL3 e OpenGL)
- `src/video/opengl.h` · `src/video/sdl3_v.h`
- `src/video/sdl3_default_v.h` · `src/video/sdl3_opengl_v.h`

### Etapa 47 — Drivers de Áudio e Música (Null, SDL, FluidSynth)
- `src/sound/null_s.h` · `src/sound/sdl_s.h`
- `src/music/null_m.h` · `src/music/fluidsynth.h`

### Etapa 48 — Fontes por Sprite, TrueType e Mock
- `src/fontcache/spritefontcache.h` · `src/fontcache/spritefontcache.cpp`
- `src/fontcache/truetypefontcache.cpp` · `src/tests/mock_fontcache.h`

### Etapa 49 — Motor LinkGraph: Demandas, Fluxo e MCF
- `src/linkgraph/demands.h` · `src/linkgraph/flowmapper.h`
- `src/linkgraph/mcf.h` · `src/linkgraph/refresh.h`

### Etapa 50 — Criptografia de Rede (X25519/PAKE), Coordenador, Query e GameList
- `src/network/network_crypto.h` · `src/network/network_coordinator.h`
- `src/network/network_query.h` · `src/network/network_gamelist.h`

### Etapa 51 — Rede Cliente, Servidor, Abstração de SO e GameInfo
- `src/network/network_client.h` · `src/network/network_server.h`
- `src/network/core/os_abstraction.h` · `src/network/core/network_game_info.h`

### Etapa 52 — Save/Load de Entidades e Compatibilidade Retroativa
- `src/saveload/cheat_sl.cpp` · `src/saveload/depot_sl.cpp`
- `src/saveload/goal_sl.cpp` · `src/saveload/compat/company_sl_compat.h`

### Etapa 53 — Infraestrutura de Scripts (Config, Info, Scanner e Squirrel Std)
- `src/script/script_config.hpp` · `src/script/script_info.hpp`
- `src/script/script_scanner.hpp` · `src/script/squirrel_std.hpp`

### Etapa 54 — Especializações de IA e GameScript (`ai/` e `game/`)
- `src/ai/ai_config.hpp` · `src/ai/ai_info.hpp`
- `src/game/game_config.hpp` · `src/game/game_text.hpp`

### Etapa 55 — API de Scripts (Accounting, AsyncMode, Base e Admin)
- `src/script/api/script_accounting.hpp` · `src/script/api/script_asyncmode.hpp`
- `src/script/api/script_base.hpp` · `src/script/api/script_admin.hpp`

### Etapa 56 — Implementação dos Relógios e Timers (`timer/*.cpp`)
- `src/timer/timer_game_common.cpp` · `src/timer/timer_game_calendar.cpp`
- `src/timer/timer_game_economy.cpp` · `src/timer/timer_window.cpp`

### Etapa 57 — Spriteloader em Detalhe (GRF, SpriteFile e MakeIndexed)
- `src/spriteloader/sprite_file_type.hpp` · `src/spriteloader/sprite_file.cpp`
- `src/spriteloader/makeindexed.cpp` · `src/spriteloader/grf.cpp`

### Etapa 58 — Mídia Base Concreta e Autocompletion
- `src/base_media_graphics.h` · `src/base_media_music.h`
- `src/autocompletion.h` · `src/autocompletion.cpp`

### Etapa 59 — Consists, Autoslope, Autoreplace e Textfiles
- `src/base_consist.h` · `src/autoslope.h`
- `src/autoreplace_func.h` · `src/textfile_gui.h`

### Etapa 60 — Map Accessors Complementares (Animated, Industry, Town, Water)
- `src/animated_tile_map.h` · `src/industry_map.h`
- `src/town_map.h` · `src/water_map.h`

### Etapa 61 — Infraestrutura de Ferrovia, Rodovia, FollowTrack e Aeroportos
- `src/rail.h` · `src/road.h`
- `src/pathfinder/follow_track.hpp` · `src/airport.cpp`

### Etapa 62 — Widgets de Gameplay
- `src/widgets/company_widget.h` · `src/widgets/genworld_widget.h`
- `src/widgets/graph_widget.h` · `src/widgets/group_widget.h`

### Etapa 63 — Picker GUI, TileHighlight, VehicleList e Tiles Animados
- `src/picker_gui.h` · `src/tilehighlight_func.h`
- `src/vehiclelist_func.h` · `src/animated_tile.cpp`

### Etapa 64 — Testes Unitários de Estruturas e Strings (`tests/`)
- `src/tests/alternating_iterator.cpp` · `src/tests/flatset_type.cpp`
- `src/tests/string_builder.cpp` · `src/tests/string_inplace.cpp`

### Etapa 65 — Testes de Rede, Criptografia, Scripts e Janelas (`tests/`)
- `src/tests/test_network_crypto.cpp` · `src/tests/test_script_admin.cpp`
- `src/tests/test_window_desc.cpp` · `src/tests/enum_over_optimisation.cpp`

### Etapa 66 — Implementações Core (`core/*.cpp`)
- `src/core/geometry_func.cpp` · `src/core/math_func.cpp`
- `src/core/string_builder.cpp` · `src/core/string_inplace.cpp`

### Etapa 67 — Fechamento Core, Timer, Misc, FontCache e SpriteLoader (parte 1)
- `src/core/label.cpp` · `src/core/string_consumer.cpp`
- `src/core/string_consumer.hpp` · `src/timer/timer_game_realtime.cpp`

### Etapa 68 — Fechamento Core, Timer, Misc, FontCache e SpriteLoader (parte 2)
- `src/misc/dbg_helpers.cpp` · `src/misc/getoptdata.cpp`
- `src/fontcache/freetypefontcache.cpp` · `src/spriteloader/grf.hpp`

### Etapa 69 — Geradores de Build (Strgen e SettingsGen)
- `src/strgen/strgen.cpp` · `src/strgen/strgen.h`
- `src/strgen/strgen_base.cpp` · `src/settingsgen/settingsgen.cpp`

### Etapa 70 — Fechamento de Testes Unitários (tests/)
- `src/tests/landscape_partial_pixel_z.cpp` · `src/tests/mock_spritecache.cpp`
- `src/tests/mock_spritecache.h` · `src/tests/string_consumer.cpp`

### Etapa 71 — Subsistema Modular NewGRF (src/newgrf/) (parte 1)
- `src/newgrf/newgrf_act0.cpp` · `src/newgrf/newgrf_act0_aircraft.cpp`
- `src/newgrf/newgrf_act0_airports.cpp` · `src/newgrf/newgrf_act0_badges.cpp`

### Etapa 72 — Subsistema Modular NewGRF (src/newgrf/) (parte 2)
- `src/newgrf/newgrf_act0_bridges.cpp` · `src/newgrf/newgrf_act0_canals.cpp`
- `src/newgrf/newgrf_act0_cargo.cpp` · `src/newgrf/newgrf_act0_globalvar.cpp`

### Etapa 73 — Subsistema Modular NewGRF (src/newgrf/) (parte 3)
- `src/newgrf/newgrf_act0_houses.cpp` · `src/newgrf/newgrf_act0_industries.cpp`
- `src/newgrf/newgrf_act0_objects.cpp` · `src/newgrf/newgrf_act0_railtypes.cpp`

### Etapa 74 — Subsistema Modular NewGRF (src/newgrf/) (parte 4)
- `src/newgrf/newgrf_act0_roadstops.cpp` · `src/newgrf/newgrf_act0_roadtypes.cpp`
- `src/newgrf/newgrf_act0_roadvehs.cpp` · `src/newgrf/newgrf_act0_ships.cpp`

### Etapa 75 — Subsistema Modular NewGRF (src/newgrf/) (parte 5)
- `src/newgrf/newgrf_act0_sounds.cpp` · `src/newgrf/newgrf_act0_stations.cpp`
- `src/newgrf/newgrf_act0_trains.cpp` · `src/newgrf/newgrf_act1.cpp`

### Etapa 76 — Subsistema Modular NewGRF (src/newgrf/) (parte 6)
- `src/newgrf/newgrf_act10.cpp` · `src/newgrf/newgrf_act11.cpp`
- `src/newgrf/newgrf_act12.cpp` · `src/newgrf/newgrf_act13.cpp`

### Etapa 77 — Subsistema Modular NewGRF (src/newgrf/) (parte 7)
- `src/newgrf/newgrf_act14.cpp` · `src/newgrf/newgrf_act2.cpp`
- `src/newgrf/newgrf_act3.cpp` · `src/newgrf/newgrf_act4.cpp`

### Etapa 78 — Subsistema Modular NewGRF (src/newgrf/) (parte 8)
- `src/newgrf/newgrf_act5.cpp` · `src/newgrf/newgrf_act6.cpp`
- `src/newgrf/newgrf_act7_9.cpp` · `src/newgrf/newgrf_act8.cpp`

### Etapa 79 — Subsistema Modular NewGRF (src/newgrf/) (parte 9)
- `src/newgrf/newgrf_acta.cpp` · `src/newgrf/newgrf_actb.cpp`
- `src/newgrf/newgrf_actc.cpp` · `src/newgrf/newgrf_actd.cpp`

### Etapa 80 — Subsistema Modular NewGRF (src/newgrf/) (parte 10)
- `src/newgrf/newgrf_acte.cpp` · `src/newgrf/newgrf_actf.cpp`
- `src/newgrf/newgrf_bytereader.cpp` · `src/newgrf/newgrf_bytereader.h`

### Etapa 81 — Subsistema Modular NewGRF (src/newgrf/) (parte 11)
- `src/newgrf/newgrf_internal.h` · `src/newgrf/newgrf_internal_vehicle.h`
- `src/newgrf/newgrf_stringmapping.cpp` · `src/newgrf/newgrf_stringmapping.h`

### Etapa 82 — Pathfinder YAPF & WaterRegions (.cpp/.hpp) (parte 1)
- `src/pathfinder/water_regions.cpp` · `src/pathfinder/yapf/yapf.hpp`
- `src/pathfinder/yapf/yapf_cache.h` · `src/pathfinder/yapf/yapf_costcache.hpp`

### Etapa 83 — Pathfinder YAPF & WaterRegions (.cpp/.hpp) (parte 2)
- `src/pathfinder/yapf/yapf_costrail.hpp` · `src/pathfinder/yapf/yapf_destrail.hpp`
- `src/pathfinder/yapf/yapf_node_rail.hpp` · `src/pathfinder/yapf/yapf_node_ship.hpp`

### Etapa 84 — Pathfinder YAPF & WaterRegions (.cpp/.hpp) (parte 3)
- `src/pathfinder/yapf/yapf_rail.cpp` · `src/pathfinder/yapf/yapf_river_builder.cpp`
- `src/pathfinder/yapf/yapf_river_builder.h` · `src/pathfinder/yapf/yapf_ship.cpp`

### Etapa 85 — LinkGraph / CargoDist (.cpp/.h) (parte 1)
- `src/linkgraph/demands.cpp` · `src/linkgraph/flowmapper.cpp`
- `src/linkgraph/init.h` · `src/linkgraph/linkgraph.cpp`

### Etapa 86 — LinkGraph / CargoDist (.cpp/.h) (parte 2)
- `src/linkgraph/linkgraph_base.h` · `src/linkgraph/linkgraph_gui.cpp`
- `src/linkgraph/linkgraph_gui.h` · `src/linkgraph/linkgraphjob.cpp`

### Etapa 87 — LinkGraph / CargoDist (.cpp/.h) (parte 3)
- `src/linkgraph/linkgraphjob_base.h` · `src/linkgraph/linkgraphschedule.cpp`
- `src/linkgraph/mcf.cpp` · `src/linkgraph/refresh.cpp`

### Etapa 88 — Inteligência Artificial (src/ai/) (parte 1)
- `src/ai/ai_config.cpp` · `src/ai/ai_core.cpp`
- `src/ai/ai_gui.cpp` · `src/ai/ai_gui.hpp`

### Etapa 89 — Inteligência Artificial (src/ai/) (parte 2)
- `src/ai/ai_info.cpp` · `src/ai/ai_instance.cpp`
- `src/ai/ai_scanner.cpp` · `src/ai/ai_scanner.hpp`

### Etapa 90 — GameScripts (src/game/) (parte 1)
- `src/game/game_config.cpp` · `src/game/game_core.cpp`
- `src/game/game_gui.cpp` · `src/game/game_gui.hpp`

### Etapa 91 — GameScripts (src/game/) (parte 2)
- `src/game/game_info.cpp` · `src/game/game_info.hpp`
- `src/game/game_instance.cpp` · `src/game/game_scanner.cpp`

### Etapa 92 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 1)
- `src/blitter/32bpp_anim.cpp` · `src/blitter/32bpp_anim_sse2.cpp`
- `src/blitter/32bpp_anim_sse2.hpp` · `src/blitter/32bpp_anim_sse4.cpp`

### Etapa 93 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 2)
- `src/blitter/32bpp_anim_sse4.hpp` · `src/blitter/32bpp_base.cpp`
- `src/blitter/32bpp_optimized.cpp` · `src/blitter/32bpp_optimized.hpp`

### Etapa 94 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 3)
- `src/blitter/32bpp_simple.cpp` · `src/blitter/32bpp_simple.hpp`
- `src/blitter/32bpp_sse2.cpp` · `src/blitter/32bpp_sse4.cpp`

### Etapa 95 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 4)
- `src/blitter/32bpp_sse4.hpp` · `src/blitter/32bpp_sse_func.hpp`
- `src/blitter/32bpp_ssse3.cpp` · `src/blitter/32bpp_ssse3.hpp`

### Etapa 96 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 5)
- `src/blitter/40bpp_anim.cpp` · `src/blitter/40bpp_anim.hpp`
- `src/blitter/8bpp_base.cpp` · `src/blitter/8bpp_base.hpp`

### Etapa 97 — Blitters 8bpp/32bpp/SSE/AVX (src/blitter/) (parte 6)
- `src/blitter/8bpp_optimized.cpp` · `src/blitter/8bpp_optimized.hpp`
- `src/blitter/8bpp_simple.cpp` · `src/blitter/8bpp_simple.hpp`

### Etapa 98 — Drivers de Vídeo (src/video/) (parte 1)
- `src/video/allegro_v.cpp` · `src/video/allegro_v.h`
- `src/video/d3d11_v.cpp` · `src/video/dedicated_v.cpp`

### Etapa 99 — Drivers de Vídeo (src/video/) (parte 2)
- `src/video/null_v.cpp` · `src/video/sdl3_default_v.cpp`
- `src/video/sdl3_opengl_v.cpp` · `src/video/sdl3_v.cpp`

### Etapa 100 — Drivers de Vídeo (src/video/) (parte 3)
- `src/video/video_driver.cpp` · `src/video/win32_v.h`
- `src/video/cocoa/cocoa_keys.h` · `src/video/cocoa/cocoa_ogl.h`

### Etapa 101 — Drivers de Vídeo (src/video/) (parte 4)
- `src/video/cocoa/cocoa_ogl.mm` · `src/video/cocoa/cocoa_v.h`
- `src/video/cocoa/cocoa_v.mm` · `src/video/cocoa/cocoa_wnd.h`

### Etapa 102 — Drivers de Som e Música (src/sound/ e src/music/) (parte 1)
- `src/sound/allegro_s.cpp` · `src/sound/allegro_s.h`
- `src/sound/cocoa_s.cpp` · `src/sound/cocoa_s.h`

### Etapa 103 — Drivers de Som e Música (src/sound/ e src/music/) (parte 2)
- `src/sound/null_s.cpp` · `src/sound/sdl3_s.cpp`
- `src/sound/win32_s.cpp` · `src/sound/win32_s.h`

### Etapa 104 — Drivers de Som e Música (src/sound/ e src/music/) (parte 3)
- `src/sound/xaudio2_s.cpp` · `src/sound/xaudio2_s.h`
- `src/music/allegro_m.cpp` · `src/music/allegro_m.h`

### Etapa 105 — Drivers de Som e Música (src/sound/ e src/music/) (parte 4)
- `src/music/bemidi.cpp` · `src/music/bemidi.h`
- `src/music/cocoa_m.cpp` · `src/music/cocoa_m.h`

### Etapa 106 — Drivers de Som e Música (src/sound/ e src/music/) (parte 5)
- `src/music/dmusic.cpp` · `src/music/dmusic.h`
- `src/music/extmidi.cpp` · `src/music/extmidi.h`

### Etapa 107 — Drivers de Som e Música (src/sound/ e src/music/) (parte 6)
- `src/music/fluidsynth.cpp` · `src/music/midi.h`
- `src/music/midifile.cpp` · `src/music/null_m.cpp`

### Etapa 108 — Portabilidade de Sistema Operacional (src/os/) (parte 1)
- `src/os/macosx/crashlog_osx.cpp` · `src/os/macosx/font_osx.cpp`
- `src/os/macosx/font_osx.h` · `src/os/macosx/macos.h`

### Etapa 109 — Portabilidade de Sistema Operacional (src/os/) (parte 2)
- `src/os/macosx/macos.mm` · `src/os/macosx/macos_objective_c.h`
- `src/os/macosx/osx_main.cpp` · `src/os/macosx/osx_stdafx.h`

### Etapa 110 — Portabilidade de Sistema Operacional (src/os/) (parte 3)
- `src/os/macosx/string_osx.cpp` · `src/os/macosx/string_osx.h`
- `src/os/macosx/survey_osx.cpp` · `src/os/unix/crashlog_unix.cpp`

### Etapa 111 — Portabilidade de Sistema Operacional (src/os/) (parte 4)
- `src/os/unix/font_unix.cpp` · `src/os/unix/font_unix.h`
- `src/os/unix/library_loader_unix.cpp` · `src/os/unix/survey_unix.cpp`

### Etapa 112 — Portabilidade de Sistema Operacional (src/os/) (parte 5)
- `src/os/unix/unix.cpp` · `src/os/windows/crashlog_win.cpp`
- `src/os/windows/font_win32.cpp` · `src/os/windows/font_win32.h`

### Etapa 113 — Portabilidade de Sistema Operacional (src/os/) (parte 6)
- `src/os/windows/library_loader_win.cpp` · `src/os/windows/string_uniscribe.cpp`
- `src/os/windows/string_uniscribe.h` · `src/os/windows/survey_win.cpp`

### Etapa 114 — Rede e Protocolos (.cpp/.h em src/network/) (parte 1)
- `src/network/network.cpp` · `src/network/network_admin.cpp`
- `src/network/network_base.h` · `src/network/network_chat_gui.cpp`

### Etapa 115 — Rede e Protocolos (.cpp/.h em src/network/) (parte 2)
- `src/network/network_client.cpp` · `src/network/network_content.cpp`
- `src/network/network_content_gui.cpp` · `src/network/network_content_gui.h`

### Etapa 116 — Rede e Protocolos (.cpp/.h em src/network/) (parte 3)
- `src/network/network_coordinator.cpp` · `src/network/network_crypto.cpp`
- `src/network/network_crypto_internal.h` · `src/network/network_gamelist.cpp`

### Etapa 117 — Rede e Protocolos (.cpp/.h em src/network/) (parte 4)
- `src/network/network_gui.h` · `src/network/network_internal.h`
- `src/network/network_query.cpp` · `src/network/network_stun.cpp`

### Etapa 118 — Rede e Protocolos (.cpp/.h em src/network/) (parte 5)
- `src/network/network_stun.h` · `src/network/network_survey.cpp`
- `src/network/network_survey.h` · `src/network/network_turn.cpp`

### Etapa 119 — Rede e Protocolos (.cpp/.h em src/network/) (parte 6)
- `src/network/network_turn.h` · `src/network/network_udp.cpp`
- `src/network/network_udp.h` · `src/network/core/address.cpp`

### Etapa 120 — Rede e Protocolos (.cpp/.h em src/network/) (parte 7)
- `src/network/core/config.cpp` · `src/network/core/config.h`
- `src/network/core/core.cpp` · `src/network/core/core.h`

### Etapa 121 — Rede e Protocolos (.cpp/.h em src/network/) (parte 8)
- `src/network/core/host.cpp` · `src/network/core/host.h`
- `src/network/core/http_curl.cpp` · `src/network/core/http_none.cpp`

### Etapa 122 — Rede e Protocolos (.cpp/.h em src/network/) (parte 9)
- `src/network/core/http_shared.h` · `src/network/core/http_winhttp.cpp`
- `src/network/core/network_game_info.cpp` · `src/network/core/os_abstraction.cpp`

### Etapa 123 — Rede e Protocolos (.cpp/.h em src/network/) (parte 10)
- `src/network/core/packet.cpp` · `src/network/core/tcp.cpp`
- `src/network/core/tcp_admin.cpp` · `src/network/core/tcp_admin.h`

### Etapa 124 — Rede e Protocolos (.cpp/.h em src/network/) (parte 11)
- `src/network/core/tcp_connect.cpp` · `src/network/core/tcp_content.cpp`
- `src/network/core/tcp_content.h` · `src/network/core/tcp_content_type.h`

### Etapa 125 — Rede e Protocolos (.cpp/.h em src/network/) (parte 12)
- `src/network/core/tcp_coordinator.cpp` · `src/network/core/tcp_coordinator.h`
- `src/network/core/tcp_game.cpp` · `src/network/core/tcp_listen.h`

### Etapa 126 — Rede e Protocolos (.cpp/.h em src/network/) (parte 13)
- `src/network/core/tcp_stun.cpp` · `src/network/core/tcp_stun.h`
- `src/network/core/tcp_turn.cpp` · `src/network/core/tcp_turn.h`

### Etapa 127 — Serialização e Compatibilidade (src/saveload/) (parte 1)
- `src/saveload/ai_sl.cpp` · `src/saveload/airport_sl.cpp`
- `src/saveload/animated_tile_sl.cpp` · `src/saveload/autoreplace_sl.cpp`

### Etapa 128 — Serialização e Compatibilidade (src/saveload/) (parte 2)
- `src/saveload/cargomonitor_sl.cpp` · `src/saveload/company_sl.cpp`
- `src/saveload/economy_sl.cpp` · `src/saveload/engine_sl.cpp`

### Etapa 129 — Serialização e Compatibilidade (src/saveload/) (parte 3)
- `src/saveload/game_sl.cpp` · `src/saveload/gamelog_sl.cpp`
- `src/saveload/group_sl.cpp` · `src/saveload/industry_sl.cpp`

### Etapa 130 — Serialização e Compatibilidade (src/saveload/) (parte 4)
- `src/saveload/labelmaps_sl.cpp` · `src/saveload/league_sl.cpp`
- `src/saveload/linkgraph_sl.cpp` · `src/saveload/misc_sl.cpp`

### Etapa 131 — Serialização e Compatibilidade (src/saveload/) (parte 5)
- `src/saveload/newgrf_sl.cpp` · `src/saveload/newgrf_sl.h`
- `src/saveload/object_sl.cpp` · `src/saveload/oldloader.cpp`

### Etapa 132 — Serialização e Compatibilidade (src/saveload/) (parte 6)
- `src/saveload/oldloader.h` · `src/saveload/order_sl.cpp`
- `src/saveload/randomizer_sl.cpp` · `src/saveload/saveload_internal.h`

### Etapa 133 — Serialização e Compatibilidade (src/saveload/) (parte 7)
- `src/saveload/saveload_oldpool.h` · `src/saveload/settings_sl.cpp`
- `src/saveload/signs_sl.cpp` · `src/saveload/station_sl.cpp`

### Etapa 134 — Serialização e Compatibilidade (src/saveload/) (parte 8)
- `src/saveload/storage_sl.cpp` · `src/saveload/story_sl.cpp`
- `src/saveload/strings_sl.cpp` · `src/saveload/subsidy_sl.cpp`

### Etapa 135 — Serialização e Compatibilidade (src/saveload/) (parte 9)
- `src/saveload/town_sl.cpp` · `src/saveload/vehicle_sl.cpp`
- `src/saveload/water_regions_sl.cpp` · `src/saveload/waypoint_sl.cpp`

### Etapa 136 — Serialização e Compatibilidade (src/saveload/) (parte 10)
- `src/saveload/compat/ai_sl_compat.h` · `src/saveload/compat/animated_tile_sl_compat.h`
- `src/saveload/compat/autoreplace_sl_compat.h` · `src/saveload/compat/cargomonitor_sl_compat.h`

### Etapa 137 — Serialização e Compatibilidade (src/saveload/) (parte 11)
- `src/saveload/compat/cargopacket_sl_compat.h` · `src/saveload/compat/cheat_sl_compat.h`
- `src/saveload/compat/depot_sl_compat.h` · `src/saveload/compat/economy_sl_compat.h`

### Etapa 138 — Serialização e Compatibilidade (src/saveload/) (parte 12)
- `src/saveload/compat/engine_sl_compat.h` · `src/saveload/compat/game_sl_compat.h`
- `src/saveload/compat/gamelog_sl_compat.h` · `src/saveload/compat/goal_sl_compat.h`

### Etapa 139 — Serialização e Compatibilidade (src/saveload/) (parte 13)
- `src/saveload/compat/group_sl_compat.h` · `src/saveload/compat/industry_sl_compat.h`
- `src/saveload/compat/labelmaps_sl_compat.h` · `src/saveload/compat/linkgraph_sl_compat.h`

### Etapa 140 — Serialização e Compatibilidade (src/saveload/) (parte 14)
- `src/saveload/compat/map_sl_compat.h` · `src/saveload/compat/misc_sl_compat.h`
- `src/saveload/compat/newgrf_sl_compat.h` · `src/saveload/compat/object_sl_compat.h`

### Etapa 141 — Serialização e Compatibilidade (src/saveload/) (parte 15)
- `src/saveload/compat/order_sl_compat.h` · `src/saveload/compat/settings_sl_compat.h`
- `src/saveload/compat/signs_sl_compat.h` · `src/saveload/compat/station_sl_compat.h`

### Etapa 142 — Serialização e Compatibilidade (src/saveload/) (parte 16)
- `src/saveload/compat/storage_sl_compat.h` · `src/saveload/compat/story_sl_compat.h`
- `src/saveload/compat/subsidy_sl_compat.h` · `src/saveload/compat/town_sl_compat.h`

### Etapa 143 — Motor e API Squirrel (src/script/) (parte 1)
- `src/script/script_cmd.h` · `src/script/script_config.cpp`
- `src/script/script_gui.h` · `src/script/script_info.cpp`

### Etapa 144 — Motor e API Squirrel (src/script/) (parte 2)
- `src/script/script_info_dummy.cpp` · `src/script/script_instance.cpp`
- `src/script/script_scanner.cpp` · `src/script/squirrel.cpp`

### Etapa 145 — Motor e API Squirrel (src/script/) (parte 3)
- `src/script/squirrel_helper.hpp` · `src/script/squirrel_helper_type.hpp`
- `src/script/squirrel_std.cpp` · `src/script/api/ai_changelog.hpp`

### Etapa 146 — Motor e API Squirrel (src/script/) (parte 4)
- `src/script/api/game_changelog.hpp` · `src/script/api/script_accounting.cpp`
- `src/script/api/script_admin.cpp` · `src/script/api/script_airport.cpp`

### Etapa 147 — Motor e API Squirrel (src/script/) (parte 5)
- `src/script/api/script_airport.hpp` · `src/script/api/script_asyncmode.cpp`
- `src/script/api/script_base.cpp` · `src/script/api/script_basestation.cpp`

### Etapa 148 — Motor e API Squirrel (src/script/) (parte 6)
- `src/script/api/script_basestation.hpp` · `src/script/api/script_bridge.cpp`
- `src/script/api/script_bridge.hpp` · `src/script/api/script_bridgelist.cpp`

### Etapa 149 — Motor e API Squirrel (src/script/) (parte 7)
- `src/script/api/script_bridgelist.hpp` · `src/script/api/script_cargo.cpp`
- `src/script/api/script_cargo.hpp` · `src/script/api/script_cargolist.cpp`

### Etapa 150 — Motor e API Squirrel (src/script/) (parte 8)
- `src/script/api/script_cargolist.hpp` · `src/script/api/script_cargomonitor.cpp`
- `src/script/api/script_cargomonitor.hpp` · `src/script/api/script_client.cpp`

### Etapa 151 — Motor e API Squirrel (src/script/) (parte 9)
- `src/script/api/script_client.hpp` · `src/script/api/script_clientlist.cpp`
- `src/script/api/script_clientlist.hpp` · `src/script/api/script_company.cpp`

### Etapa 152 — Motor e API Squirrel (src/script/) (parte 10)
- `src/script/api/script_company.hpp` · `src/script/api/script_companymode.cpp`
- `src/script/api/script_companymode.hpp` · `src/script/api/script_controller.cpp`

### Etapa 153 — Motor e API Squirrel (src/script/) (parte 11)
- `src/script/api/script_controller.hpp` · `src/script/api/script_date.cpp`
- `src/script/api/script_date.hpp` · `src/script/api/script_depot.cpp`

### Etapa 154 — Motor e API Squirrel (src/script/) (parte 12)
- `src/script/api/script_depot.hpp` · `src/script/api/script_depotlist.cpp`
- `src/script/api/script_depotlist.hpp` · `src/script/api/script_engine.cpp`

### Etapa 155 — Motor e API Squirrel (src/script/) (parte 13)
- `src/script/api/script_engine.hpp` · `src/script/api/script_enginelist.cpp`
- `src/script/api/script_enginelist.hpp` · `src/script/api/script_error.cpp`

### Etapa 156 — Motor e API Squirrel (src/script/) (parte 14)
- `src/script/api/script_error.hpp` · `src/script/api/script_event.cpp`
- `src/script/api/script_event.hpp` · `src/script/api/script_event_types.cpp`

### Etapa 157 — Motor e API Squirrel (src/script/) (parte 15)
- `src/script/api/script_execmode.cpp` · `src/script/api/script_execmode.hpp`
- `src/script/api/script_game.cpp` · `src/script/api/script_game.hpp`

### Etapa 158 — Motor e API Squirrel (src/script/) (parte 16)
- `src/script/api/script_gamesettings.cpp` · `src/script/api/script_gamesettings.hpp`
- `src/script/api/script_goal.cpp` · `src/script/api/script_goal.hpp`

### Etapa 159 — Contratos de Widgets (src/widgets/) (parte 1)
- `src/widgets/ai_widget.h` · `src/widgets/airport_widget.h`
- `src/widgets/autoreplace_widget.h` · `src/widgets/bootstrap_widget.h`

### Etapa 160 — Contratos de Widgets (src/widgets/) (parte 2)
- `src/widgets/bridge_widget.h` · `src/widgets/build_vehicle_widget.h`
- `src/widgets/cheat_widget.h` · `src/widgets/console_widget.h`

### Etapa 161 — Contratos de Widgets (src/widgets/) (parte 3)
- `src/widgets/date_widget.h` · `src/widgets/depot_widget.h`
- `src/widgets/dock_widget.h` · `src/widgets/dropdown_widget.h`

### Etapa 162 — Contratos de Widgets (src/widgets/) (parte 4)
- `src/widgets/engine_widget.h` · `src/widgets/error_widget.h`
- `src/widgets/fios_widget.h` · `src/widgets/framerate_widget.h`

### Etapa 163 — Contratos de Widgets (src/widgets/) (parte 5)
- `src/widgets/game_widget.h` · `src/widgets/goal_widget.h`
- `src/widgets/help_widget.h` · `src/widgets/highscore_widget.h`

### Etapa 164 — Contratos de Widgets (src/widgets/) (parte 6)
- `src/widgets/industry_widget.h` · `src/widgets/league_widget.h`
- `src/widgets/link_graph_legend_widget.h` · `src/widgets/main_widget.h`

### Etapa 165 — Contratos de Widgets (src/widgets/) (parte 7)
- `src/widgets/misc_widget.h` · `src/widgets/music_widget.h`
- `src/widgets/network_chat_widget.h` · `src/widgets/network_content_widget.h`

### Etapa 166 — Contratos de Widgets (src/widgets/) (parte 8)
- `src/widgets/network_widget.h` · `src/widgets/newgrf_debug_widget.h`
- `src/widgets/newgrf_widget.h` · `src/widgets/news_widget.h`

### Etapa 167 — Simulação, Comandos e GUI (src/ raiz) (parte 1)
- `src/aircraft_cmd.h` · `src/aircraft_gui.cpp`
- `src/airport_cmd.h` · `src/airport_gui.cpp`

### Etapa 168 — Simulação, Comandos e GUI (src/ raiz) (parte 2)
- `src/articulated_vehicles.cpp` · `src/autoreplace.cpp`
- `src/autoreplace_cmd.cpp` · `src/autoreplace_cmd.h`

### Etapa 169 — Simulação, Comandos e GUI (src/ raiz) (parte 3)
- `src/autoreplace_gui.cpp` · `src/autoreplace_gui.h`
- `src/base_consist.cpp` · `src/base_media_func.h`

### Etapa 170 — Simulação, Comandos e GUI (src/ raiz) (parte 4)
- `src/base_media_sounds.h` · `src/bmp.cpp`
- `src/bmp.h` · `src/bootstrap_gui.cpp`

### Etapa 171 — Simulação, Comandos e GUI (src/ raiz) (parte 5)
- `src/bridge_gui.cpp` · `src/bridge_map.cpp`
- `src/bridge_map.h` · `src/bridge_type.h`

### Etapa 172 — Simulação, Comandos e GUI (src/ raiz) (parte 6)
- `src/cachecheck.cpp` · `src/cargo_type.h`
- `src/cargoaction.cpp` · `src/cargoaction.h`

### Etapa 173 — Simulação, Comandos e GUI (src/ raiz) (parte 7)
- `src/cargomonitor.cpp` · `src/cargopacket.cpp`
- `src/cargotype.cpp` · `src/cheat.cpp`

### Etapa 174 — Simulação, Comandos e GUI (src/ raiz) (parte 8)
- `src/cheat_func.h` · `src/cheat_gui.cpp`
- `src/clear_cmd.cpp` · `src/clear_func.h`

### Etapa 175 — Simulação, Comandos e GUI (src/ raiz) (parte 9)
- `src/company_cmd.h` · `src/company_gui.h`
- `src/company_manager_face.h` · `src/console.cpp`

### Etapa 176 — Simulação, Comandos e GUI (src/ raiz) (parte 10)
- `src/console_gui.cpp` · `src/console_gui.h`
- `src/cpu.cpp` · `src/crashlog.cpp`

### Etapa 177 — Simulação, Comandos e GUI (src/ raiz) (parte 11)
- `src/currency.cpp` · `src/currency_func.h`
- `src/currency_type.h` · `src/date_gui.cpp`

### Etapa 178 — Simulação, Comandos e GUI (src/ raiz) (parte 12)
- `src/date_gui.h` · `src/debug.cpp`
- `src/debug_type.h` · `src/dedicated.cpp`

### Etapa 179 — Simulação, Comandos e GUI (src/ raiz) (parte 13)
- `src/depot.cpp` · `src/depot_cmd.h`
- `src/depot_func.h` · `src/depot_type.h`

### Etapa 180 — Simulação, Comandos e GUI (src/ raiz) (parte 14)
- `src/dock_cmd.h` · `src/dock_gui.cpp`
- `src/driver.cpp` · `src/dropdown.cpp`

### Etapa 181 — Simulação, Comandos e GUI (src/ raiz) (parte 15)
- `src/dropdown_common_type.h` · `src/dropdown_func.h`
- `src/economy_cmd.h` · `src/effectvehicle.cpp`

### Etapa 182 — Simulação, Comandos e GUI (src/ raiz) (parte 16)
- `src/effectvehicle_func.h` · `src/elrail.cpp`
- `src/elrail_func.h` · `src/engine_cmd.h`

### Etapa 183 — Simulação, Comandos e GUI (src/ raiz) (parte 17)
- `src/engine_func.h` · `src/engine_gui.cpp`
- `src/engine_gui.h` · `src/error.cpp`

### Etapa 184 — Simulação, Comandos e GUI (src/ raiz) (parte 18)
- `src/error_func.h` · `src/error_gui.cpp`
- `src/fios.cpp` · `src/fios.h`

### Etapa 185 — Simulação, Comandos e GUI (src/ raiz) (parte 19)
- `src/fontcache.cpp` · `src/gamelog.cpp`
- `src/gamelog.h` · `src/gamelog_internal.h`

### Etapa 186 — Simulação, Comandos e GUI (src/ raiz) (parte 20)
- `src/genworld.cpp` · `src/gfx_layout.cpp`
- `src/gfx_layout_fallback.cpp` · `src/gfx_layout_fallback.h`

### Etapa 187 — Fechamento de Subpastas Auxiliares (parte 1)
- `src/spriteloader/makeindexed.h` · `src/tests/string_func.cpp`
- `src/pathfinder/yapf/yapf_ship_regions.cpp` · `src/pathfinder/yapf/yapf_ship_regions.h`

### Etapa 188 — Fechamento de Subpastas Auxiliares (parte 2)
- `src/pathfinder/yapf/yapf_type.hpp` · `src/game/game_scanner.hpp`
- `src/game/game_text.cpp` · `src/blitter/common.hpp`

### Etapa 189 — Fechamento de Subpastas Auxiliares (parte 3)
- `src/blitter/null.cpp` · `src/blitter/null.hpp`
- `src/video/cocoa/cocoa_wnd.mm` · `src/video/opengl.cpp`

### Etapa 190 — Fechamento de Subpastas Auxiliares (parte 4)
- `src/video/win32_v.cpp` · `src/music/win32_m.cpp`
- `src/music/win32_m.h` · `src/os/windows/win32.cpp`

### Etapa 191 — Fechamento de Subpastas Auxiliares (parte 5)
- `src/os/windows/win32.h` · `src/os/windows/win32_main.cpp`
- `src/network/core/udp.cpp` · `src/network/network_gui.cpp`

### Etapa 192 — Fechamento de Subpastas Auxiliares (parte 6)
- `src/network/network_server.cpp` · `src/saveload/afterload.cpp`
- `src/saveload/compat/vehicle_sl_compat.h` · `src/saveload/oldloader_sl.cpp`
- `src/saveload/saveload.cpp`

### Etapa 193 — API Squirrel Restante (src/script/) (parte 1)
- `src/script/api/ai/ai_controller.sq.hpp` · `src/script/api/game/game_controller.sq.hpp`
- `src/script/api/script_event_types.hpp` · `src/script/api/script_group.cpp`

### Etapa 194 — API Squirrel Restante (src/script/) (parte 2)
- `src/script/api/script_group.hpp` · `src/script/api/script_grouplist.cpp`
- `src/script/api/script_grouplist.hpp` · `src/script/api/script_industry.cpp`

### Etapa 195 — API Squirrel Restante (src/script/) (parte 3)
- `src/script/api/script_industry.hpp` · `src/script/api/script_industrylist.cpp`
- `src/script/api/script_industrylist.hpp` · `src/script/api/script_industrytype.cpp`

### Etapa 196 — API Squirrel Restante (src/script/) (parte 4)
- `src/script/api/script_industrytype.hpp` · `src/script/api/script_industrytypelist.cpp`
- `src/script/api/script_industrytypelist.hpp` · `src/script/api/script_info_docs.hpp`

### Etapa 197 — API Squirrel Restante (src/script/) (parte 5)
- `src/script/api/script_infrastructure.cpp` · `src/script/api/script_infrastructure.hpp`
- `src/script/api/script_league.cpp` · `src/script/api/script_league.hpp`

### Etapa 198 — API Squirrel Restante (src/script/) (parte 6)
- `src/script/api/script_list.cpp` · `src/script/api/script_list.hpp`
- `src/script/api/script_log.cpp` · `src/script/api/script_log.hpp`

### Etapa 199 — API Squirrel Restante (src/script/) (parte 7)
- `src/script/api/script_log_types.hpp` · `src/script/api/script_map.cpp`
- `src/script/api/script_map.hpp` · `src/script/api/script_marine.cpp`

### Etapa 200 — API Squirrel Restante (src/script/) (parte 8)
- `src/script/api/script_marine.hpp` · `src/script/api/script_newgrf.cpp`
- `src/script/api/script_newgrf.hpp` · `src/script/api/script_news.cpp`

### Etapa 201 — API Squirrel Restante (src/script/) (parte 9)
- `src/script/api/script_news.hpp` · `src/script/api/script_object.cpp`
- `src/script/api/script_object.hpp` · `src/script/api/script_objecttype.cpp`

### Etapa 202 — API Squirrel Restante (src/script/) (parte 10)
- `src/script/api/script_objecttype.hpp` · `src/script/api/script_objecttypelist.cpp`
- `src/script/api/script_objecttypelist.hpp` · `src/script/api/script_order.cpp`

### Etapa 203 — API Squirrel Restante (src/script/) (parte 11)
- `src/script/api/script_order.hpp` · `src/script/api/script_priorityqueue.cpp`
- `src/script/api/script_priorityqueue.hpp` · `src/script/api/script_rail.cpp`

### Etapa 204 — API Squirrel Restante (src/script/) (parte 12)
- `src/script/api/script_rail.hpp` · `src/script/api/script_railtypelist.cpp`
- `src/script/api/script_railtypelist.hpp` · `src/script/api/script_road.cpp`

### Etapa 205 — API Squirrel Restante (src/script/) (parte 13)
- `src/script/api/script_road.hpp` · `src/script/api/script_roadtypelist.cpp`
- `src/script/api/script_roadtypelist.hpp` · `src/script/api/script_sign.cpp`

### Etapa 206 — API Squirrel Restante (src/script/) (parte 14)
- `src/script/api/script_sign.hpp` · `src/script/api/script_signlist.cpp`
- `src/script/api/script_signlist.hpp` · `src/script/api/script_station.cpp`

### Etapa 207 — API Squirrel Restante (src/script/) (parte 15)
- `src/script/api/script_station.hpp` · `src/script/api/script_stationlist.cpp`
- `src/script/api/script_stationlist.hpp` · `src/script/api/script_story_page.cpp`

### Etapa 208 — API Squirrel Restante (src/script/) (parte 16)
- `src/script/api/script_story_page.hpp` · `src/script/api/script_storypageelementlist.cpp`
- `src/script/api/script_storypageelementlist.hpp` · `src/script/api/script_storypagelist.cpp`

### Etapa 209 — API Squirrel Restante (src/script/) (parte 17)
- `src/script/api/script_storypagelist.hpp` · `src/script/api/script_subsidy.cpp`
- `src/script/api/script_subsidy.hpp` · `src/script/api/script_subsidylist.cpp`

### Etapa 210 — API Squirrel Restante (src/script/) (parte 18)
- `src/script/api/script_subsidylist.hpp` · `src/script/api/script_testmode.cpp`
- `src/script/api/script_testmode.hpp` · `src/script/api/script_text.cpp`

### Etapa 211 — API Squirrel Restante (src/script/) (parte 19)
- `src/script/api/script_text.hpp` · `src/script/api/script_tile.cpp`
- `src/script/api/script_tile.hpp` · `src/script/api/script_tilelist.cpp`

### Etapa 212 — API Squirrel Restante (src/script/) (parte 20)
- `src/script/api/script_tilelist.hpp` · `src/script/api/script_town.cpp`
- `src/script/api/script_town.hpp` · `src/script/api/script_townlist.cpp`

### Etapa 213 — API Squirrel Restante (src/script/) (parte 21)
- `src/script/api/script_townlist.hpp` · `src/script/api/script_tunnel.cpp`
- `src/script/api/script_tunnel.hpp` · `src/script/api/script_types.hpp`

### Etapa 214 — API Squirrel Restante (src/script/) (parte 22)
- `src/script/api/script_vehicle.cpp` · `src/script/api/script_vehicle.hpp`
- `src/script/api/script_vehiclelist.cpp` · `src/script/api/script_vehiclelist.hpp`

### Etapa 215 — API Squirrel Restante (src/script/) (parte 23)
- `src/script/api/script_viewport.cpp` · `src/script/api/script_viewport.hpp`
- `src/script/api/script_waypoint.cpp` · `src/script/api/script_waypoint.hpp`

### Etapa 216 — API Squirrel Restante (src/script/) (parte 24)
- `src/script/api/script_waypointlist.cpp` · `src/script/api/script_waypointlist.hpp`
- `src/script/api/script_window.cpp` · `src/script/script_gui.cpp`

### Etapa 217 — Contratos de Widgets Restantes (src/widgets/) (parte 1)
- `src/widgets/object_widget.h` · `src/widgets/order_widget.h`
- `src/widgets/osk_widget.h` · `src/widgets/picker_widget.h`

### Etapa 218 — Contratos de Widgets Restantes (src/widgets/) (parte 2)
- `src/widgets/rail_widget.h` · `src/widgets/road_widget.h`
- `src/widgets/screenshot_widget.h` · `src/widgets/script_widget.h`

### Etapa 219 — Contratos de Widgets Restantes (src/widgets/) (parte 3)
- `src/widgets/settings_widget.h` · `src/widgets/sign_widget.h`
- `src/widgets/smallmap_widget.h` · `src/widgets/station_widget.h`

### Etapa 220 — Contratos de Widgets Restantes (src/widgets/) (parte 4)
- `src/widgets/statusbar_widget.h` · `src/widgets/story_widget.h`
- `src/widgets/subsidy_widget.h` · `src/widgets/terraform_widget.h`

### Etapa 221 — Contratos de Widgets Restantes (src/widgets/) (parte 5)
- `src/widgets/timetable_widget.h` · `src/widgets/toolbar_widget.h`
- `src/widgets/town_widget.h` · `src/widgets/transparency_widget.h`

### Etapa 222 — Contratos de Widgets Restantes (src/widgets/) (parte 6)
- `src/widgets/tree_widget.h` · `src/widgets/vehicle_widget.h`
- `src/widgets/viewport_widget.h` · `src/widgets/waypoint_widget.h`

### Etapa 223 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 1)
- `src/aircraft_cmd.cpp` · `src/build_vehicle_gui.cpp`
- `src/company_cmd.cpp` · `src/company_gui.cpp`

### Etapa 224 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 2)
- `src/console_cmds.cpp` · `src/depot_gui.cpp`
- `src/disaster_vehicle.cpp` · `src/economy.cpp`

### Etapa 225 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 3)
- `src/engine.cpp` · `src/fileio.cpp`
- `src/fios_gui.cpp` · `src/framerate_gui.cpp`

### Etapa 226 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 4)
- `src/genworld_gui.cpp` · `src/gfx.cpp`
- `src/gfx_layout_icu.cpp` · `src/gfx_layout_icu.h`

### Etapa 227 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 5)
- `src/gfxinit.cpp` · `src/gfxinit.h`
- `src/goal.cpp` · `src/goal_cmd.h`

### Etapa 228 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 6)
- `src/goal_gui.cpp` · `src/goal_gui.h`
- `src/goal_type.h` · `src/graph_gui.cpp`

### Etapa 229 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 7)
- `src/graph_gui.h` · `src/ground_vehicle.cpp`
- `src/group_cmd.cpp` · `src/group_cmd.h`

### Etapa 230 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 8)
- `src/group_gui.cpp` · `src/group_gui.h`
- `src/gui.h` · `src/heightmap.cpp`

### Etapa 231 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 9)
- `src/heightmap.h` · `src/help_gui.cpp`
- `src/help_gui.h` · `src/highscore.cpp`

### Etapa 232 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 10)
- `src/highscore.h` · `src/highscore_gui.cpp`
- `src/hotkeys.cpp` · `src/house_type.h`

### Etapa 233 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 11)
- `src/industry_cmd.cpp` · `src/industry_cmd.h`
- `src/industry_gui.cpp` · `src/industry_type.h`

### Etapa 234 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 12)
- `src/ini.cpp` · `src/ini_load.cpp`
- `src/landscape.cpp` · `src/landscape_cmd.h`

### Etapa 235 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 13)
- `src/landscape_type.h` · `src/language.h`
- `src/league_cmd.cpp` · `src/league_cmd.h`

### Etapa 236 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 14)
- `src/league_gui.cpp` · `src/league_gui.h`
- `src/league_type.h` · `src/livery.h`

### Etapa 237 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 15)
- `src/main_gui.cpp` · `src/misc.cpp`
- `src/misc_cmd.cpp` · `src/misc_cmd.h`

### Etapa 238 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 16)
- `src/misc_gui.cpp` · `src/music.cpp`
- `src/music_gui.cpp` · `src/newgrf.cpp`

### Etapa 239 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 17)
- `src/newgrf_act5.h` · `src/newgrf_airport.cpp`
- `src/newgrf_airport.h` · `src/newgrf_airporttiles.cpp`

### Etapa 240 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 18)
- `src/newgrf_airporttiles.h` · `src/newgrf_animation_base.h`
- `src/newgrf_animation_type.h` · `src/newgrf_badge.cpp`

### Etapa 241 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 19)
- `src/newgrf_badge_config.cpp` · `src/newgrf_badge_config.h`
- `src/newgrf_badge_gui.cpp` · `src/newgrf_badge_gui.h`

### Etapa 242 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 20)
- `src/newgrf_badge_type.h` · `src/newgrf_canal.cpp`
- `src/newgrf_canal.h` · `src/newgrf_cargo.cpp`

### Etapa 243 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 21)
- `src/newgrf_cargo.h` · `src/newgrf_class.h`
- `src/newgrf_class_func.h` · `src/newgrf_commons.cpp`

### Etapa 244 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 22)
- `src/newgrf_commons.h` · `src/newgrf_config.cpp`
- `src/newgrf_debug.h` · `src/newgrf_debug_gui.cpp`

### Etapa 245 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 23)
- `src/newgrf_engine.cpp` · `src/newgrf_engine.h`
- `src/newgrf_generic.cpp` · `src/newgrf_generic.h`

### Etapa 246 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 24)
- `src/newgrf_gui.cpp` · `src/newgrf_house.cpp`
- `src/newgrf_house.h` · `src/newgrf_industries.cpp`

### Etapa 247 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 25)
- `src/newgrf_industries.h` · `src/newgrf_industrytiles.cpp`
- `src/newgrf_industrytiles.h` · `src/newgrf_object.cpp`

### Etapa 248 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 26)
- `src/newgrf_object.h` · `src/newgrf_profiling.cpp`
- `src/newgrf_profiling.h` · `src/newgrf_properties.h`

### Etapa 249 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 27)
- `src/newgrf_railtype.cpp` · `src/newgrf_railtype.h`
- `src/newgrf_roadstop.cpp` · `src/newgrf_roadstop.h`

### Etapa 250 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 28)
- `src/newgrf_roadtype.cpp` · `src/newgrf_roadtype.h`
- `src/newgrf_sound.cpp` · `src/newgrf_spritegroup.cpp`

### Etapa 251 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 29)
- `src/newgrf_station.cpp` · `src/newgrf_station.h`
- `src/newgrf_storage.cpp` · `src/newgrf_text.cpp`

### Etapa 252 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 30)
- `src/newgrf_text.h` · `src/newgrf_text_type.h`
- `src/newgrf_town.cpp` · `src/newgrf_town.h`

### Etapa 253 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 31)
- `src/newgrf_townname.cpp` · `src/newgrf_townname.h`
- `src/news_cmd.h` · `src/news_gui.cpp`

### Etapa 254 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 32)
- `src/news_gui.h` · `src/object.h`
- `src/object_cmd.cpp` · `src/object_cmd.h`

### Etapa 255 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 33)
- `src/object_gui.cpp` · `src/order_backup.cpp`
- `src/order_backup.h` · `src/order_cmd.cpp`

### Etapa 256 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 34)
- `src/order_cmd.h` · `src/order_gui.cpp`
- `src/osk_gui.cpp` · `src/palette.cpp`

### Etapa 257 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 35)
- `src/pbs.cpp` · `src/picker_func.h`
- `src/picker_gui.cpp` · `src/progress.cpp`

### Etapa 258 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 36)
- `src/progress.h` · `src/rail.cpp`
- `src/rail_cmd.cpp` · `src/rail_cmd.h`

### Etapa 259 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 37)
- `src/rail_gui.cpp` · `src/rail_gui.h`
- `src/rail_type.h` · `src/random_access_file.cpp`

### Etapa 260 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 38)
- `src/random_access_file_type.h` · `src/rev.h`
- `src/road.cpp` · `src/road_cmd.cpp`

### Etapa 261 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 39)
- `src/road_cmd.h` · `src/road_func.h`
- `src/road_gui.cpp` · `src/road_gui.h`

### Etapa 262 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 40)
- `src/road_internal.h` · `src/road_map.cpp`
- `src/road_type.h` · `src/roadstop.cpp`

### Etapa 263 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 41)
- `src/roadveh_cmd.cpp` · `src/roadveh_cmd.h`
- `src/roadveh_gui.cpp` · `src/safeguards.h`

### Etapa 264 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 42)
- `src/screensaver.cpp` · `src/screensaver.h`
- `src/screenshot.cpp` · `src/screenshot.h`

### Etapa 265 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 43)
- `src/screenshot_bmp.cpp` · `src/screenshot_gui.cpp`
- `src/screenshot_gui.h` · `src/screenshot_pcx.cpp`

### Etapa 266 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 44)
- `src/screenshot_png.cpp` · `src/settingentry_gui.cpp`
- `src/settingentry_gui.h` · `src/settings.cpp`

### Etapa 267 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 45)
- `src/settings_cmd.h` · `src/settings_func.h`
- `src/settings_gui.cpp` · `src/settings_gui.h`

### Etapa 268 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 46)
- `src/settings_table.cpp` · `src/settings_table.h`
- `src/ship_cmd.cpp` · `src/ship_cmd.h`

### Etapa 269 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 47)
- `src/ship_gui.cpp` · `src/signal.cpp`
- `src/signature.cpp` · `src/signature.h`

### Etapa 270 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 48)
- `src/signs.cpp` · `src/signs_cmd.h`
- `src/signs_func.h` · `src/signs_gui.cpp`

### Etapa 271 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 49)
- `src/signs_type.h` · `src/slider.cpp`
- `src/slider_func.h` · `src/slope_func.h`

### Etapa 272 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 50)
- `src/smallmap_gui.cpp` · `src/smallmap_gui.h`
- `src/social_integration.cpp` · `src/sound.cpp`

### Etapa 273 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 51)
- `src/soundloader.cpp` · `src/soundloader_func.h`
- `src/soundloader_opus.cpp` · `src/soundloader_raw.cpp`

### Etapa 274 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 52)
- `src/soundloader_type.h` · `src/soundloader_wav.cpp`
- `src/soundresampler_soxr.cpp` · `src/soundresampler_type.h`

### Etapa 275 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 53)
- `src/source_type.h` · `src/sprite.cpp`
- `src/sprite.h` · `src/spritecache.cpp`

### Etapa 276 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 54)
- `src/spritecache_internal.h` · `src/spritecache_type.h`
- `src/station.cpp` · `src/station_cmd.cpp`

### Etapa 277 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 55)
- `src/station_cmd.h` · `src/station_func.h`
- `src/station_gui.cpp` · `src/station_gui.h`

### Etapa 278 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 56)
- `src/station_kdtree.h` · `src/station_layout_type.h`
- `src/station_map.h` · `src/statusbar_gui.cpp`

### Etapa 279 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 57)
- `src/statusbar_gui.h` · `src/stdafx.h`
- `src/story.cpp` · `src/story_cmd.h`

### Etapa 280 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 58)
- `src/story_gui.cpp` · `src/story_type.h`
- `src/string.cpp` · `src/stringfilter.cpp`

### Etapa 281 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 59)
- `src/stringfilter_type.h` · `src/strings.cpp`
- `src/strings_internal.h` · `src/subsidy.cpp`

### Etapa 282 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 60)
- `src/subsidy_cmd.h` · `src/subsidy_func.h`
- `src/subsidy_gui.cpp` · `src/survey.cpp`

### Etapa 283 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 61)
- `src/terraform_cmd.h` · `src/terraform_gui.cpp`
- `src/terraform_gui.h` · `src/textbuf.cpp`

### Etapa 284 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 62)
- `src/textbuf_gui.h` · `src/texteff.cpp`
- `src/texteff.hpp` · `src/textfile_gui.cpp`

### Etapa 285 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 63)
- `src/textfile_type.h` · `src/tile_cmd.h`
- `src/tilearea.cpp` · `src/tilearea_airport.h`

### Etapa 286 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 64)
- `src/tilearea_airportlayout.h` · `src/tilearea_bitmap.cpp`
- `src/tilearea_bitmap.h` · `src/tilearea_diagonal.cpp`

### Etapa 287 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 65)
- `src/tilearea_diagonal.h` · `src/tilearea_orthogonal.cpp`
- `src/tilearea_orthogonal.h` · `src/tilearea_spiral.cpp`

### Etapa 288 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 66)
- `src/tilearea_wrapper.h` · `src/timetable_cmd.cpp`
- `src/timetable_cmd.h` · `src/timetable_gui.cpp`

### Etapa 289 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 67)
- `src/toolbar_gui.cpp` · `src/toolbar_gui.h`
- `src/town_cmd.cpp` · `src/town_cmd.h`

### Etapa 290 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 68)
- `src/town_gui.cpp` · `src/town_kdtree.h`
- `src/townname.cpp` · `src/townname_func.h`

### Etapa 291 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 69)
- `src/townname_type.h` · `src/track_func.h`
- `src/train_cmd.cpp` · `src/train_cmd.h`

### Etapa 292 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 70)
- `src/train_gui.cpp` · `src/transparency_gui.cpp`
- `src/transparency_gui.h` · `src/transport_type.h`

### Etapa 293 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 71)
- `src/tree_cmd.cpp` · `src/tree_cmd.h`
- `src/tree_gui.cpp` · `src/tunnel_map.cpp`

### Etapa 294 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 72)
- `src/tunnel_map.h` · `src/tunnelbridge.h`
- `src/tunnelbridge_cmd.cpp` · `src/tunnelbridge_cmd.h`

### Etapa 295 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 73)
- `src/vehicle.cpp` · `src/vehicle_cmd.cpp`
- `src/vehicle_cmd.h` · `src/vehicle_gui.cpp`

### Etapa 296 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 74)
- `src/vehicle_gui.h` · `src/vehicle_gui_base.h`
- `src/vehiclelist.cpp` · `src/vehiclelist_cmd.h`

### Etapa 297 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 75)
- `src/viewport.cpp` · `src/viewport_cmd.h`
- `src/viewport_gui.cpp` · `src/viewport_kdtree.h`

### Etapa 298 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 76)
- `src/viewport_sprite_sorter.h` · `src/viewport_sprite_sorter_sse4.cpp`
- `src/void_cmd.cpp` · `src/water.h`

### Etapa 299 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 77)
- `src/water_cmd.cpp` · `src/water_cmd.h`
- `src/waypoint.cpp` · `src/waypoint_cmd.cpp`

### Etapa 300 — Simulação, Comandos e GUI Restantes (src/ raiz) (parte 78)
- `src/waypoint_cmd.h` · `src/waypoint_func.h`
- `src/waypoint_gui.cpp` · `src/widget.cpp`
- `src/window.cpp`

---

## Glossário Rápido: Onde Ver Cada Conceito na Prática

| Conceito de C++ / Engenharia | Onde estudar neste projeto |
|---|---|
| **RAII** (gerenciamento automático de recursos) | `src/core/backup_type.hpp`, `src/misc/autorelease.hpp`, `src/library_loader.h`, `src/command_func.h`, `src/video/video_driver.hpp`, `src/openttd.cpp`, `src/script/squirrel.hpp`, `src/fileio_type.h`, `src/timer/timer.h`, `src/framerate_type.h` |
| **Ponteiros Inteligentes (`unique_ptr` / `shared_ptr` / `unique_ptr<char[]>` / Deleter Customizado)** | `src/map_func.h`, `src/widget_type.h`, `src/dropdown_type.h`, `src/network/core/http.h`, `src/station_base.h`, `src/saveload/saveload_filter.h`, `src/linkgraph/linkgraphschedule.h`, `src/script/script_instance.hpp`, `src/mixer.cpp`, `src/gfx_layout.h`, `src/news_type.h` |
| **Polimorfismo (`virtual`, `override`, `= 0`, `final`)** | `src/core/pool_type.hpp`, `src/vehicle_base.h`, `src/train.h`, `src/ship.h`, `src/effectvehicle_base.h`, `src/disaster_vehicle.h`, `src/crashlog.h`, `src/window_gui.h`, `src/station_base.h`, `src/linkgraph/linkgraphschedule.h`, `src/ai/ai_instance.hpp`, `src/music/music_driver.hpp` |
| **CRTP, Templates, Perfect Forwarding e FFI / Binding** | `src/core/strong_typedef_type.hpp`, `src/core/base_bitset_type.hpp`, `src/sortlist_type.h`, `src/vehicle_base.h`, `src/ground_vehicle.hpp`, `src/waypoint_base.h`, `src/provider_manager.h`, `src/pathfinder/yapf/yapf_common.hpp`, `src/script/squirrel_class.hpp`, `src/newgrf_spritegroup.h`, `src/mixer.cpp` |
| **Operações Bit-a-Bit & Bitsets** | `src/core/bitmath_func.hpp`, `src/core/base_bitset_type.hpp`, `src/transparency.h`, `src/map_func.h`, `src/map.cpp`, `src/tile_map.h`, `src/slope_type.h`, `src/direction_func.h`, `src/track_type.h`, `src/core/enum_type.hpp`, `src/town.h`, `src/tgp.cpp`, `src/newgrf_callbacks.h`, `src/mixer.cpp`, `src/pbs.h`, `src/order_base.h`, `src/airport.h`, `src/hotkeys.h` |
| **C++17/20/23 (`std::any`, `std::byte`, `std::variant`, `std::visit`, `std::to_chars`, `std::byteswap`, `std::erase`, `__VA_OPT__`, `std::views::transform`, `std::transform_reduce`, `is_transparent`, `[[unlikely]]`, `<bit>`, `operator<=>`, `concept`/`requires`, `std::span`, `std::ranges`, `std::source_location`, `std::endian`)** | `src/core/convertible_through_base.hpp`, `src/core/format.hpp`, `src/core/endian_func.hpp`, `src/core/string_builder.hpp`, `src/network/network_content.h`, `src/debug.h`, `src/settings_internal.h`, `src/fontcache.h`, `src/gfx_layout.h`, `src/hotkeys.h`, `src/provider_manager.h`, `src/core/bitmath_func.hpp`, `src/core/overflowsafe_type.hpp`, `src/core/flatset_type.hpp`, `src/core/geometry_type.hpp`, `src/timer/timer_game_tick.h`, `src/core/pool_type.hpp`, `src/town.h`, `src/tgp.cpp`, `src/linkgraph/linkgraph.h`, `src/script/squirrel.hpp`, `src/newgrf_spritegroup.h`, `src/strings_type.h` |
| **Iteradores Customizados, Unicode (UTF-8/UTF-16) & i18n** | `src/core/utf8.hpp`, `src/tilearea_type.h`, `src/tilearea_spiral.h`, `src/cargotype.h`, `src/string_base.h`, `src/string_func.h`, `src/strings_type.h`, `src/strings_func.h`, `src/tests/utf8.cpp` |
| **Testes Unitários (Catch2, Mocks, Meyers' Singleton, Valores Limite, `SECTION`/`GENERATE`)** | `src/tests/test_main.cpp`, `src/tests/mock_environment.h`, `src/tests/mock_fontcache.h`, `src/tests/bitmath_func.cpp`, `src/tests/overflowsafe_type.cpp`, `src/tests/math_func.cpp`, `src/tests/tilearea.cpp`, `src/tests/history_func.cpp`, `src/tests/alternating_iterator.cpp`, `src/tests/flatset_type.cpp`, `src/tests/string_builder.cpp`, `src/tests/string_inplace.cpp`, `src/tests/test_network_crypto.cpp`, `src/tests/test_script_admin.cpp`, `src/tests/test_window_desc.cpp`, `src/tests/enum_over_optimisation.cpp` |
| **Concorrência Lock-Free & Multitarefa (`std::thread`, `std::mutex`, `thread_local`, `std::atomic`, Corrotinas/Suspend)** | `src/openttd.h`, `src/thread.h`, `src/debug.h`, `src/video/video_driver.hpp`, `src/network/core/tcp.h`, `src/linkgraph/linkgraphjob.h`, `src/script/script_suspend.hpp`, `src/mixer.cpp` |
| **Padrões de Projeto (Command, Composite, Decorator, Factory, Facade, Flyweight, Interpreter, Null Object, NVI, Singleton, Strategy, Template Method)** | `command_type.h`, `depot_cmd.cpp`, `terraform_cmd.cpp`, `widget_type.h`, `saveload_filter.h`, `src/spriteloader/makeindexed.cpp`, `driver.h`, `yapf.h`, `industrytype.h`, `bridge.h`, `newgrf_spritegroup.h`, `sound_driver.hpp`, `src/sound/null_s.h`, `src/music/null_m.h`, `src/video/null_v.h`, `src/video/opengl.h`, `src/picker_gui.h`, `src/autocompletion.h`, `linkgraphschedule.h`, `provider_manager.h`, `crashlog.h`, `social_integration.h`, `ai.hpp`, `script_instance.hpp` |
| **Algoritmos & Otimizações Clássicas (A\*, Dijkstra, MCF, LZ77, SIMD SSE2, Perlin Noise, Histograma, DP, LRU, Binary Heap, HashTable, K-d Tree, Slide/`std::rotate`, Swap-and-Pop, Painter's Algorithm, Copy-on-Write, Limpeza O(1), Busca Binária)** | `yapf_base.hpp`, `yapf_road.cpp`, `src/linkgraph/mcf.h`, `src/spriteloader/grf.cpp`, `src/blitter/32bpp_sse2.hpp`, `src/core/math_func.cpp`, `src/animated_tile.cpp`, `tgp.cpp`, `linkgraph.h`, `src/misc/lrucache.hpp`, `src/misc/binaryheap.hpp`, `src/misc/hashtable.hpp`, `src/core/kdtree.hpp`, `src/core/container_func.hpp`, `spritecache.h`, `viewport_type.h`, `viewport_func.h`, `landscape.h`, `newgrf_storage.h`, `station_base.h`, `town.h` |
