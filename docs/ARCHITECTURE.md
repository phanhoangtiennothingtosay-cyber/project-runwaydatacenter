# Architecture Overview

## 1. Architectural goals

Project Runway is a simulation-heavy, mobile-first game. The architecture must support a large number of interacting business and infrastructure systems without coupling simulation rules to a specific graphics API or operating system.

The initial scaffold deliberately uses only the C++20 standard library. No rendering engine, Android framework, or third-party dependency is selected yet.

## 2. High-level layers

```text
Presentation
  Touch UI / HUD / Menus
  Rendering frontend
        |
Platform adapters
  Android application lifecycle
  Input adapter
  Graphics backend (TBD)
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

The diagram is conceptual. The scaffold currently implements only a small simulation clock and simulation coordinator.

## 3. Dependency rules

1. Domain and simulation modules must not include Android, JNI, SDL, Vulkan, OpenGL, or UI headers.
2. Platform-specific code may depend on core interfaces; core must never depend on platform implementations.
3. Rendering consumes read-only presentation data. It does not own or mutate business state.
4. Systems communicate through explicit interfaces, commands, events, or well-defined data transfer objects.
5. Avoid circular dependencies. Shared types belong in small, stable core headers.
6. Keep each module independently testable. Prefer focused source/header pairs over giant manager classes.
7. Third-party libraries must be justified and recorded before being introduced.

## 4. Planned module boundaries

| Module | Responsibility |
| --- | --- |
| core | IDs, units, errors, events, simulation time, common primitives |
| simulation | World state, tick scheduling, system orchestration |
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
| platform | Android lifecycle, device capabilities, storage and rendering adapters |

These are domain boundaries, not a mandate to create empty code for every future feature immediately.

## 5. Shared resource allocation

All commercial services must reserve capacity through one resource-management authority. A CPU core, GPU, RAM range, storage pool, power budget, or network capacity must not be sold twice.

Service modules describe demand and contract terms. The allocator validates and reserves capacity. Billing and SLA systems consume recorded usage and service events.

## 6. Simulation time

The simulation clock is independent of wall-clock rendering. It advances in fixed-size steps, with a bounded catch-up count to avoid an unbounded update spiral on slower mobile devices.

Rendering may interpolate between simulation states, but must not decide business outcomes.

## 7. Rendering abstraction

The core exposes no graphics API. A future renderer interface will receive presentation data and device capability settings.

The first graphics backend remains undecided. Candidate backends must be evaluated against Android device coverage, driver stability, performance, thermal behavior, and maintainability before selection. A future iOS backend should implement the same platform-facing contracts.

## 8. Android-first strategy

- Design touch interaction for phones and tablets from the beginning.
- Scale visual quality, effects, draw distance, and simulation workload by device capability.
- Use LOD, culling, instancing for repeated racks/equipment, and asset streaming where measurements justify them.
- Establish memory, thermal, and frame-time budgets before adding expensive visual features.
- Keep Android app lifecycle and native window integration outside the simulation library.

## 9. Data-driven content

Hardware and balance catalogs belong in versioned data files under `data/`, not hard-coded into simulation classes. Each record should have a stable identifier, source/provenance, release timing where relevant, and explicit compatibility data.

Historical specifications must be verified from reliable sources. Unknown values should remain unknown rather than being fabricated.

## 10. Testing strategy

- Unit-test pure domain logic without a renderer.
- Test compatibility and accounting invariants with deterministic fixtures.
- Add integration tests for interactions between resource allocation, services, and finance.
- Add performance tests for large worlds and many simulated servers.
- Keep device/backend tests separate from portable core tests.
