# Historical Hardware Catalogue Specification

## Scope

The catalogue covers real hardware from the earliest documented generations through **2019-12-31**. The cutoff is inclusive. A product must not appear in the historical game catalogue before its documented announcement/release and actual market availability.

The catalogue is data, not engine code. Each concrete product or meaningful model variant gets its own version-controlled record under data/hardware/. Content updates must not require changes to the C++ simulation engine.

## Product families

### Computing systems
- Mainframes, including early commercial and enterprise systems
- Minicomputers and departmental systems
- Workstations
- Rack, tower, blade and modular servers
- Complete OEM server families and model variants

### CPUs
- Intel server processors, including Xeon families available by the cutoff
- AMD server processors, including Opteron and EPYC generations available by the cutoff
- IBM POWER and historically relevant IBM server processors
- SPARC and other historically significant server architectures
- Other x86, RISC and proprietary server processor lines where source evidence supports inclusion

Record architecture, microarchitecture, process node, package/socket, cores, threads, base/turbo clocks, cache, TDP, memory channels, supported memory types, NUMA behavior, instruction extensions, PCIe generation/lanes, launch date and market availability.

### GPUs and accelerators
- NVIDIA Tesla and other compute-capable server accelerators available by the cutoff
- AMD FirePro and Instinct server/workstation accelerators available by the cutoff
- Intel server and accelerator products available by the cutoff
- Google TPU generations commercially or otherwise documented as available by the cutoff
- Other datacenter accelerators with reliable historical documentation

Record compute architecture, chip, process, VRAM type/capacity/bandwidth, supported precision formats, board power, interconnect, form factor, cooling, host interface and supported software stack where known. Distinguish a GPU, an accelerator card and a complete accelerator system.

### Memory
- Early memory technologies relevant to historical systems
- SDRAM, DDR generations through DDR4 and products available by 2019
- Registered/buffered, unbuffered, ECC, non-ECC, RDIMM, LRDIMM and other module variants
- DIMM/SO-DIMM and proprietary server memory formats

Record capacity, type, speed/data rate, timings where known, rank, voltage, ECC/buffering, module form factor, channel population rules and platform compatibility.

### Storage devices and storage systems
Storage is a first-class hardware category; do not omit drives.

- HDD: historical interfaces and generations including IDE/PATA, SCSI, SATA, SAS and Fibre Channel where applicable
- SSD: SATA, SAS, PCIe and NVMe products available by 2019
- Historical removable and tape storage systems, including enterprise tape generations where relevant
- Storage shelves, enclosures, drive backplanes and controllers
- RAID controllers, HBAs and storage adapters

Record capacity, physical form factor, interface/protocol, rotational speed for HDDs, cache, sequential/random performance when sourced, endurance/write rating for SSDs, controller, sector format, hot-swap support, power and compatibility. Distinguish a drive from a controller, enclosure, array and complete storage system.

### Supporting components
- Motherboards and chipsets
- CPU sockets and memory topology
- PSU and redundant power modules
- Chassis, rack units, risers and backplanes
- NICs, Fibre Channel adapters and network offload cards
- RAID/HBA cards
- Fans, heatsinks, liquid-cooling hardware and other thermal components
- Connectors, cables and expansion standards where they affect compatibility

## Record structure

Each product record should include:

- id: immutable product identifier used by saves and references
- category and subcategory
- manufacturer, product name and model variant
- announced_at, released_at, market_available_from and market_available_until
- architecture, process_node, form_factor and interfaces
- Category-specific technical specifications with explicit units
- compatibility: sockets, chipsets, memory, buses, form factor, power and firmware constraints
- historical_pricing: MSRP/launch price with currency, region and date; dated used-market ranges only where evidence exists
- lifecycle: launch, end-of-life, support status when known
- sources: source title, publisher, URL, publication/access date and fields supported by that source
- confidence or per-field provenance; unknown values must be null/omitted rather than invented

The canonical schema is `data/hardware/schema/hardware-product.schema.json`; the initial index is `data/hardware/index.json`. Each product JSON record is independently traceable through `provenance.sources`, which lists the exact fields supported by each source. The initial source-backed seed set is intentionally small and is not an exhaustive historical inventory. Exact real-world specifications must be verified against manufacturer archives, manuals, datasheets, standards bodies or other reliable historical sources. Never fill missing values with guesses.

The catalogue validator is `tools/validate_hardware_catalog.py`. It checks index/record consistency, stable ID uniqueness, required metadata, source provenance, valid JSON structure and the 2019-12-31 cutoff. The CI workflow runs it on every push and pull request.

## Historical simulation rules

- Products unlock no earlier than their documented market availability in the selected campaign timeline.
- Announcement date and actual market availability are separate facts.
- New hardware is expensive at launch; historical prices and used prices must have a date and currency/region context.
- Depreciation, failure rate and reliability are game-balance parameters, not claims about every individual real product.
- Old hardware can remain useful for low-cost services, storage, legacy workloads or compatibility scenarios.
