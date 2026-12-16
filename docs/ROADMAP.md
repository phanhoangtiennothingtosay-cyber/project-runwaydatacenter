# Development Roadmap

The implementation order is deliberate: finish and verify the menu/settings shell before beginning the physical simulation and the larger hardware catalogue. A phase is not complete merely because its classes compile.

## Phase 0 — Foundation
- [x] Create C++20 CMake scaffold
- [x] Establish module and dependency rules
- [x] Add deterministic simulation clock skeleton
- [x] Add native test harness
- [x] Select SDL3 as the cross-platform platform/multimedia layer

## Phase 1 — Main menu and settings
- [x] SDL3 application/window/event loop
- [x] Responsive 16:9 menu with letterboxed scaling
- [x] Main menu navigation and quit confirmation
- [x] Touch and mouse pointer support
- [x] Keyboard Escape/Enter navigation
- [x] Settings screen and reset-to-defaults action
- [x] Persist settings in the platform preferences directory
- [x] Apply fullscreen and VSync settings
- [x] Verify native SDL3 build and unit tests on CI (2026-12-16)
- [x] Verify the Android ARM64 APK build in CI (GitHub Actions run #9, 2026-12-16)
- [ ] Validate touch layout and Android lifecycle on a real device
- [ ] Add audio controls once the audio subsystem exists

**Gate:** The menu/settings source and Android ARM64 package must build successfully before Phase 2 implementation. This gate is passed. Physical-device touch, pause/resume, back handling, surface recreation and settings persistence remain release QA tasks.

## Phase 2 — Simulation and physical world
- [x] UUIDv6 parsing, formatting and generation
- [x] Typed world entities with explicit parent/child hierarchy
- [x] Metre-based AABB geometry and static overlap checks
- [x] Placement validation: unique IDs, hierarchy, parent containment and sibling collision
- [x] Versioned binary world serialization with deterministic entity ordering
- [x] Load-time validation of entity hierarchy, bounds and collisions
- [ ] Crash-safe save replacement, save slots and migration tooling
- [ ] Simulation commands, events and fixed-step world systems
- [x] Metre-based world coordinates and configurable 3D build grid with snapping
- [ ] Build zones and per-area construction rules
- [ ] Building, floor, room and equipment editing/placement UI
- [ ] Transform-aware collision, rotation and object movement
- [ ] Dynamic physics boundaries and mobile update budgets

## Phase 3 — Historical hardware catalogue
Scope: hardware announced or commercially available from the earliest documented generations through **2019-12-31**, with announcement date and actual market availability recorded separately.

- Mainframes, minicomputers, workstations and complete server systems
- Server CPUs: Intel Xeon, AMD Opteron/EPYC (through 2019), IBM POWER, SPARC and other historically relevant families
- Server GPUs and accelerators: NVIDIA Tesla, AMD FirePro/Instinct, Intel accelerators, Google TPU and other products available by the cutoff
- RAM: generations, DIMM types, ECC, capacities, speeds, ranks and compatibility
- Storage drives: HDD and SSD, including IDE/PATA, SCSI, SAS, SATA, PCIe and NVMe generations
- Storage infrastructure: RAID/HBA controllers, drive backplanes, tape systems and storage shelves
- Motherboards, chipsets, sockets, chassis, PSUs, NICs, cooling and interconnects
- Release lifecycle, historical launch prices and dated used-market price ranges where evidence exists
- Source-backed compatibility and exact technical specifications; unknown values stay unknown

Every product is an independent data record under data/hardware/; adding a product must not require an engine rewrite.

## Phase 4 — Server assembly and validation
- Chassis, motherboard, CPU, RAM, GPU, storage, PSU, cooling and networking selection
- Socket, memory, PCIe, physical clearance, power and thermal compatibility
- Firmware/boot diagnostics and benchmark flow
- Reusable server blueprints and batch deployment

## Phase 5 — Data center infrastructure
- Buildings, rooms, racks and placement capacity
- Grid power, UPS, generators and redundancy
- Cooling, water, thermal load and PUE
- Network topology, IPv4/IPv6 and IPAM
- Fire safety and physical security

## Phase 6 — Companies, services and economy
- Parent groups, subsidiaries, legal identities and independent ledgers
- Hosting, VPS, dedicated, cloud, GPU, AI, database and storage services
- Central resource allocator to prevent double-selling capacity
- Customers, contracts, SLA, metering, pricing and billing
- Taxes, salaries, electricity, water, maintenance, transit, rent and insurance
- Cash flow, debt, insolvency and consolidated group reporting

## Phase 7 — Advanced systems
- AI training and inference resource estimation
- Research and technology progression
- Acquisitions, mergers and late-game operations
- iOS/Metal platform path after Android is stable

## Engineering gates
- Unit-test pure domain logic without SDL or a GPU.
- Test compatibility and accounting invariants with deterministic fixtures.
- Add integration tests for interactions between resource allocation, services and finance.
- Add performance tests for large worlds and many simulated servers.
- Keep platform/backend tests separate from portable core tests.
