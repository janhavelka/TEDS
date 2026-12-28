# TEDS implementation and audit promptset

Portable transducer data formats, IEEE 1451.4 first, separate editions, virtual images and optional storage.

Begin with [START_HERE.md](START_HERE.md). The `prompts` array in
[SEQUENCE.json](SEQUENCE.json) contains 75 offline assignments. Stages
78–80 deliver and rehearse the bench firmware and runner before use.
The [manual campaign](HIL.md) keeps cases 62–65 and independent audit
66 outside dispatch. Revisit 67 after their reports change. Use the
first eligible NOT_STARTED or PARTIAL stage, preserving open evidence
requirements. Revisit BLOCKED stages under [COMMON](COMMON.md#checkpoint-and-resume-rules).
See [progress](PROGRESS.md) for stage status and the
[architecture review](AUDIT.md#architecture-review-20-december-2026)
for the design changes and remaining limits.

For a change to an existing path, find the [responsible layer](../architecture.md#what-changes-together)
and [its implementation and tests](ENGINEERING.md#where-to-extend-the-code).
The stages describe how to deliver and verify that code. Several stages
extend the same functions.

## Shared contracts

| File | Purpose |
| --- | --- |
| [START_HERE.md](START_HERE.md) | Instructions for one stage, the foundation review or a full run |
| [COMMON.md](COMMON.md) | Execution, resumption and checkpoints |
| [SEQUENCE.json](SEQUENCE.json) | Version 5 order, dependencies, inputs and review scope |
| [HIL.md](HIL.md) | Single manual campaign and independent capture review |
| [PROGRESS.md](PROGRESS.md) | Current execution status |
| [HANDOFFS.md](HANDOFFS.md) | Outputs and boundaries |
| [SOURCE_MAP.md](SOURCE_MAP.md) | Pinned peer files and design precedents |
| [CONVENTIONS.md](CONVENTIONS.md) | Public API and build conventions |
| [SILICON.md](SILICON.md) | Device profiles and physical storage boundaries |
| [ENGINEERING.md](ENGINEERING.md) | Reusable operations, tests, ownership and failure handling |
| [EVIDENCE.md](EVIDENCE.md) | Primary sources and independent fixtures |
| [COVERAGE.md](COVERAGE.md) | Implementation paths |
| [FULL_COVERAGE.md](FULL_COVERAGE.md) | Requirement ownership |
| [VERIFICATION.md](VERIFICATION.md) | Commands and evidence levels |
| [CLI_CONTRACT.md](CLI_CONTRACT.md) | Command behavior and side effects |
| [DELEGATION.md](DELEGATION.md) | Ownership and independent review |

## Ordered prompts

Use array order, including inserted IDs. The index below follows evidence
order, placing the manual records before their final review in 67. The Requires column lists mandatory
predecessors. A “one of” group needs one completed alternative **in addition**
to the mandatory entries. A template requirement uses the separate
[member check](HANDOFFS.md#template-evidence) for the selected branch and direction.
Check the actual capability, evidence and external conditions in the prompt.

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
| 30 | [Audit template coverage and the TDL compiler](30_audit-template-catalogue.md) | 18, 22 | audit |
| 31 | [Handle registered extensions, manufacturer sections and user data](31_extensions-user-data.md) | 14 | software |
| 32 | [Measure complete logical records before encoding](32_exact-record-sizing.md) | 14 + template (sensor) | software |
| 33 | [Edit and re-encode complete logical records offline](33_lossless-record-editor.md) | 32 | software |
| 34 | [Audit the complete IEEE 1451.4-2004 logical codec](34_audit-2004-codec.md) | 30, 31, 33 | audit |
| 35 | [Implement host files and explicit virtual TEDS formats](35_virtual-containers.md) | 8 | software |
| 36 | [Verify DS2430A application-register mapping and lock evidence](36_legacy-storage.md) | 8 | software |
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
| 78 | [Build the campaign runner and read-only fixture firmware](78_bench-runner.md) | 39 | software |
| 79 | [Implement scratch maintenance and rehearse interruption recovery](79_bench-maintenance.md) | 78 | software |
| 80 | [Audit the integrated rehearsal and freeze the bench candidate](80_audit-rehearsal.md) | 78, 79 | audit |
| 62 | [Qualify Class 2 reading on a separate memory line](62_hil-class-two.md) | 15, 40, 80 | physical |
| 63 | [Qualify authorized maintenance on a test transducer](63_hil-maintenance.md) | 42, 62, 80 | physical |
| 64 | [Qualify Class 1 switching and identity isolation](64_hil-class-one.md) | 40, 80 | physical |
| 65 | [Verify multi-node placement with an independent reader](65_hil-multi-node.md) | 15, 68, 80 | physical |
| 66 | [Review reader evidence and firmware readiness](66_audit-hardware.md) | 40 + one of 62, 63, 64, 65 | audit |
| 67 | [Review the tested subset and outstanding evidence](67_final-independent-audit.md) | 44, 55, 56, 60 | audit |

## Evidence gates

Check [operator availability](PROGRESS.md#external-inputs) before starting. Stages 1, 2,
35, 39, 50 and 53 allow [partial starts](COMMON.md). Two other partial starts need
explicit selection, because `--next` skips them while the input is missing. Stage 57's
host cases can run before `target-sdk`. After the freeze, a manually selected case can run before
`reference-reader` once every other input is YES and the run is authorized
([rules](SILICON.md#bench-firmware)). In groups 25–29 record a
[blocked remainder](../reports/index.md#template-handoffs) to keep verified members
available while later fixtures are missing. Reviews cover every delivered subject below.
Only the Requires column above defines prerequisites. Use the
[report format](../reports/index.md) to record minimum checks and gaps. The
[release check](VERIFICATION.md#release-scope) runs separately from 67.

| Gate | External inputs | Audits | Minimum review | Remote CI |
| --- | --- | --- | --- | --- |
| Gate 1 | peer-at21cs11, peer-tmp1x2, peer-tmp11x, peer-onewire | — | — | — |
| Gate 2 | tooling-tmp1x2, tooling-tmp11x | — | — | — |
| Gate 4 | — | 1, 2, 3 | peer-api, host-runner, evidence-register | — |
| Gate 8 | — | 5, 6, 7 | bit-boundaries, snapshot-faults, raw-images | — |
| Gate 9 | 1451-4-2004 | — | — | — |
| Gate 10 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 74 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 75 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 76 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 14 | 1451-4-2004, mixed-vectors | 11, 12, 13, 9, 10, 74, 75, 76 | identity, scalars, selectors, traversal | — |
| Gate 15 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 16 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 17 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 18 | 1451-4-2004, mixed-vectors | 15, 16, 17 | bridge, current-loop, voltage | — |
| Gate 19 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 20 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 21 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 22 | 1451-4-2004, mixed-vectors | 15, 16, 17, 19, 20, 21, 25, 26, 27, 28, 29 | tables, polynomial, frequency-response, sensor-dispatch | — |
| Gate 23 | 1451-4-2004, tdl-files | — | — | — |
| Gate 24 | 1451-4-2004, tdl-files, mixed-vectors | — | — | — |
| Gate 25 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 26 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 27 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 28 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 29 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 30 | 1451-4-2004, mixed-vectors | 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29 | member-coverage | — |
| Gate 31 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 32 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 33 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 34 | 1451-4-2004, mixed-vectors | 3, 11, 12, 13, 9, 10, 74, 75, 76, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33 | catalogue, extensions, sizing, editing | — |
| Gate 35 | virtual-container | — | — | — |
| Gate 36 | 1451-4-2004, ds2430a | — | — | — |
| Gate 73 | 1451-4-2004, draft-records | — | — | — |
| Gate 37 | 1451-4-2004, node-list | — | — | — |
| Gate 38 | 1451-4-2004, 21451-4-2010, iso-mixed-vectors | — | — | — |
| Gate 39 | onewire-profile | — | — | — |
| Gate 40 | onewire-driver | — | — | — |
| Gate 68 | onewire-driver, driver-multi | — | — | — |
| Gate 72 | onewire-driver, driver-register, ds2430a | — | — | — |
| Gate 41 | 1451-4-2004, mixed-vectors | — | — | — |
| Gate 42 | onewire-driver, driver-write | — | — | — |
| Gate 69 | onewire-driver, driver-write | — | — | — |
| Gate 44 | — | 35, 36, 73, 37, 38, 39, 40, 68, 72, 41, 42, 69, 43 | storage-contract, raw-inspector | — |
| Gate 70 | onewire-driver | 39, 40, 68, 72, 41, 42, 69, 44, 60 | pinned-driver, read-faults | — |
| Gate 45 | 1451-0-2007, 1451-0-2024, envelope-vectors | — | — | — |
| Gate 77 | 1451-0-2024, 2024-vectors | — | — | — |
| Gate 46 | 1451-0-2024, 2024-vectors | — | — | — |
| Gate 47 | 1451-0-2024, 2024-vectors | — | — | — |
| Gate 48 | 1451-0-2007, 2007-vectors | — | — | — |
| Gate 49 | 1451-0-2007, 21450-2010, 21450-vectors | — | — | — |
| Gate 50 | 1451-2-1997, 21451-2-2010 | — | — | — |
| Gate 51 | 1451-3-2003 | — | — | — |
| Gate 52 | 1451-0-2007, 1451-5-2007 | — | — | — |
| Gate 53 | 1451-7-2010, 21451-7-2011 | — | — | — |
| Gate 55 | — | 45, 77, 46, 47, 48, 49, 50, 51, 52, 53, 54 | projection, unsupported-editions | — |
| Gate 71 | platformio, remote-ci | — | — | Required |
| Gate 57 | target-sdk | — | — | — |
| Gate 58 | bridge-editors | — | — | — |
| Gate 59 | template-editors | — | — | — |
| Gate 61 | remote-ci | — | — | Required |
| Gate 78 | onewire-driver | — | — | — |
| Gate 80 | onewire-driver, target-sdk | 78, 79 | read-only-builds, maintenance-recovery, campaign-rehearsal | — |
| Gate 62 | 1451-4-2004, onewire-driver, reference-reader, bench-class-2, onewire-tag, target-sdk | — | — | — |
| Gate 63 | onewire-driver, driver-write, reference-reader, bench-maintenance, onewire-tag, target-sdk | — | — | — |
| Gate 64 | 1451-4-2004, onewire-driver, reference-reader, bench-class-1, onewire-tag, target-sdk | — | — | — |
| Gate 65 | onewire-driver, driver-multi, reference-reader, bench-multi, onewire-tag, target-sdk | — | — | — |
| Gate 66 | bench-records | 40, 57, 58, 59, 60, 80, 62, 63, 64, 65 | reader-captures, firmware-binding | — |
| Gate 67 | — | 1, 2, 3, 4, 5, 6, 7, 8, 11, 12, 13, 9, 10, 74, 75, 76, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 73, 37, 38, 39, 40, 68, 72, 41, 42, 69, 43, 44, 70, 45, 77, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 71, 57, 58, 59, 60, 61, 78, 79, 80, 62, 63, 64, 65, 66 | storage-verdict, edition-verdict, packaging, consumer-handoff | — |

## Release features

Only the following delivered implementations and qualified physical campaigns
can appear in checkpoint claims. Reviews, plans, test infrastructure and
supporting campaigns supply evidence for these features. A partial producer
covers only its [verified portions or template handoffs](../reports/index.md).

| Subject | Required classes | Stage IDs |
| --- | --- | --- |
| Feature software | host-test | 11, 12, 13, 10, 74, 75, 76, 15, 16, 17, 19, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31, 32, 33, 35, 36, 73, 37, 38, 39, 40, 68, 72, 42, 69, 43, 45, 77, 46, 47, 48, 49, 50, 51, 52, 53, 54, 60 |
| Feature physical | physical-test, independent-interoperability, target-build | 62, 63, 64, 65 |
