# Architecture Overview

## 1. Architectural goals

Project Runway is a simulation-heavy, mobile-first game. The architecture must support a large number of interacting business and infrastructure systems without coupling simulation rules to a specific graphics API or operating system.

The project uses C++20. SDL3 is the selected cross-platform platform and multimedia layer. The simulation core remains independent of SDL3.

## 2. High-level layers

```text
Presentation
  Touch UI / HUD / Menus
  Renderer frontend (IRenderer)
        |
Rendering backends
  OpenGL ES baseline candidate for broad Android coverage
  Vulkan optional high-performance path
  SDL_GPU backend where supported and validated
        |
SDL3 platform layer
  Window / events / input / audio / app integration
  Graphics context and surface integration
        |
Application layer
  Game session / Save orchestration
        |
Simulation layer
  Time / World / Simulation orchestration
  Companies / Infrastructure / Hardware
  Networking / Services / Finance
        |
Shared domain primitives
  IDs / Units / Result / Events
        |
Platform and persistence ports
  Files / Storage / Device capabilities
```

The diagram is conceptual. The repository now contains the SDL3 menu/settings shell, a portable simulation clock, UUIDv6 identity primitives, and the first world/placement model. The dynamic physical simulation and 3D renderer are still under development.

## 3. Dependency rules

1. Domain and simulation modules must not include Android, JNI, SDL, Vulkan, OpenGL, or UI headers.
2. Platform-specific code may depend on core interfaces; core must never depend on platform implementations.
3. Rendering consumes read-only presentation data. It does not own or mutate business state.
4. Systems communicate through explicit interfaces, commands, events, or well-defined data transfer objects.
5. Avoid circular dependencies. Shared types belong in small, stable core headers.
6. Keep each module independently testable. Prefer focused source/header pairs over giant manager classes.
7. SDL3 belongs in platform/presentation adapters, not in the simulation engine.
8. Concrete graphics backends must remain replaceable behind renderer-facing interfaces.

## 4. SDL3 platform and rendering strategy

SDL3 is selected as the shared platform/multimedia layer for Android-first development and later platform expansion. Its responsibilities include application/window integration, event processing, input, audio, and graphics-context/surface integration.

Keep the game's renderer as an independent module behind `IRenderer`. SDL3 is not itself the game's complete 3D engine, and its rendering APIs serve different purposes:

- **SDL_Renderer** is SDL's higher-level 2D rendering API. It is suitable for 2D UI, overlays, and tooling, but it is not the chosen foundation for the game's full 3D world renderer.
- **SDL_GPU** is SDL's lower-level GPU API for modern rendering workflows. Its documented backends include Vulkan, Direct3D 12, and Metal; Android support exists but is limited by device/driver feature availability.
- **OpenGL ES / Vulkan** can be implemented as separate 3D renderer backends using SDL3 for platform and graphics-context integration. OpenGL ES is the broad-compatibility baseline candidate for Android; Vulkan is an optional path selected only after runtime capability checks and device testing.

The exact 3D backend rollout remains subject to compatibility and performance validation across low/mid-range and high-end Android devices. Do not assume SDL_GPU is available on every Android device. A later iOS implementation can use a Metal-based path without changing simulation code.

Official references:
- SDL3 development FAQ: https://wiki.libsdl.org/SDL3/FAQDevelopment
- SDL_GPU API and platform requirements: https://wiki.libsdl.org/SDL3/CategoryGPU
- SDL_Renderer backend selection: https://wiki.libsdl.org/SDL3/SDL_HINT_RENDER_DRIVER

## 5. Planned module boundaries

| Module | Responsibility |
| --- | --- |
| core | UUID IDs, units, errors, events, simulation time, common primitives |
| simulation | Tick scheduling and system orchestration |
| hardware | Product catalog, component specifications, compatibility |
| server_assembly | Chassis, motherboard, CPU, memory, storage, power and thermal validation |
| infrastructure | Buildings, rooms, racks, power, UPS, generators, cooling |
| networking | IPv4, IPv6, subnets, network segments, IPAM |
| services | Hosting, VPS, dedicated, cloud, GPU, AI, storage and other offerings |
| resource_management | Capacity allocation, workload placement, reservations |
| companies | Legal entities, parent groups, subsidiaries, ownership |
| finance | Ledgers, accounting, taxes, payroll, expenses, cash flow |
| workforce | Employees, skills, salaries, productivity and training |
| research | Technology progression, unlocks and development |
| ai_simulation | Model configuration, training/inference resource estimation |
| presentation | HUD, menus, dashboards, view models and touch interaction |
| world | Entity hierarchy, containment, build areas and world ownership |
| persistence | Versioned world snapshots, deterministic entity ordering and load validation |
| physics | Metre-based bounds, static overlap and placement validation |
| platform | SDL3 integration, Android lifecycle, device capabilities, storage and platform adapters |
| rendering | Renderer frontend, render resources, and replaceable graphics backends |

These are domain boundaries, not a mandate to create empty code for every future feature immediately.

## 6. World and static placement foundation

The world module owns typed entities: land plots, buildings, floors, rooms, racks, servers and hardware components. Each entity has a stable UUID and metre-based axis-aligned bounds, with Y as the vertical axis.

Placement validates ID uniqueness, parent/child type rules, containment within the parent, and overlap with blocking siblings. Face-touching bounds are permitted, allowing adjacent objects without a false collision. A configurable metre-based 3D build grid maps positions to cells and snaps positions/bounds to grid intersections. The physics module contains pure geometry and has no SDL dependency.

This is static placement/collision validation, not yet rigid-body dynamics, gravity, fluids, cable simulation or thermal simulation. Those are separate future systems.

## 7. Shared resource allocation

All commercial services must reserve capacity through one resource-management authority. A CPU core, GPU, RAM range, storage pool, power budget, or network capacity must not be sold twice.

Service modules describe demand and contract terms. The allocator validates and reserves capacity. Billing and SLA systems consume recorded usage and service events.

## 8. Simulation time

The simulation clock is independent of wall-clock rendering. It advances in fixed-size steps, with a bounded catch-up count to avoid an unbounded update spiral on slower mobile devices.

Rendering may interpolate between simulation states, but must not decide business outcomes.

## 9. Android-first strategy

- Design touch interaction for phones and tablets from the beginning.
- Scale visual quality, effects, draw distance, and simulation workload by device capability.
- Use LOD, culling, instancing for repeated racks/equipment, and asset streaming where measurements justify them.
- Establish memory, thermal, and frame-time budgets before adding expensive visual features.
- Keep SDL3 app/window integration and Android lifecycle outside the simulation library.
- Detect graphics capabilities at runtime; never assume a specific backend or feature set.

## 10. Data-driven content

Hardware and balance catalogs belong in versioned data files under `data/`, not hard-coded into simulation classes. Each record should have a stable identifier, source/provenance, release timing where relevant, and explicit compatibility data.

Historical specifications must be verified from reliable sources. Unknown values should remain unknown rather than being fabricated.

## 11. Testing strategy

- Unit-test pure domain logic without a renderer.
- Test compatibility and accounting invariants with deterministic fixtures.
- Add integration tests for interactions between resource allocation, services, and finance.
- Add performance tests for large worlds and many simulated servers.
- Keep device/backend tests separate from portable core tests.
