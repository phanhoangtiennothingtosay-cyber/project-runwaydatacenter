# Project Runway: Data Center

🏢 **From a single server to an entire technology empire.**

Project Runway: Data Center is a mobile-first business and infrastructure simulation game. Build data centers, assemble servers, operate cloud services, develop AI businesses, and manage the companies behind a growing technology group.

> **Revenue is optional. Electricity bills are not.**

## Current milestone — Menu and settings

The project has an SDL3 application shell with a responsive main menu and settings screen. Native Linux builds/tests and the Android ARM64 debug APK have passed CI. The project is now beginning the platform-independent world and placement foundation; it is not a complete playable game yet.

### Implemented in this milestone
- SDL3 3.4.22 pinned through CMake FetchContent
- Responsive 16:9 menu with letterboxed scaling
- New campaign preview, disabled load slot, settings and exit confirmation
- Mouse/touch input and basic keyboard navigation
- Fullscreen, VSync, graphics preset, UI scale preference and FPS counter settings
- Settings persistence through SDL's per-application preferences directory
- Android ARM64 debug APK built successfully in GitHub Actions
- Portable settings and menu state modules, separated from SDL rendering
- UUIDv6 IDs, typed world hierarchy, metre-based AABB geometry and static placement validation
- Versioned binary world save/load with deterministic entity ordering and load-time validation
- Configurable 3D build grid with metre-based cell coordinates and position/bounds snapping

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

The historical hardware catalogue is inclusive through 2019-12-31 and explicitly includes server CPUs, GPUs/accelerators, RAM, HDDs, SSDs, storage controllers, complete systems and supporting components. The initial seed set contains nine source-backed records, including the 1956 IBM RAMAC, Xeon/EPYC CPUs, Tesla V100/T4 accelerators, DDR4 ECC RDIMM, NVMe SSD and separate SATA/SAS enterprise HDD variants. See docs/HARDWARE_CATALOG_SPEC.md and data/hardware/README.md.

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

The menu/settings shell has passed native Linux build/tests and Android ARM64 APK packaging in CI. The New Campaign screen is still a preview and does not create a save. Graphics preset and UI scale are persisted for later renderer/HUD integration. Real-device touch and lifecycle QA remains outstanding. World implementation has started, but dynamic physics, 3D rendering, gameplay systems and the hardware catalogue are not complete.

## License

Licensed under the Apache License 2.0 (LICENSE).
