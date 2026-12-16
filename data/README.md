# Game Data

Versioned game content belongs here rather than being hard-coded into engine systems.

Planned data domains:
- `hardware/`: historically released hardware products and specifications. The initial source-backed seed set is in `hardware/index.json`; each model is an independent JSON record.
- `services/`: service definitions and billing units
- `economy/`: prices, taxes, wages, energy and operating-cost parameters
- `technology/`: unlocks and technology progression

Prefer a documented schema, stable IDs, explicit units, and source/provenance fields. Keep unknown facts unknown; do not fabricate historical specifications.
