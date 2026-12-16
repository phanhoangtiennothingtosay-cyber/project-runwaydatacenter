# Project Runway: Data Center

🏢 **From a single server to an entire technology empire.**

Project Runway: Data Center is a mobile-first business and infrastructure simulation game. Build data centers, assemble servers, operate cloud services, develop AI businesses, and manage the companies behind a growing technology group.

> **Revenue is optional. Electricity bills are not.**

## Current milestone — Menu and settings

The project now has an SDL3 application shell with a responsive main menu and settings screen. This is the first playable interface milestone; the campaign simulation and 3D world are not implemented yet.

### Implemented in this milestone
- SDL3 3.4.22 pinned through CMake FetchContent
- Responsive 16:9 menu with letterboxed scaling
- New campaign preview, disabled load slot, settings and exit confirmation
- Mouse/touch input and basic keyboard navigation
- Fullscreen, VSync, graphics preset, UI scale preference and FPS counter settings
- Settings persistence through SDL's per-application preferences directory
- Portable settings and menu state modules, separated from SDL rendering

Graphics preset and UI scale are stored for the adaptive 3D renderer and in-game HUD milestones. Fullscreen and VSync are applied by the SDL3 application shell.

## Design principles

- **Modular by design:** small components, explicit interfaces, and isolated responsibilities.
- **Simulation first:** business rules and simulation state remain independent of SDL3 and graphics APIs.
- **Android first:** target a broad range of Android devices with adaptive quality and performance.
- **SDL3 selected:** use SDL3 for platform, input, window and multimedia integration.
- **Portable core:** platform-specific code stays behind interfaces so a future iOS/Metal path can be added.
- **Data-driven hardware:** each historical hardware product is a separate record under data/hardware/.
- **Testable systems:** core simulation and settings rules are testable without a GPU.

## Planned game systems

The historical hardware catalogue is inclusive through 2019-12-31 and explicitly includes server CPUs, GPUs/accelerators, RAM, HDDs, SSDs, storage controllers, complete systems and supporting components. See docs/HARDWARE_CATALOG_SPEC.md.

The full sequence is recorded in docs/ROADMAP.md. The main next milestones are the simulation world/physics foundation, then the historical hardware catalogue and server assembly.

## Build

Requirements:
- CMake 3.22 or newer
- A C and C++20 compiler
- Git (CMake fetches the pinned SDL3 source)

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Run the native game shell:

~~~bash
./build/runway_sim
~~~

On Windows, the executable may be under the active configuration directory, such as build/Release/.

## Status and limitations

The current milestone is a native SDL3 menu shell with an Android ARM64 application host under `platform/android/`. The campaign setup is explicitly a preview only; no fake save game is created. The graphics quality and UI scale values are persisted for later renderer/HUD integration. The Android APK still needs CI verification and real-device lifecycle/touch validation. In-game audio, the physical world, and the 3D renderer remain unimplemented.

## License

Licensed under the Apache License 2.0 (LICENSE).
