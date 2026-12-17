# TEDS implementation and audit promptset

Portable transducer data formats, IEEE 1451.4 first, separate editions, virtual images and optional storage.

Begin with [START_HERE.md](START_HERE.md). The 77 prompts follow the
`prompts` array in [SEQUENCE.json](SEQUENCE.json). IDs are stable. Use the
first eligible unfinished stage, preserving open evidence requirements.
The table is a work plan. See [progress](PROGRESS.md) for execution status.
The [pre-promptset](pre/README.md) runs before stage 1 and closes the
[repository audit](../audit-2026-12-16.md).

## Shared contracts

| File | Purpose |
| --- | --- |
| [START_HERE.md](START_HERE.md) | Copyable instructions for one stage, preparation or a full run |
| [COMMON.md](COMMON.md) | Execution, resumption and checkpoints |
| [SEQUENCE.json](SEQUENCE.json) | Version 3 order, dependencies and outputs |
| [PROGRESS.md](PROGRESS.md) | Current execution status |
| [HANDOFFS.md](HANDOFFS.md) | Outputs and boundaries |
| [SOURCE_MAP.md](SOURCE_MAP.md) | Pinned peer files and design precedents |
| [CONVENTIONS.md](CONVENTIONS.md) | Public API and build conventions |
| [SILICON.md](SILICON.md) | Device profiles and physical storage boundaries |
| [ENGINEERING.md](ENGINEERING.md) | Behavior and failure handling |
| [EVIDENCE.md](EVIDENCE.md) | Primary sources and independent fixtures |
| [COVERAGE.md](COVERAGE.md) | Implementation paths |
| [FULL_COVERAGE.md](FULL_COVERAGE.md) | Requirement ownership |
| [VERIFICATION.md](VERIFICATION.md) | Commands and evidence levels |
| [CLI_CONTRACT.md](CLI_CONTRACT.md) | Command behavior and side effects |
| [DELEGATION.md](DELEGATION.md) | Ownership and independent review |

## Ordered prompts

