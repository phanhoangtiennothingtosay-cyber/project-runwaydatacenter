# Project Runway: Data Center

🏢 **From a single server to an entire technology empire.**

Project Runway: Data Center is a mobile-first business and infrastructure simulation game. Build data centers, assemble servers, operate cloud services, develop AI businesses, and manage the companies behind a growing technology group.

> **Revenue is optional. Electricity bills are not.**

## Project status

This repository currently contains the initial C++20 architecture scaffold. It is a foundation for development, not a playable game yet.

### Design principles

- **Modular by design:** small components, explicit interfaces, and isolated responsibilities.
- **Simulation first:** business rules and simulation state remain independent of the rendering backend.
- **Android first:** target a broad range of Android devices with adaptive quality and performance.
- **SDL3 selected:** use SDL3 for cross-platform platform and multimedia integration while keeping the 3D renderer replaceable.
- **Portable core:** keep platform-specific code behind interfaces so other platforms, including a future iOS/Metal backend, can be added.
- **Data-driven content:** hardware catalogs, balance values, and other content should live outside engine code.
- **Testable systems:** core simulation rules should be testable without a GPU or Android device.

## Planned systems

- Server assembly and hardware compatibility
- Data center construction, racks, power, cooling, and networking
- IPv4/IPv6 addressing and IP address management
- Hosting, VPS, dedicated servers, cloud, GPU, and AI services
- Companies, subsidiaries, employees, contracts, and customers
- Accounting, taxation, operating costs, and cash flow
- Historical hardware progression through 2019
- Adaptive rendering and mobile touch interfaces

## Repository layout

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for module boundaries and dependency rules, and [docs/ROADMAP.md](docs/ROADMAP.md) for the staged implementation plan.

## Build the native development target

Requirements:
- CMake 3.22 or newer
- A C++20 compiler

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the scaffold executable:

```bash
./build/runway_sim
```

The native executable is a development and test harness. SDL3 integration, Android packaging, and concrete graphics backends will be added in later stages.

## License

Licensed under the [Apache License 2.0](LICENSE).
