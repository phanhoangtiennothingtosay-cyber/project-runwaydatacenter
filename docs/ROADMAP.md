# Development Roadmap

This roadmap is a proposed implementation sequence. It does not imply that later systems already exist.

## Phase 0 — Foundation
- [x] Create C++20 CMake scaffold
- [x] Establish module and dependency rules
- [x] Add a deterministic simulation clock skeleton
- [x] Add a native test harness
- [ ] Validate the build on the primary development environment

## Phase 1 — Core simulation
- Stable IDs and serialization contracts
- Simulation world and entity ownership
- Save/load versioning
- Event and command interfaces
- Deterministic test fixtures

## Phase 2 — Hardware and server assembly
- Historical hardware data schema
- CPU, motherboard, RAM, GPU, storage, PSU, chassis and cooling models
- Compatibility validation
- Server blueprints and deployment

## Phase 3 — Data center infrastructure
- Buildings, rooms, racks and placement
- Power distribution, UPS and generators
- Cooling capacity and thermal simulation
- Network topology and IPv4/IPv6 IPAM

## Phase 4 — Service economy
- Service catalog and customer contracts
- Central resource allocator
- Workload manager and usage metering
- Pricing, billing and SLA simulation

## Phase 5 — Companies and finance
- Parent groups and subsidiaries
- Ownership and intercompany transactions
- Accounting, taxation, payroll and operating expenses
- Consolidated financial reporting

## Phase 6 — Android application and presentation
- Android application shell and lifecycle
- Touch-first UI and view models
- Device capability detection
- Rendering backend selection and implementation
- Adaptive quality, asset streaming and performance budgets

## Phase 7 — Advanced businesses
- Cloud platform simulation
- AI training and inference resource estimation
- Research and technology progression
- Acquisitions, expansion and late-game operations

## Engineering gate

A phase should not be considered complete merely because its classes compile. It must have tests for its core rules, documented interfaces, and a clear integration path with adjacent modules.