Use array order, including inserted IDs. The Requires column lists mandatory
predecessors. A “one of” group needs one completed alternative **in addition**
to the mandatory entries. A template requirement uses the separate
[member check](HANDOFFS.md#template-evidence) for the selected branch and direction.
Check the actual capability, evidence and external conditions in the prompt.
See the [audit record](AUDIT.md).


| # | Complete task | Requires | Type |
| ---: | --- | --- | --- |
| 1 | [Compare codec APIs and consumer boundaries](1_ecosystem-core-audit.md) | — | software |
| 2 | [Reproduce existing builds and package checks](2_tooling-peer-audit.md) | 1 | software |
| 3 | [Build a clause and independent fixture register](3_evidence-register.md) | 1 | software |
| 4 | [Audit the existing foundation and evidence boundaries](4_audit-foundations.md) | 1, 2, 3 | audit |
| 5 | [Harden the bit stream and partial reader](5_primitive-boundaries.md) | 4 | software |
| 6 | [Test source lifetime and replacement throughout capture](6_snapshot-safety.md) | 4 | software |
| 7 | [Preserve raw images and prove physical capacity arithmetic](7_raw-image-safety.md) | 4 | software |
| 8 | [Review offline robustness and fault coverage](8_audit-raw-foundation.md) | 5, 6, 7 | audit |
| 11 | [Build bounded scalar conversion mechanisms](11_scalar-codecs.md) | 8 | software |
| 12 | [Build bounded section traversal mechanisms](12_section-grammar.md) | 8 | software |
| 13 | [Build a bounded template descriptor runtime](13_descriptor-runtime.md) | 8, 11, 12 | software |
| 9 | [Resolve the shared IEEE 1451.4-2004 grammar](9_mixed-mode-evidence.md) | 8 | software |
| 10 | [Validate Basic TEDS identity and Chr5](10_basic-identity.md) | 9 | software |
| 74 | [Bind IEEE 1451.4-2004 scalar encodings and units](74_scalar-binding.md) | 11, 9, 10 | software |
| 75 | [Bind IEEE 1451.4-2004 selectors and termination](75_selector-binding.md) | 12, 9, 10, 74 | software |
| 76 | [Bind Basic and template traversal to IEEE 1451.4-2004](76_runtime-binding.md) | 13, 9, 10, 74, 75 | software |
| 14 | [Audit the mixed-mode grammar and runtime](14_audit-mixed-mode-core.md) | 10, 13, 74, 75, 76 | audit |
| 15 | [Implement bridge sensor template 33](15_bridge-33.md) | 14 | software |
| 16 | [Implement current-loop sensor template 31](16_current-loop-31.md) | 14 | software |
| 17 | [Implement voltage-output sensor template 30](17_voltage-30.md) | 14 | software |
| 18 | [Audit the first three sensor codecs](18_audit-first-sensors.md) | 15, 16, 17 | audit |
| 19 | [Implement calibration table template 40](19_calibration-table-40.md) | 14 | software |
| 20 | [Implement polynomial calibration template 41](20_polynomial-41.md) | 14 | software |
| 21 | [Implement frequency response template 42](21_frequency-response-42.md) | 14 | software |
| 22 | [Audit calibration sections and storage limits](22_audit-calibration.md) | 19, 20, 21 | audit |
| 23 | [Parse and validate Template Description Language on the host](23_tdl-parser.md) | 9 | software |
| 24 | [Compile reviewed TDL into bounded descriptors](24_tdl-compiler.md) | 13, 14, 23 | software |
| 25 | [Implement resistance and divider templates 32 and 39](25_resistance-divider-32-39.md) | 14 | software |
| 26 | [Implement displacement and strain templates 34 and 35](26_displacement-strain-34-35.md) | 14 | software |
| 27 | [Implement temperature sensor templates 36 through 38](27_temperature-36-38.md) | 14 | software |
| 28 | [Implement acceleration and force templates 25, 26 and 43](28_dynamic-force-25-26-43.md) | 14 | software |
| 29 | [Implement microphone templates 27 through 29](29_acoustic-27-29.md) | 14 | software |
| 30 | [Audit template coverage and the TDL compiler](30_audit-template-catalogue.md) | 18, 22, 24 | audit |
| 31 | [Handle registered extensions, manufacturer sections and user data](31_extensions-user-data.md) | 14 | software |
| 32 | [Measure complete logical records before encoding](32_exact-record-sizing.md) | 14 + template (sensor) | software |
| 33 | [Edit and re-encode complete logical records offline](33_lossless-record-editor.md) | 32 | software |
| 34 | [Audit the complete IEEE 1451.4-2004 logical codec](34_audit-2004-codec.md) | 30, 31, 33 | audit |
| 35 | [Implement host files and explicit virtual TEDS formats](35_virtual-containers.md) | 8 | software |
| 36 | [Complete DS2430A mapping and legacy record dispatch](36_legacy-storage.md) | 8 | software |
| 73 | [Resolve and test explicitly selected historical draft records](73_legacy-draft.md) | 8 | software |
| 37 | [Implement bounded node lists and selected region mapping](37_multi-node-mapping.md) | 8, 9, 75 | software |
| 38 | [Review and implement ISO/IEC/IEEE 21451-4:2010](38_iso-mixed-mode.md) | 8 | software |
| 39 | [Define the optional region adapter using a fake owner](39_storage-contract.md) | 8 | software |
| 40 | [Connect an optional OneWireEEPROM read adapter](40_onewire-read.md) | 39 | software |
| 68 | [Capture multiple regions through one serialized owner](68_multi-node-adapter.md) | 37, 40 | software |
| 72 | [Preserve DS2430A register provenance through the adapter](72_legacy-register-adapter.md) | 36, 40 | software |
| 41 | [Plan a bounded maintenance edit with backup](41_maintenance-plan.md) | 33, 39 | software |
| 42 | [Execute and verify authorized ordinary-memory updates](42_onewire-write.md) | 40, 41 | software |
| 69 | [Exercise interrupted updates and explicit recovery](69_extension-recovery.md) | 31, 42 | software |
| 43 | [Deliver an offline inspector and bounded export tool](43_host-inspector.md) | 8 | software |
| 44 | [Review physical mappings and optional dependency isolation](44_audit-storage.md) | 39, 43 | audit |
| 70 | [Audit optional bindings and interruption recovery](70_audit-adapters.md) | 44 + one of 40, 42, 68, 69, 72 | audit |
| 45 | [Implement the shared IEEE 1451.0 envelope](45_common-envelope.md) | 8 | software |
| 77 | [Implement IEEE 1451.0-2024 class framing and module topology](77_common-2024-topology.md) | 45 | software |
| 46 | [Implement 2024 calibration, response and transfer records](46_common-2024-calibration.md) | 45, 77 | software |
| 47 | [Complete the 2024 text, interface and extension inventory](47_common-2024-extensions.md) | 45, 77 | software |
| 48 | [Build the independent IEEE 1451.0-2007 codec](48_common-2007.md) | 45 | software |
| 49 | [Qualify the ISO 21450 common-function edition independently](49_common-iso-21450.md) | 45, 48 | software |
| 50 | [Implement legacy digital module and channel blocks by edition](50_digital-blocks.md) | 8 | software |
| 51 | [Implement historical IEEE 1451.3-2003 multidrop records](51_multidrop-2003.md) | 8 | software |
| 52 | [Implement IEEE 1451.5-2007 physical interface records](52_wireless-2007.md) | 45 | software |
| 53 | [Implement RFID sensor and actuator data by publication](53_rfid-records.md) | 8 | software |
| 54 | [Project records into read-only views with source provenance](54_record-projection.md) | 8 | software |
| 55 | [Audit edition isolation and evidence for the available codecs](55_audit-editions.md) | 54 | audit |
| 56 | [Verify distribution and selectable codec builds](56_consumer-packaging.md) | 8 | software |
| 71 | [Verify the shipped PlatformIO archive and consumer](71_platformio-distribution.md) | 56 | software |
| 57 | [Exercise bounded firmware consumers and measure resources](57_embedded-examples.md) | 8 | software |
| 58 | [Verify bridge interoperability using independent editors](58_editor-evidence.md) | 15, 33 | software |
| 59 | [Extend independent verification to every claimed template](59_editor-matrix.md) | 3 + template (any) | software |
| 60 | [Prepare immutable port snapshots for firmware owners](60_port-snapshot.md) | 8, 43 | software |
| 61 | [Verify integrated offline and optional consumer jobs](61_ci-foundation.md) | 44, 55, 56, 71, 60 | ci |
| 62 | [Qualify Class 2 reading on a separate memory line](62_hil-class-two.md) | 15, 40 | physical |
| 63 | [Qualify authorized maintenance on a test transducer](63_hil-maintenance.md) | 42, 62 | physical |
| 64 | [Qualify Class 1 switching and identity isolation](64_hil-class-one.md) | 40 | physical |
| 65 | [Verify multi-node placement with an independent reader](65_hil-multi-node.md) | 15, 68 | physical |
| 66 | [Review reader evidence and firmware readiness](66_audit-hardware.md) | 40 + one of 62, 63, 64, 65 | audit |
| 67 | [Audit delivered coverage and release readiness](67_final-independent-audit.md) | 44, 55, 56, 60 | audit |
