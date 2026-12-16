# Historical Hardware Data

The catalogue is data-driven. Every product/model variant is an independent JSON record, indexed by `index.json`.

## Current seed data

This initial sample deliberately spans several eras and major datacenter component classes:
- Early random-access storage: IBM 350 RAMAC (1956)
- Server CPUs: AMD EPYC 7601 and Intel Xeon Platinum 8180
- Datacenter accelerators: NVIDIA Tesla V100 and Tesla T4
- Server memory: Samsung 64GB DDR4-2666 ECC RDIMM
- Enterprise storage: Intel DC P3700 NVMe SSD and Seagate 12TB SATA/SAS HDD variants

This seed set is not exhaustive. It is a format and verification baseline for expanding historical coverage back through the earliest computing generations and forward to 2019-12-31.

## Record rules

- Stable IDs must never be repurposed.
- Each model or materially different variant gets its own record.
- Announcement, product release, first customer shipment, and public market availability are separate fields.
- `market_available_by` means a source demonstrates that the product existed by that date; it is not a claim about the exact first sale.
- Unknown dates/specifications remain null or absent. Do not interpolate from a later product.
- Prices require currency, region, date and a source.
- Every technical field must be supported by at least one source in `provenance.sources`.
- Compatibility is explicit; an interface label alone is not proof that every motherboard supports the device.

Schema: `schema/hardware-product.schema.json`
