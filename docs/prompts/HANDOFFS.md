# TEDS handoffs

Each ID names the producing stage's integrated work, tests and report.
Record the concrete paths, revisions and limitations in that report. A successor
must verify the artifacts it consumes. External prerequisites in the prompt
remain in force even when the dependency rows are complete.

For a “one of” group, verify the selected producer and record its actual output
and revision in the report. The unconditional Consumes list excludes alternatives.
Reopen affected consumers if their selected evidence changes.

## Template evidence

For each template in 15–17, 19–21 and 25–29, use only stage 13's
`descriptor-schema-v1` and `decoded-result-v1` through the stage 14
reviewed binding. Add the definition to the selected table. Keep rules
unique to that template beside it. Reuse the same caller and traversal
for every ID. Test each definition alone and omitted. An omitted body of
unknown length stops traversal and remains available for exact export.
Publish the verified branch and direction rows below, keep missing cases
open and retest enabled consumers as each member lands.

The `template_ids` on each producer in [the sequence](SEQUENCE.json) assign
the 19 IDs once. Use the [report format](../reports/index.md#template-handoffs)
for the current verified members. Update each [manifest](../../data/templates-1451-4-2004.json)
entry individually. Only `implemented` with `evidence` pointing to the matching
producer report can qualify. Pair decode and encode evidence for
each branch of the same ID. Check independent fixtures and all applicable
branches before declaring an ID implemented. Every implemented ID needs
its producer's evidence, even in a partial group.
A `COMPLETE` producer covers all its IDs. A `PARTIAL` group in 25–29 may
publish only verified members with passing checks and complete prerequisites.
A bare status supplies no member. Keep failed or pending cases in the gaps.
Use the [blocked remainder](../reports/index.md#template-handoffs) field
when the remaining IDs need unavailable fixtures.

The checker evaluates `requires_template` separately from `depends_on` and
`requires_any`. Both ordinary gates still require `COMPLETE`. For eligibility
it searches verified rows. For completion it checks the consumer's explicit
selection against those rows. Stage 32 (`sensor`) needs at least one sensor
encode row. Stage 33 tests both directions of the edited branches,
including a sensor from 32. Carry the selected pairs through maintenance
planning in 41 and the physical edit in 63. Stage 58's [bridge exchange](../reports/index.md#bridge-editor-exchange)
needs the template 33 decode and encode rows from 15 for each tested branch
and the exact stage 33 editor report. Stage 59 (`any`) can use a sensor
or calibration decode row for read or an encode row for export. Record the
[matrix inputs](../reports/index.md#campaign-inputs) for each exchange.
Edited re-import needs both directions tested on that branch by a completed
stage 33 at the reported revision and report digest.
One verified member never supplies another ID or branch.

## Conditional paths

- Share bounded host file operations between 35 and 43. Whichever lands
  first supplies them. Named wrappers still need 35's verified inputs.
- Stages 43, 57 and 60 can use raw or family results directly. When 54
  and a consumer both expose the same properties, reuse 54's projection
  and retest them together. The later delivery owns that comparison.
  Keep 43 as a test reference for 60. Firmware never links the CLI.
  These comparisons add no prerequisite to the raw paths.
- Stage 22 requires 19–21. For `sensor-dispatch`, use independent prefixes
  and complete fixtures while sensor codecs are pending. Review every
  delivered sensor from 15–17 and 25–29, including partial groups. Test full
  dispatch for each compatible combination and cite the reviewed definition
  for exclusions. Refresh 22 when these deliveries or their evidence change.
- Stages 30 and 34 inventory 25–43 and cite the selected rows. Stage 30 keeps 18
  and 22 as its minimum and reviews 23 and 24 once their reports list evidence
  classes. Include delivered members of 25–29 without waiting for unfinished
  siblings. Stage 34 retains 30, 31 and 33 and reconciles the role matrix against
  the current reports from 3 and
  9. A scoped verdict lists exclusions. Full coverage needs complete evidence.
- Stages 32, 37 and 39 share one storage profile value: the whole 1451.4
  memory or a separate non-1451.4 selection. Whichever lands first adds it
  beside `planPagedStorage` in the core. The adapter reuses it.
- Stages 38, 43, 54, 57, 60 and 64 can start from raw evidence. For mixed-mode
  semantic identity use 10's `basic-identity`. Template decoding additionally
  needs stage 13's `decoded-result-v1`, 14's reviewed bindings and an exact
  decode row from 15–17, 19–21 or 25–29. For extensions require 31's
  `extensions-user-data` and its specific reviewed definition. Retest each
  enabled consumer when a producer lands or changes.
- Stage 38 records [parity inputs](../reports/index.md#parity-inputs)
  for stage 8 and each additional IEEE operation. A full review claim
  additionally requires 34's full `audit-2004-codec` verdict. Raw parity
  alone does not require the full logical implementation. Stage 64 uses the
  independent constant-current fixture capture and identity alongside 40.
- Stage 56 records the [packaged adapters](../reports/index.md#packaged-adapters)
  and their test reports at one driver commit. Repeat the matrix for any
  addition, withdrawal or changed evidence before 71 and 61.
- [78](78_bench-runner.md) and [79](79_bench-maintenance.md) deliver
  the software and tests. [80](80_audit-rehearsal.md) audits their
  integration and freezes the inputs for the [campaign](HIL.md).
- Cases 62–65 bind the 80 report and record the [tag, build and handoffs](../reports/index.md#physical-campaigns)
  used in each campaign. Stage 63 includes the plan from 41, the snapshot
  and inspector (60 and 43) once delivered, and recovery and extension
  reports (69 and 31) for an extension test. Stage 65 includes the mapping
  from 37 that the adapter uses.
  Stage 66 reviews the current campaign reports and their selected template
  rows, including editor exchanges from 58 and 59. A raw Class 1 campaign
  needs no bridge row.
- Stage 68 uses 37's assembly plan for ordinary nodes. Adding a node
  with an application register also requires 36's mapper and 72's capture
  tested with the driver used by 68. Reject that combination until tested.
  Retest it when either path changes.
- Every alternative for 70 includes 40's driver, directly or through its
  prerequisites. Stage 70 can review the driver before 60 delivers a port snapshot.
  When 60 supplies evidence, compare the snapshot with the physical
  regions and logical records. Revisit 70 when that evidence changes.
- For other decoded records 43, 54, 57 and 60 require the matching output
  from 73, 38, 77, 46–49 or 50–53 below. Stage 45 alone supplies no class
  decoder. The four-octet paths in 48, 49 and 52 need no 2024 topology
  from 77, but stage 45 itself needs `1451-0-2024` and five-octet vectors.
  Isolated PHY parsing in 52 consumes no module fields from 48.

## Stage outputs

| Stage | Produced IDs | Usable output and boundary |
| --- | --- | --- |
| 1 | `ecosystem-core-audit` | Preserve the working offline API while identifying exactly what a complete transducer record must supply. |
| 2 | `tooling-peer-audit`, `host-test-entry` | Establish the build baseline and deliver a single host test entry point. |
| 3 | `evidence-register` | Publish the clause and fixture register as versioned UTF-8 JSON in `data/evidence.json`. |
| 4 | `audit-foundations` | Check the current capabilities against source and actual builds before extending them. |
| 5 | `primitive-boundaries` | Strengthen the current primitive implementations without assigning unreviewed field semantics. |
| 6 | `snapshot-safety` | Prevent an interrupted read from publishing a stale or mixed-generation image. |
| 7 | `raw-image-safety` | Make unmodified export and simple page construction reliable before any template semantics are available. |
| 8 | `audit-raw-foundation` | Establish an independently reviewed raw-image baseline for all codec families. |
| 11 | `scalar-mechanisms` | Provide bounded raw and scaled field operations with synthetic parameters only. |
| 12 | `section-traversal` | Traverse bounded sections and report stop offsets using caller-supplied test rules. |
| 13 | `descriptor-runtime`, `descriptor-schema-v1`, `decoded-result-v1` | Deliver Descriptor v1 and DecodedResult v1 as the only template interface. Use one bounded traversal to validate, measure, decode and encode. |
| 9 | `mixed-mode-evidence` | Define the exact 2004 logical record rules needed by the first mixed-mode reader and writer. Keep template-specific questions independently actionable. |
| 10 | `basic-identity` | Add semantic identity decoding and encoding beside the existing lossless raw interface. Preserve the distinction between ordinary, special, reserved and unresolved identities. |
| 74 | `scalar-binding` | Provide reusable field readers and writers for the reviewed 2004 scalar representations. Keep raw codes available whenever engineering units lose precision. |
| 75 | `selector-binding` | Build a bounded section parser and framing writer for logical 2004 records while preserving the deliberately partial prefix API. |
| 76 | `runtime-binding` | Bind the stage 13 runtime to reviewed identity, scalar and selector rules. Represent Basic as a separate root layout without any registered template ID. |
| 14 | `audit-mixed-mode-core` | Reconstruct the first complete logical traversal independently of the implementation. Limit this audit to the common grammar, identity, scalars and descriptor runtime. |
| 15 | `bridge-33` | Deliver the first complete sensor path for a bridge load cell. Handle every documented branch of template 33 independently of other sensor and calibration definitions. |
| 16 | `current-loop-31` | Implement bidirectional template 31 for current-output transducers. Preserve the distinction between electrical current and the physical quantity it represents. |
| 17 | `voltage-30` | Add template 30 encoding and decoding with explicit precision choices and independent electrical and physical ranges. |
| 18 | `audit-first-sensors` | Verify the complete bridge, current-loop and voltage record paths with an independent reading of each branch table. |
| 19 | `calibration-table-40` | Decode and encode calibration point metadata with explicit counts, units, domain and precision. Keep application of the calibration outside the codec. |
| 20 | `polynomial-41` | Support segmented polynomial calibration metadata with independently bounded segments and terms. Retain coefficient representation, domain and ordering. |
| 21 | `frequency-response-42` | Represent frequency response tables without losing frequency or amplitude conventions. Keep signal correction and interpolation in the consuming application. |
| 22 | `audit-calibration` | Verify all three calibration templates as logical metadata. Test how each interacts with a preceding sensor whenever its reviewed definition permits that combination. |
| 23 | `tdl-parser` | Build an offline host parser for authorized 2004 Template Description Language definitions. Keep executable input, implicit downloads and parser dependencies out of the embedded runtime. |
| 24 | `tdl-compiler` | Generate deterministic static descriptors for the portable runtime from validated definitions. Keep the host compiler optional for ordinary library builds. |
| 25 | `resistance-divider-32-39` | Add separate bidirectional definitions for resistance-output sensors and potentiometric dividers. Keep each template independently selectable. |
| 26 | `displacement-strain-34-35` | Encode and decode linear and rotary differential transformer metadata and strain gauge metadata as separate template definitions. |
| 27 | `temperature-36-38` | Provide separate bidirectional definitions for thermocouples, resistance temperature detectors and thermistors. Preserve the identity and interpretation of each temperature technology. |
| 28 | `dynamic-force-25-26-43` | Support IEPE acceleration and force sensors, charge amplifiers with accelerometers and charge amplifiers with force transducers as separately identified definitions. |
| 29 | `acoustic-27-29` | Support a microphone with built-in preamplifier, a preamplifier with microphone and a capacitive microphone as three distinct sensor arrangements. |
| 30 | `audit-template-catalogue` | Audit the delivered subset and, when delivered, the TDL compiler. Inventory all 19 IDs and record exclusions separately from the verified branches. |
| 31 | `extensions-user-data` | Extend section handling to user content and separately identified template definitions. Keep unknown data recoverable even when semantic interpretation must stop. |
| 32 | `exact-record-sizing` | Compute exact sizes for selected 2004 records and expose the difference between logical data, rounded bytes and the physical space needed for a chosen simple mapping. |
| 33 | `lossless-record-editor` | Add a bounded offline editor that changes selected fields only when their identity, access role, representation and section extent are known. |
| 34 | `audit-2004-codec` | Verify the complete logical record path from explicit edition selection to safe re-encoding. State exactly which 2004 features the evidence supports. |
| 35 | `virtual-containers` | Use physical captures and logical bytes offline, including on hosts with no chip library installed. |
| 36 | `legacy-storage` | Handle the one-time-programmable application register and main region without exposing either as an ordinary flat writable area. |
| 73 | `legacy-draft` | Handle a historical draft only under its own provenance and reviewed layout. Keep this optional path independent of current mixed-mode and application-register mapping. |
| 37 | `multi-node-mapping` | Make a logical capture spanning nodes trustworthy and reproducible. |
| 38 | `iso-mixed-mode` | Give the ISO mixed-mode edition an explicit implementation and independent evidence trail. |
| 39 | `storage-contract` | Develop a reusable storage contract before the physical memory library is ready. |
| 40 | `onewire-read` | Read exact physical regions from a reviewed OneWireEEPROM implementation through the optional adapter. |
| 68 | `multi-node-adapter` | Build the host-tested adapter path for one TEDS record spanning multiple nodes. Keep independent sensors on one wire distinct from a single multi-node record. |
| 72 | `legacy-register-adapter` | Connect the application-register mapper to an exact driver profile while keeping irreversible register writes inaccessible. |
| 41 | `maintenance-plan` | Produce an exact reviewable update without issuing a hardware command. |
| 42 | `onewire-write` | Connect verified update plans to the driver's exact write outcomes using host simulation first. |
| 69 | `extension-recovery` | Provide an optional transaction protocol for an owner-supplied extension. Test the integration using synthetic fixtures. Registration, durable storage and admission belong to the caller. |
| 43 | `host-inspector` | Give developers a usable command-line tool for current capabilities and later codecs. |
| 44 | `audit-storage` | Audit available storage features without tying offline progress to a physical driver release. |
| 70 | `audit-adapters` | Independently verify every available storage integration using its real public contracts. Retain the exact gaps for absent features. |
| 45 | `common-envelope` | Deliver one bounded envelope module for both IEEE 1451.0 identifier shapes, independent of class grammars, 2024 topology and module captures. |
| 77 | `common-2024-topology` | Decode and encode offline common-function records under `Ieee1451_0_2024`. Keep record integrity separate from module consistency. |
| 46 | `common-2024-calibration` | Represent channel conversion metadata without applying calibration or triggering a device command. |
| 47 | `common-2024-extensions` | Support the remaining reviewed 2024 record types with explicit limits on text, schema and interface interpretation. |
| 48 | `common-2007` | Support explicitly identified 2007 common-function captures without upgrading their records to the 2024 model. |
| 49 | `common-iso-21450` | Expose `Iso21450_2010` under its own dispatch and evidence, retaining the edition selected by the caller. |
| 50 | `digital-blocks` | Support the IEEE 1451.2-1997 digital block formats, with the ISO/IEC/IEEE 21451-2:2010 tag on the same codec. Keep transducer access and addressing in consumers. |
| 51 | `multidrop-2003` | Preserve endpoint and channel association in explicit historical captures. Scope this stage to offline records. |
| 52 | `wireless-2007` | Decode and encode captured wireless interface metadata without linking a radio stack or changing live settings. |
| 53 | `rfid-records` | Handle RFID data from IEEE 1451.7-2010 and ISO/IEC/IEEE 21451-7:2011 under separate edition tags, with explicit tag-region evidence. |
| 54 | `record-projection` | Offer a common inspection view while preserving enough information to export every original capture exactly. |
| 55 | `audit-editions` | Independently audit stages 45–54 and 77 against their original instructions. Keep a separate verdict for each publication and every incomplete branch. |
| 56 | `consumer-packaging` | Make each delivered feature consumable in a clean project, including a core-only build. |
| 71 | `platformio-distribution` | Verify the PlatformIO and ESP-IDF archives and their isolated consumers. Missing package evidence leaves this checkpoint open while native work continues. |
| 57 | `embedded-examples` | Demonstrate the codec inside a target application with no mandatory physical memory. |
| 58 | `editor-evidence` | Verify reading, unchanged export and edited re-import of template 33 with two independent editors. |
| 59 | `editor-matrix` | Apply the same interoperability criteria to each additional supported template and calibration branch. |
| 60 | `port-snapshot` | Expose the facts a consumer needs without importing any product-specific policy. |
| 61 | `ci-foundation` | Make every currently supported subset reproducible on the exact candidate revision. |
| 78 | `bench-runner` | Prepare one offline-tested entry point and the Class 1, Class 2 and multi-node read configurations. |
| 79 | `bench-maintenance-path` | Prepare the separate scratch build and verify every mutation and recovery boundary without hardware. |
| 80 | `bench-freeze` | Independently verify the full campaign on fakes and freeze the tested firmware, runner and evidence procedures. |
| 62 | `hil-class-two` | Compare the selected separate-line fixture with an independently known bridge record. Assess Class 2 electrical requirements separately from device and record identity. |
| 63 | `hil-maintenance` | Verify the full plan, program and re-read cycle on an approved scratch fixture. |
| 64 | `hil-class-one` | Evaluate a Class 1 binding separately from the Class 2 port and the portable format library. |
| 65 | `hil-multi-node` | Confirm the actual node list and captures correspond to the intended record and source generations. |
| 66 | `audit-hardware` | Check the initial port and each further delivered physical setup independently. |
| 67 | `tested-subset-review` | Determine which exact features can be claimed and which still require evidence. |
