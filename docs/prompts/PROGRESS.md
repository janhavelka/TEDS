# TEDS progress

This ledger tracks numbered work only. The existing foundation and
[promptset review](AUDIT.md) are separate. Use the exact
[report format](../reports/index.md) when a stage starts. The stage ID is
stable even where a later addition appears earlier in the sequence.
Stages 78–80 prepare the runner offline. The [manual campaign](HIL.md)
owns 62–66. Those rows track evidence and never enter scheduled selection.

| Stage | Objective | Current state and evidence |
| --- | --- | --- |
| [1](1_ecosystem-core-audit.md) | Compare codec APIs and consumer boundaries | COMPLETE [report](../reports/prompt_1.md) |
| [2](2_tooling-peer-audit.md) | Reproduce existing builds and package checks | COMPLETE [report](../reports/prompt_2.md) |
| [3](3_evidence-register.md) | Build a clause and independent fixture register | COMPLETE [report](../reports/prompt_3.md) |
| [4](4_audit-foundations.md) | Audit the existing foundation and evidence boundaries | COMPLETE [report](../reports/prompt_4.md) |
| [5](5_primitive-boundaries.md) | Harden the bit stream and partial reader | COMPLETE [report](../reports/prompt_5.md) |
| [6](6_snapshot-safety.md) | Test source lifetime and replacement throughout capture | COMPLETE [report](../reports/prompt_6.md) |
| [7](7_raw-image-safety.md) | Preserve raw images and prove physical capacity arithmetic | COMPLETE [report](../reports/prompt_7.md) |
| [8](8_audit-raw-foundation.md) | Review offline robustness and fault coverage | COMPLETE [report](../reports/prompt_8.md) |
| [11](11_scalar-codecs.md) | Build bounded scalar conversion mechanisms | COMPLETE [report](../reports/prompt_11.md) |
| [12](12_section-grammar.md) | Build bounded section traversal mechanisms | COMPLETE [report](../reports/prompt_12.md) |
| [13](13_descriptor-runtime.md) | Build a bounded template descriptor runtime | COMPLETE [report](../reports/prompt_13.md) |
| [9](9_mixed-mode-evidence.md) | Resolve the shared IEEE 1451.4-2004 grammar | COMPLETE [report](../reports/prompt_9.md) |
| [10](10_basic-identity.md) | Validate Basic TEDS identity and Chr5 | COMPLETE [report](../reports/prompt_10.md) |
| [74](74_scalar-binding.md) | Bind IEEE 1451.4-2004 scalar encodings and units | COMPLETE [report](../reports/prompt_74.md) |
| [75](75_selector-binding.md) | Bind IEEE 1451.4-2004 selectors and termination | COMPLETE [report](../reports/prompt_75.md) |
| [76](76_runtime-binding.md) | Bind Basic and template traversal to IEEE 1451.4-2004 | COMPLETE [report](../reports/prompt_76.md) |
| [14](14_audit-mixed-mode-core.md) | Audit the mixed-mode grammar and runtime | COMPLETE [report](../reports/prompt_14.md) |
| [15](15_bridge-33.md) | Implement bridge sensor template 33 | COMPLETE [report](../reports/prompt_15.md) |
| [16](16_current-loop-31.md) | Implement current-loop sensor template 31 | COMPLETE [report](../reports/prompt_16.md) |
| [17](17_voltage-30.md) | Implement voltage-output sensor template 30 | COMPLETE [report](../reports/prompt_17.md) |
| [18](18_audit-first-sensors.md) | Audit the first three sensor codecs | COMPLETE [report](../reports/prompt_18.md) |
| [19](19_calibration-table-40.md) | Implement calibration table template 40 | BLOCKED [report](../reports/prompt_19.md) |
| [20](20_polynomial-41.md) | Implement polynomial calibration template 41 | BLOCKED [report](../reports/prompt_20.md) |
| [21](21_frequency-response-42.md) | Implement frequency response template 42 | BLOCKED [report](../reports/prompt_21.md) |
| [22](22_audit-calibration.md) | Audit calibration sections and storage limits | NOT_STARTED |
| [23](23_tdl-parser.md) | Parse and validate Template Description Language on the host | COMPLETE [report](../reports/prompt_23.md) |
| [24](24_tdl-compiler.md) | Compile reviewed TDL into bounded descriptors | BLOCKED [report](../reports/prompt_24.md) |
| [25](25_resistance-divider-32-39.md) | Implement resistance and divider templates 32 and 39 | COMPLETE [report](../reports/prompt_25.md) |
| [26](26_displacement-strain-34-35.md) | Implement displacement and strain templates 34 and 35 | COMPLETE [report](../reports/prompt_26.md) |
| [27](27_temperature-36-38.md) | Implement temperature sensor templates 36 through 38 | COMPLETE [report](../reports/prompt_27.md) |
| [28](28_dynamic-force-25-26-43.md) | Implement acceleration and force templates 25, 26 and 43 | BLOCKED [report](../reports/prompt_28.md) |
| [29](29_acoustic-27-29.md) | Implement microphone templates 27 through 29 | PARTIAL [report](../reports/prompt_29.md) |
| [30](30_audit-template-catalogue.md) | Audit template coverage and the TDL compiler | NOT_STARTED |
| [31](31_extensions-user-data.md) | Handle registered extensions, manufacturer sections and user data | COMPLETE [report](../reports/prompt_31.md) |
| [32](32_exact-record-sizing.md) | Measure complete logical records before encoding | COMPLETE [report](../reports/prompt_32.md) |
| [33](33_lossless-record-editor.md) | Edit and re-encode complete logical records offline | COMPLETE [report](../reports/prompt_33.md) |
| [34](34_audit-2004-codec.md) | Audit the complete IEEE 1451.4-2004 logical codec | NOT_STARTED |
| [35](35_virtual-containers.md) | Implement host files and explicit virtual TEDS formats | BLOCKED [report](../reports/prompt_35.md) |
| [36](36_legacy-storage.md) | Verify DS2430A application-register mapping and lock evidence | COMPLETE [report](../reports/prompt_36.md) |
| [73](73_legacy-draft.md) | Resolve and test explicitly selected historical draft records | COMPLETE [report](../reports/prompt_73.md) |
| [37](37_multi-node-mapping.md) | Implement bounded node lists and selected region mapping | COMPLETE [report](../reports/prompt_37.md) |
| [38](38_iso-mixed-mode.md) | Review and implement ISO/IEC/IEEE 21451-4:2010 | COMPLETE [report](../reports/prompt_38.md) |
| [39](39_storage-contract.md) | Define the optional region adapter using a fake owner | COMPLETE [report](../reports/prompt_39.md) |
| [40](40_onewire-read.md) | Connect an optional OneWireEEPROM read adapter | BLOCKED [report](../reports/prompt_40.md) |
| [68](68_multi-node-adapter.md) | Capture multiple regions through one serialized owner | NOT_STARTED |
| [72](72_legacy-register-adapter.md) | Preserve DS2430A register provenance through the adapter | NOT_STARTED |
| [41](41_maintenance-plan.md) | Plan a bounded maintenance edit with backup | NOT_STARTED |
| [42](42_onewire-write.md) | Execute and verify authorized ordinary-memory updates | NOT_STARTED |
| [69](69_extension-recovery.md) | Exercise interrupted updates and explicit recovery | NOT_STARTED |
| [43](43_host-inspector.md) | Deliver an offline inspector and bounded export tool | COMPLETE [report](../reports/prompt_43.md) |
| [44](44_audit-storage.md) | Review physical mappings and optional dependency isolation | COMPLETE [report](../reports/prompt_44.md) |
| [70](70_audit-adapters.md) | Audit optional bindings and interruption recovery | NOT_STARTED |
| [45](45_common-envelope.md) | Implement the shared IEEE 1451.0 envelope | NOT_STARTED |
| [77](77_common-2024-topology.md) | Implement IEEE 1451.0-2024 class framing and module topology | NOT_STARTED |
| [46](46_common-2024-calibration.md) | Implement 2024 calibration, response and transfer records | NOT_STARTED |
| [47](47_common-2024-extensions.md) | Complete the 2024 text, interface and extension inventory | NOT_STARTED |
| [48](48_common-2007.md) | Build the independent IEEE 1451.0-2007 codec | NOT_STARTED |
| [49](49_common-iso-21450.md) | Qualify the ISO 21450 common-function edition independently | NOT_STARTED |
| [50](50_digital-blocks.md) | Implement legacy digital module and channel blocks by edition | NOT_STARTED |
| [51](51_multidrop-2003.md) | Implement historical IEEE 1451.3-2003 multidrop records | NOT_STARTED |
| [52](52_wireless-2007.md) | Implement IEEE 1451.5-2007 physical interface records | NOT_STARTED |
| [53](53_rfid-records.md) | Implement RFID sensor and actuator data by publication | NOT_STARTED |
| [54](54_record-projection.md) | Project records into read-only views with source provenance | COMPLETE [report](../reports/prompt_54.md) |
| [55](55_audit-editions.md) | Audit edition isolation and evidence for the available codecs | COMPLETE [report](../reports/prompt_55.md) |
| [56](56_consumer-packaging.md) | Verify distribution and selectable codec builds | COMPLETE [report](../reports/prompt_56.md) |
| [71](71_platformio-distribution.md) | Verify the shipped PlatformIO archive and consumer | NOT_STARTED |
| [57](57_embedded-examples.md) | Exercise bounded firmware consumers and measure resources | COMPLETE [report](../reports/prompt_57.md) |
| [58](58_editor-evidence.md) | Verify bridge interoperability using independent editors | NOT_STARTED |
| [59](59_editor-matrix.md) | Extend independent verification to every claimed template | NOT_STARTED |
| [60](60_port-snapshot.md) | Prepare immutable port snapshots for firmware owners | COMPLETE [report](../reports/prompt_60.md) |
| [61](61_ci-foundation.md) | Verify integrated offline and optional consumer jobs | NOT_STARTED |
| [78](78_bench-runner.md) | Build the campaign runner and read-only fixture firmware | BLOCKED [report](../reports/prompt_78.md) |
| [79](79_bench-maintenance.md) | Implement scratch maintenance and rehearse interruption recovery | NOT_STARTED |
| [80](80_audit-rehearsal.md) | Audit the integrated rehearsal and freeze the bench candidate | NOT_STARTED |
| [62](62_hil-class-two.md) | Qualify Class 2 reading on a separate memory line | NOT_STARTED |
| [63](63_hil-maintenance.md) | Qualify authorized maintenance on a test transducer | NOT_STARTED |
| [64](64_hil-class-one.md) | Qualify Class 1 switching and identity isolation | NOT_STARTED |
| [65](65_hil-multi-node.md) | Verify multi-node placement with an independent reader | NOT_STARTED |
| [66](66_audit-hardware.md) | Review reader evidence and firmware readiness | NOT_STARTED |
| [67](67_final-independent-audit.md) | Review the tested subset and outstanding evidence | PARTIAL [report](../reports/prompt_67.md) |

Rechecked [14](../reports/prompt_14.md) through [18](../reports/prompt_18.md)
at `f019370f` on 2026-12-26. [67](../reports/prompt_67.md) covered that
subset. On 2026-12-27 the [local review](../reports/prompt_67.md#calibration-and-consumers)
at `3ddef724` included both [Template 40 portions](../reports/prompt_19.md#template-handoffs),
all 50 published sensor rows and eleven host clients. The [independent
review](../reports/prompt_67.md#calibration-review-phase-c-2026-12-27)
at `dfa58b60` clarified failed capture and prefix results.
[Clean local acceptance](../reports/prompt_67.md#local-acceptance-phase-d-2026-12-27)
passed at `f169f391` for the tested subset. Remote CI remains deferred.
Release gates remain open.
Stage 19 passed clean local acceptance at `2abb59c3`. Its four handoffs
need a [joint report and register update](../reports/prompt_19.md#next-action)
that the wrapper cannot currently commit at closure.
Stage 20 passed clean local acceptance at `8a95a4a1` and has the
[same blocker](../reports/prompt_20.md#next-action). The [stage 67
retest](../reports/prompt_67.md#polynomial-and-table-audit) at
`b688e9b6` includes both verified portions of each calibration stage,
50 published sensor handoffs and twelve host clients. The [independent
reviews](../reports/prompt_67.md#polynomial-and-table-review-phase-c-2026-12-27)
at `4743ba45` confirmed the subset and corrected the mutation count.
[Clean local acceptance](../reports/prompt_67.md#polynomial-and-table-acceptance)
passed at `54a22d54` on 2026-12-27. That audit covered 32 subjects
and excluded 44. [Stage 21](../reports/prompt_21.md#phase-d-acceptance)
passed clean local acceptance at `6e87af23` on 2026-12-27. Its two
handoffs need the [same joint publication](../reports/prompt_21.md#next-action).
The [stage 67 audit](../reports/prompt_67.md#frequency-response-and-calibration-audit)
over `fd87b4fa` includes 33 subjects, 43 exclusions and 50 published
sensor handoffs. Fixed early point reads in the [stage 19 writer](../reports/prompt_19.md#writer-capacity-retest).
The [independent reviews](../reports/prompt_67.md#frequency-response-review-phase-c-2026-12-27)
at `a27eace8` confirmed the repair and identified a change log correction
for short Basic writes. The focused checks, 13 host clients and three
repacked distributions passed. [Clean local acceptance](../reports/prompt_67.md#frequency-response-and-table-acceptance)
passed at `4facb647` on 2026-12-27. The [accepted scope](https://github.com/janhavelka/TEDS/blob/af68baeebb2186e63418e4501d1addae03f9f2d4/docs/reports/prompt_67.md#accepted-scope)
retains the eight verified portions of 19–21 and 35. Remote CI remains
deferred and release gates stay open. Reopened 67 for the new
[host TDL evidence](../reports/prompt_23.md) on 2026-12-27.
The [stage 23 review](../reports/prompt_23.md#phase-c-independent-review)
at `80aca1ad` found two control name collisions. The repaired parser
passed [clean local acceptance](../reports/prompt_23.md#phase-d-acceptance)
at `0e509731` on 2026-12-27 for the two original user worksheets.
The [expanded local audit](../reports/prompt_67.md#host-tdl-and-the-tested-subset)
at `5021769e` covers 34 subjects, 42 exclusions and the same 50 sensor
handoffs. The host parser adds no compiled definition. The
[independent reviews](../reports/prompt_67.md#host-tdl-review-phase-c-2026-12-27)
and all four focused checks passed at `62642ecf`. Clarified which
imports the parser validates. [Clean local acceptance](../reports/prompt_67.md#host-tdl-acceptance)
passed at `74e442dc` on 2026-12-27. The [accepted scope](https://github.com/janhavelka/TEDS/blob/a0875f01c87b68ac8999672f44aca218ddac83bb/docs/reports/prompt_67.md#accepted-scope)
includes the two user worksheets and retains the eight verified portions
of 19–21 and 35. Remote CI is deferred to promptset end. Release gates
remain open. Reopened 67 on 2026-12-27 for the [isolated user body checks](../reports/prompt_24.md).
The [stage 24 reviews](../reports/prompt_24.md#phase-c-independent-review)
at `a5371d3c` confirmed the worksheet totals and corrected the guide's
ID framing instructions. [Clean local acceptance](../reports/prompt_24.md#phase-d-acceptance)
passed at `57b476d5` on 2026-12-27. Stage 24 retains both verified
portions and awaits [human review of the literal branch vectors](../reports/prompt_24.md#next-action).
The [stage 67 compiler review](../reports/prompt_67.md#compiled-user-bodies-and-the-tested-subset)
at `0c408cc6` on 2026-12-27 covers 35 subjects, including all ten
verified portions of the five blocked stages. It excludes 41 stages.
The [parallel reviews](../reports/prompt_67.md#compiler-review-phase-b-2026-12-27)
and four local checks passed. The 50 published sensor handoffs are
unchanged. The [integrated audit](../reports/prompt_67.md#integrated-compiler-audit-phase-c-2026-12-27)
at `98a2ad5f` on 2026-12-27 repeated all four checks and confirmed
both reviewers' findings. [Clean local acceptance](../reports/prompt_67.md#local-compiler-acceptance-phase-d-2026-12-27)
passed at `a11ccc3f` on 2026-12-27. The [accepted scope](https://github.com/janhavelka/TEDS/blob/a9e27a1ca5eb97adb6b0bb19b41ee3e9cab610e5/docs/reports/prompt_67.md#accepted-scope)
retains all ten verified portions and 50 published sensor handoffs.
Stage 24 still requires human review of its literal vectors.
[Stage 25](../reports/prompt_25.md) reproduced the worksheet at
`1c636cb3` and tested both definitions locally. [Independent review](../reports/prompt_25.md#phase-c-independent-review)
at `3d2ffbe9` verified both layouts, installed selection and rounding.
[Local acceptance](../reports/prompt_25.md#phase-d-acceptance) passed at
`d09e40fd` for 16 resistance and six divider branches in both directions.
On 2026-12-27 clean acceptance passed at `88ab51a89a24f0f89a9a076cd6c7e423b2401132`
with all 44 new handoffs and both implemented inventory entries.
Receipt `20261227-134610-acceptance-28520` passed 9/9 checks, including
43 native tests, 802 prompt checks and repository regressions.
[Clean acceptance](../reports/prompt_25.md#published-handoff-acceptance-2026-12-27)
passed at `fd04dc7e`. Two independent reviews of the
[validation change](../reports/prompt_25.md#report-validation) over
that commit checked the validator and regressions, then the report
digests and publication rules. Both passed. On a disposable copy the
three status changes alone failed validation. Updating the current
digest as [documented](../reports/index.md#template-group-reports)
passed both validators with 186 claims and 94 unchanged handoffs.
Changes to the resistance, divider and shared inputs invalidated 32,
12 and 44 claims respectively. `python -B tests/test_repository.py`
passed.

On 2026-12-27 the wrapper verified main and origin/main at
`3383c00a321b3656c0054660775d3533c9c39a78`. Clean acceptance
`20261227-175633-acceptance-65812` passed all nine checks on that
revision. Release CTest passed 43/43, including the shared caller,
both examples and both installed probes. The offline example,
4,158 local links, 802 prompt checks and repository regressions
passed. Both descriptor digests matched. The independent worksheet
reproduced 2,162 ordinary images, 46 retained variants and four
invalid images. All 48 placements and the host runner checks passed.
Two independent reviews of `3383c00a` and the closure diff found no
discrepancies. The source review matched all 184 physical endpoint
units. The consumer review confirmed rollback, omission at bit 74,
installed selection and both full report digests.
The 44 stage 25 handoffs retain producer revision `d09e40fd` and
the original fixture digest. The report body is unchanged.
Stage 67 reopened for the expanded sensor and consumer scope on 2026-12-27.
The [local audit](../reports/prompt_67.md#five-sensor-codecs-phase-b-2026-12-27)
at `1de8fbcd` covered 36 subjects, 40 exclusions, ten verified portions
of blocked stages and 94 published sensor handoffs. The four review
checks passed. Two concurrent reviews confirmed the worksheet and
consumer boundaries. Corrected stale guide and inventory counts and
retested 15 clients and three 93-member archives.
The [integrated review](../reports/prompt_67.md#five-sensor-audit-phase-c-2026-12-27)
at `698d856c` reproduced all four results and the same scope and
handoffs. Two fresh parallel reviews found no defect. Both adapter
suites passed 36/36. All three unpacked distributions matched phase b.
The [clean acceptance](../reports/prompt_67.md#five-sensor-acceptance-phase-d-2026-12-27)
at `93a91ffb` passed all nine checks including 43/43 Release tests.
Two independent reviews confirmed the local scope. All four minimum
checks passed again. The 94 published handoffs cover sensors 30, 31,
32, 33 and 39. That verdict covers the earlier subset.
Remote CI stays deferred to promptset end and release gates remain open.

[Stage 40](../reports/prompt_40.md) tested ordinary reads on the host.
The pinned driver fails to compile on the ESP targets. The
[stage 44 review](../reports/prompt_44.md#ordinary-reads-phase-c-2026-12-28)
at `d31fb7e3` found a fixture inconsistency. The corrected replay passed
on both simulated chips. Cancellation after two full reads preserved
the prior capture. [Clean acceptance](../reports/prompt_44.md#ordinary-reads-phase-d-acceptance-2026-12-28)
passed 9/9 at `d5ddf249`. Stage 44 covers the available host paths.
[Stage 56](../reports/prompt_56.md#ordinary-reader-phase-b-2026-12-28)
passed 15 native clients without the driver and 18 with the reader
options on edits over `722cb534`. The [phase c review](../reports/prompt_56.md#ordinary-reader-phase-c-2026-12-28)
repeated both runs at `0f19ff14` and corrected the 96-file inventory
and tested revision in the build evidence. [Clean acceptance](../reports/prompt_56.md#ordinary-reader-phase-d-acceptance-2026-12-28)
passed 9/9 at `0e0011a1`. Both native matrices passed again, including
the three installed provider refusals. Stage 71 owns SDK distribution.
The [stage 67 local review](../reports/prompt_67.md#ordinary-reader-audit-phase-b-2026-12-28)
at `a447f8a6` includes the host portion of 40 and refreshed 44 and 56.
All four checks passed for 37 subjects, 39 exclusions and 94 published
handoffs. Two parallel reviews identified stale reader guidance.
Repacked the three distributions with the corrections and tested the
installed example. The [phase c reviews](../reports/prompt_67.md#ordinary-reader-review-phase-c-2026-12-28)
at `fcdd0d3b` confirmed the same scope and four passing local checks.
Corrected the DS24B33 staging order, driver references and calibration
fixture coverage. Both native matrices and all three package checks
passed again. [Clean acceptance](../reports/prompt_67.md#ordinary-reader-acceptance-phase-d-2026-12-28)
passed 9/9 at `b0530197` including 43 Release tests. Two fresh parallel
reviews confirmed the same local scope. All four audit checks passed
again. The ESP reader builds remain blocked in the driver. Remote CI
stays deferred to promptset end. Release gates remain open.

On 2026-12-28 [stage 26 acceptance](../reports/prompt_26.md#phase-d-acceptance)
passed all nine checks on `ae0e172a`, including 46 native tests.
The [122 handoffs](../reports/prompt_26.md#template-handoffs) cover
ten transformer and 51 strain gauge combinations in both directions.
The wrapper verified main and origin/main at
`f5a9d6bcb7f2fcb5cd298737ecb270f2dad638e6` on 2026-12-28.
All eight publication paths and the saved inventory matched.
Native receipt `20261228-051309-native-48216` passed 8/8 on edits over
`ae0e172a`. Clean acceptance `20261228-051439-acceptance-55156` passed
9/9 on `f5a9d6bc` with the updated manifest, register and [report
digests](../reports/index.md#template-group-reports). This included
46 Release tests, both examples, installed consumers, the offline
example, 4,482 local links, 802 prompt checks and repository regressions.
Two independent reviews confirmed the source and fixture coverage,
all 122 handoffs and both report versions. The 94 earlier handoffs
are unchanged. Reproduced 105 images and 920 truncation limits.
The regenerated caller inputs matched the acceptance build byte for
byte. Both descriptor digests and the host runner checks passed.
Stage 26 is complete for local logical records. Stage 67 remains open.
Remote CI is deferred to promptset end. Target builds, editor exchange,
hardware and release qualification remain open.

On 2026-12-28 the [stage 67 local review](../reports/prompt_67.md#seven-sensor-audit-phase-b-2026-12-28)
at `9d35b62d` included 38 subjects, 38 exclusions and 216 handoffs.
All four checks passed. The [parallel reviews](../reports/prompt_67.md#seven-sensor-review-phase-b-2026-12-28)
confirmed the new field boundaries and found incomplete example
instructions and stale counts. With the corrections, all three local
archives passed with 105 files each. The native matrices passed 17
clients without a driver and 20 with the provider. Phase c review and
clean acceptance remain pending. Remote CI is deferred to promptset end.

On 2026-12-28 both [stage 67 reviews](../reports/prompt_67.md#seven-sensor-review-phase-c-2026-12-28)
and all four local checks passed at `1baac408`. The 216 handoffs
matched phase b. Clarified which register claims have coverage entries.
Phase d needs clean acceptance of the synchronized checkpoint.
Remote CI remains deferred to promptset end.

On 2026-12-28 [stage 67 acceptance](../reports/prompt_67.md#seven-sensor-acceptance-phase-d-2026-12-28)
passed 9/9 at `6d432839`, including 46 Release tests. The local review
covers 38 subjects and 216 published sensor handoffs. Both independent
reviews and all four checks passed. The 38 excluded stages and the
unfinished portions of six subjects remain open. Remote CI is deferred
to promptset end. No release or downstream approval follows.

On 2026-12-29 [stage 27 acceptance](../reports/prompt_27.md#phase-d-acceptance)
passed all nine checks on `3418b346`, including 50 native tests.
The [102 handoffs](../reports/prompt_27.md#template-handoffs) cover
18 thermocouple choices, 32 RTD combinations and one thermistor
layout in both directions. The wrapper verified main and origin/main
at `c243d55b9286eca9f86176f7b8f4554ae2359af6` on 2026-12-29.
The commit matched all eight requested paths and the saved inventory.

Native receipt `20261229-012244-native-45588` passed 8/8 on edits over
`3418b346`. Clean acceptance `20261229-012405-acceptance-4264` passed
9/9 on `c243d55b` with the published manifest, register and [report
digests](../reports/index.md#template-group-reports). All 50 Release
tests passed, including the temperature caller, three sensor examples
and installed clients. The offline example, Git whitespace, prompt
selection, 4,778 local links, 822 prompt checks and repository
regressions passed.

Two fresh independent reviews confirmed the base edition, fixture
coverage, caller, 102 directions and both report versions. All 216
earlier handoffs and their claims are unchanged. Reproduced 72 images,
three chains and 2058 shorter limits. The generated caller input
matched the acceptance build byte for byte. All three definition
digests and the host runner checks passed.

Stage 27 is complete for local IEEE 1451.4-2004 logical records.
Stage 67 remains open for the expanded scope. Remote CI is deferred
to promptset end. Target builds, editor exchange, hardware and release
qualification remain open.

On 2026-12-29 [stage 78](../reports/prompt_78.md) began with the offline
plan, fixture checks and ordinary reads on the provider's fake bus over
`2f3709d2`. Working changes over `c5cd7de9` added bounded replay of cases
62 and 64, private case receipts and Template 33 decode comparison for
62. All eight focused tests passed. Changes over `6fc618de` added fresh
prompts per fake observation and a run summary. Nine focused checks passed.
Over `c4ec789e` four fixed observation builds passed host tests. The
ESP-IDF component and probe compiled, but the reviewed driver still
fails at Transport.cpp:566. Changes over `42c0275d` added standalone
frame import and exact preservation in private receipts. All 18 focused
checks passed. Over `ccd367f5`, whole-run verification passed 31 attended
tests and the 18 focused checks. Over `8d7e2346`, all 18 passed with
independent sensors on one simulated line. Over `d740438f`, the runner
checks a fixed host build per selected case and chip profile. All 38
attended tests and 18 focused checks passed. Over `ca9869c`, bounded
helper output, interrupted cleanup and decoder response validation
passed 18 focused checks, 11 CLI and helper tests, 22 replay and 39
attended tests. Over `66c644c`, eight simulated failures through the
fixed observers and runner plus bridge reference checks passed 18 focused
checks, 11 CLI and helper tests, 24 replay, 3 route and 43 attended tests.
Over `618e7815`, attended selection of either independent sensor and
reader alias checks passed 18 focused checks, 12 CLI and helper tests,
24 replay, 4 route and 49 attended tests. Separate verification passed
on 32 CLI runs. Further delivery needs a compatible stage 40 driver,
board owners and the stage 37 and 68 multi-node path with an independent
node-list image and driver-multi results. Resume b on changed inputs.
Live access is disabled. Remote CI is deferred to promptset end.

On 2026-12-29 the [stage 67 local audit](../reports/prompt_67.md#temperature-and-bench-audit-phase-b-2026-12-29)
at `526a76bc` covered 40 subjects, 39 exclusions and 318 sensor handoffs.
All four checks passed. The [parallel reviews](../reports/prompt_67.md#temperature-and-bench-review)
confirmed the temperature fields and simulated bench limits. Corrected
the public counts and two example links. All three local archives passed
with 124 members each. The native matrices passed 20 clients without
a driver and 23 with one. Stage 78 remains blocked.

The [stage 67 phase c checks](../reports/prompt_67.md#temperature-and-bench-checks-phase-c-2026-12-29)
at `bcfa6244` on 2026-12-29 reproduced that scope, all four local
checks and all 18 simulated bench checks. Two independent reviews
confirmed the tested subset. Corrected the build guide's source count
and test coverage.

[Stage 67 local acceptance](../reports/prompt_67.md#temperature-and-bench-acceptance-phase-d-2026-12-29)
passed at `0887fec2` on 2026-12-29. The wrapper passed 9/9 checks,
including 52 native tests. Two fresh parallel reviews confirmed the
40 subjects, 39 exclusions and 318 handoffs. The audit covers the
tested subset. Stage 78 remains simulation-only. Remote CI remains
deferred to promptset end. No release, hardware or downstream approval.

The [stage 28 body checks](../reports/prompt_28.md) reopened the local
audit on 2026-12-29. The earlier acceptance excludes these changes.
[Typed calls](../reports/prompt_28.md#typed-records) cover the fixed
cases. No member qualifies for handoff while D067 remains open.

Two parallel [stage 28 reviews](../reports/prompt_28.md#phase-c-independent-review)
covered `a9b85f14..9a9e21c2` on 2026-12-29. The fixed layouts passed
in both directions. Verified 23 native clients without the driver and
26 with it. Corrected and tested the acceleration example instructions.

[Stage 28 local acceptance](../reports/prompt_28.md#phase-d-acceptance)
passed 9/9 checks and 56/56 native tests at `23b92265` on 2026-12-29.
The six fixed layouts retain their passing results. All three IDs
need an authoritative passive flag ruling and independent semantic
fixtures. Attached identities on 26 and 43 also need a ruling under
D067. No member handoff. Stage 67 remains open and remote CI is
deferred to promptset end.

On 2026-12-29 the [stage 67 audit](../reports/prompt_67.md#acceleration-and-force-audit-phase-b-2026-12-29)
at `5ec269b4` included the verified portion of 28. All four local
checks passed. Two parallel reviews confirmed the six fixed layouts
and the stops at 78 and 89. The proposed scope has 41 subjects,
38 exclusions and 318 unchanged handoffs. Repacked and retested the
updated guide and change log.

The [phase c review](../reports/prompt_67.md#acceleration-and-force-review-phase-c)
at `e4f54801` reproduced the scope, decoder stops and all four local
checks. Both independent reviews found no regression. The three
archives matched the committed package inputs.

On 2026-12-29 [stage 67 acceptance](../reports/prompt_67.md#acceleration-and-force-acceptance-phase-d-2026-12-29)
passed at `e270d7a1`. The local audit covers 41 subjects including
13 verified portions of eight blocked reports. It excludes 38 subjects.
The 318 handoffs cover 159 paired branches of 30–39. The six fixed
layouts from 28 passed both directions without qualifying a new ID.
Stages 40 and 78 remain blocked. Remote CI is deferred to promptset
end. Release and physical gates remain open.

The [microphone body checks](../reports/prompt_29.md) reopened the local
audit on 2026-12-29. The acceptance at `e270d7a1` excludes this work.
[Typed records](../reports/prompt_29.md#typed-records) passed focused
checks for six fixed layouts over `39ee2329`. The [phase c review](../reports/prompt_29.md#phase-c-independent-review)
at `b800b2e7` confirmed those layouts and the stop positions for all
25 disputed layouts.
The [clean run](../reports/prompt_29.md#phase-d-acceptance-at-e27c18cc)
at `e27c18cc` passed 9/9 before the [generator dependency repair](../reports/prompt_29.md#phase-d-evidence-repair).
On 2026-12-29 [acceptance after repair](../reports/prompt_29.md#phase-d-acceptance)
passed 9/9 at `4bdfaedd`. The [paired handoffs](../reports/prompt_29.md#template-handoffs)
cover only the fixed capacitive microphone on 29. Stage 29 stays PARTIAL
with 27 and 28 awaiting D067 rulings and independent semantic fixtures.
Remote CI remains deferred to promptset end.

On 2026-12-29 the [stage 67 microphone audit](../reports/prompt_67.md#microphone-audit-phase-b-2026-12-29)
at `96b3a835` passed the four local checks. The proposed scope has
42 subjects, 37 exclusions and 320 handoffs for 160 paired branches
of Templates 29–39. Only the capacitive pair joined. The 25 disputed
layouts on 27 and 28 remain open. Two parallel reviews confirmed the
boundaries and identified stale example counts. Phase c and clean
acceptance remain pending. Remote CI is deferred to promptset end.
Release and hardware gates remain open.

On 2026-12-29 the [phase c review](../reports/prompt_67.md#microphone-checks-phase-c-2026-12-29)
at `8372fd17` reproduced the four local checks and all 320 proposed
handoffs. Two independent reviews confirmed the six fixed layouts and
98 disputed examples. Corrected the [catalogue](../teds-standards-catalog.md)
to distinguish paired handoffs from fixed layouts. Stage 67 awaits
clean phase d acceptance. Stages 40 and 78 remain blocked. Remote CI
is deferred to promptset end. Release and hardware gates remain open.

On 2026-12-29 [stage 67 acceptance](../reports/prompt_67.md#microphone-acceptance-phase-d-2026-12-29)
passed 9/9 at `c727f5fc`, including 60 Release tests. The local audit
covers 42 subjects and excludes 37. Two independent reviews and all
four required checks passed. The 320 handoffs cover 160 paired branches
on Templates 29–39. Only capacitive 29 joins from partial stage 29.
The 25 disputed layouts on 27 and 28 remain open. Stages 40 and 78
remain blocked. Remote CI is deferred to promptset end. No release,
physical qualification or product approval follows.

On 2026-12-29 [stage 31](../reports/prompt_31.md) tested pinned
extensions, explicit user association and opaque stops over `b55c4ab5`.
The [independent review](../reports/prompt_31.md#phase-c-independent-review)
over `6324f2b6` fixed a fallback to ordinary Basic in user slices and
restored the runtime admission tests. Focused checks passed.
[Local acceptance](../reports/prompt_31.md#phase-d-acceptance) passed
at `31c21dce` with 61 native tests and 20 exact file exports.
The [local audit](../reports/prompt_67.md) reopened for the expanded
scope. Production extensions remain blocked. Remote CI is deferred
to promptset end.

On 2026-12-29 [stage 67 phase b](../reports/prompt_67.md#extension-audit-phase-b-2026-12-29)
at `05837737` covered 43 subjects and 36 exclusions. All four local
checks passed. The internal extension tests add no production
definitions or template handoffs. The 320 rows remain unchanged.
Independent review of the integrated update and clean acceptance
are pending. Remote CI is deferred to promptset end.

On 2026-12-29 [stage 67 phase c](../reports/prompt_67.md#extension-checks-phase-c-2026-12-29)
at `1218808f` passed all four local checks. Two parallel reviews
confirmed the synthetic extension scope and public inspection stops.
The 43 subjects, 36 exclusions and 320 handoffs matched phase b.
Clean phase d acceptance remains pending. Remote CI is deferred
to promptset end. Hardware and release gates remain open.

On 2026-12-29 [stage 67 acceptance](../reports/prompt_67.md#extension-acceptance-phase-d-2026-12-29)
passed 9/9 at `b08a8c43`, including 61 Release tests. Both independent
reviews and all four local checks passed. The audit covers 43 subjects
and excludes 36. The 320 handoffs cover 160 paired branches of
Templates 29–39. Stage 31 adds synthetic extensions only. Stages 40
and 78 remain blocked. Remote CI is deferred to promptset end.
Release, hardware and product gates remain open.

On 2026-12-29 [stage 32](../reports/prompt_32.md) added exact sizing
and ordinary page output. Rechecked the delivery over `22229b15`, including
all 16 sensor budgets and 32 labelled row regressions. Reopened the local audit
for the expanded scope. Both [independent reviews](../reports/prompt_32.md#phase-c-independent-review-2026-12-29)
at `0b4917a0` found no blocking issue. The sizing fixtures, 683-bit
chain, 32-bit and sanitizer callers and 408 adapter comparisons passed.
[Clean acceptance](../reports/prompt_32.md#phase-d-acceptance) passed
9/9 on `2ff01216` on 2026-12-29, including 62 Release tests. The local
audit remains open. Remote CI is deferred to promptset end.

On 2026-12-29 [stage 67 phase b](../reports/prompt_67.md#record-sizing-audit-phase-b-2026-12-29)
at `3683c61d` passed the four local checks. The review includes 44
subjects and excludes 35. Stage 32 reuses eight of the 320 handoffs.
Both reviewers confirmed the sizing evidence. Stage 33 needs independent
edit expectations. Integrated review and clean acceptance remain pending.
Keep 40 and 78 blocked and release gates open. Remote CI is deferred
to promptset end.

On 2026-12-29 [stage 67 phase c](../reports/prompt_67.md#record-sizing-audit-phase-c-2026-12-29)
at `257817de` passed the four local checks. Two independent reviews
found one citation error. Corrected the sizing notes and stage 32
report and rechecked the four affected claims. The 44 subjects,
35 exclusions and 320 handoffs remain unchanged. Phase d needs clean
acceptance on the corrected commit. Remote CI is deferred to promptset
end. Keep stages 40 and 78 blocked and release gates open.

On 2026-12-30 [stage 67 acceptance](../reports/prompt_67.md#record-sizing-acceptance-phase-d-2026-12-30)
confirmed 9/9 clean checks at `902b3100`, including 62 Release tests.
Both independent reviews and the four local checks passed. The audit
covers 44 subjects and excludes 35. The 320 handoffs cover 160 paired
branches of Templates 29–39. Stages 40 and 78 remain blocked. Remote
CI is deferred to promptset end. Release, hardware and product gates
remain open.

On 2026-12-30 [stage 33](../reports/prompt_33.md) checked single-field
bridge edits and exact opaque export over `c75848ce`. All seven pairs
and six probes passed. Reopened [67](../reports/prompt_67.md) for the
expanded scope. Remote CI is deferred to promptset end.

The [phase c review](../reports/prompt_33.md#phase-c-independent-review-2026-12-30)
on 2026-12-30 at `5d084c26` found an incorrect unit ID in edit results.
The repair passed focused GCC and Clang checks and independent recheck.
On 2026-12-30 [stage 33 acceptance](../reports/prompt_33.md#phase-d-acceptance)
passed all nine clean checks at `46ab25cb`, including 63 Release tests.
All six bridge handoffs, seven edit pairs and six probes matched.
Stage 67 remains open. Remote CI is deferred to promptset end.

On 2026-12-30 [stage 67 phase b](../reports/prompt_67.md#record-edit-audit-phase-b-2026-12-30)
at `450e5f36` added stage 33 to the local review. All four checks
passed. The 45 subjects reuse 320 handoffs and exclude 34 stages.
Fixed a Clang diagnostic in the [stage 78 host test](../reports/prompt_78.md#fixed-profiles-under-clang)
and refreshed its local digest. Keep 40 and 78 blocked on the ESP
provider failure. Integrated review and clean acceptance remain pending.
Remote CI is deferred to promptset end. Release gates remain open.

On 2026-12-30 [stage 67 phase c](../reports/prompt_67.md#record-edit-audit-phase-c-2026-12-30)
at `b697a43e` passed all four local checks. Two independent reviews
confirmed the edit limits and fixed observer profiles. The 45 subjects,
34 exclusions and 320 handoffs are unchanged. After a repository test
timeout, a fresh pair repeated the review. The [checker repair](../reports/prompt_67.md#record-edit-review-phase-c)
and stage 4 path regression passed locally. Stage 67 awaits clean
acceptance on the committed repair. Keep 40 and 78 blocked and release
gates open. Remote CI is deferred to promptset end.

On 2026-12-30 [stage 67 acceptance](../reports/prompt_67.md#record-edit-acceptance-phase-d-2026-12-30)
passed at `f823d4f4`. Two independent reviews and all four local checks
confirmed the [tested subset](../reports/prompt_67.md#accepted-record-edit-scope)
of 45 subjects, 34 exclusions and 320 handoffs. This includes offline
single-field edits for three full-bridge precisions. Repeat the audit
on changed evidence. Keep 40 and 78 blocked and 61 and 71 open for
deferred remote CI. Exchange, physical and release gates remain open.

On 2026-12-30 [stage 44 phase b](../reports/prompt_44.md#register-replay-phase-b-2026-12-30)
over `ceca4386` checked five subjects and six verified portions. The
offline register image and both ordinary profiles agreed at 64, 73 and
74 bits. The replay now checks prior views after rejected file mappings.
Both minimum checks passed locally. Independent review of the committed
changes and clean acceptance remain pending. Keep 67 open. Remote CI is
deferred until promptset end.

On 2026-12-30 [stage 44 phase c](../reports/prompt_44.md#register-replay-phase-c-2026-12-30)
at `7c4f9b5d` passed both local checks. Two independent reviewers found
no defect. The isolated inspector passed 40 additional commands across
the two offline observations and synthetic page layouts. Clean acceptance
remains pending. Keep 67 open and remote CI deferred until promptset end.

On 2026-12-30 [stage 44 acceptance](../reports/prompt_44.md#register-replay-acceptance-phase-d-2026-12-30)
passed at `3c34fdf5` with 9/9 checks and 64 Release tests. Two independent
reviews and both local audit checks confirmed five subjects and six
verified portions. Eight exclusions remain. Stage 40 is still blocked
on ESP builds. Keep 67 open and remote CI deferred until promptset end.

On 2026-12-30 [stage 67 phase b](../reports/prompt_67.md#saved-register-audit-phase-b-2026-12-30)
at `85591bd9` added the saved register mapper to the local verdict.
Two parallel reviews and all four local checks covered 46 subjects,
33 exclusions and 320 template handoffs. Three archive checks included
the working guide changes. Review the committed changes before clean
acceptance. Keep 40 and 78 blocked on ESP builds. Remote CI is deferred
to promptset end. Physical, editor and release gates remain open.

On 2026-12-30 [stage 67 phase c](../reports/prompt_67.md#saved-register-audit-phase-c-2026-12-30)
at `3002ef22` repeated all four local checks and both independent
reviews. The source citation fix changed one evidence digest. Scope
remains 46 subjects, 33 exclusions and 320 handoffs. Keep 67 partial
pending clean acceptance of the committed changes. Remote CI remains
deferred to promptset end.

On 2026-12-30 [stage 67 acceptance](../reports/prompt_67.md#saved-register-acceptance-phase-d-2026-12-30)
at `9c333043` passed all nine clean checks, 64 Release tests and four
local audit checks. The audit covered 46 subjects, 33 exclusions and
320 handoffs. The saved register result is offline only.
Keep 40 and 78 blocked on ESP builds. Remote CI remains deferred to
promptset end. Physical, editor and release gates remain open.

On 2026-12-30 the [stage 44 draft replay](../reports/prompt_44.md#draft-file-replay-phase-b-2026-12-30)
at `86eb037b` matched all 70 saved inputs and 12 register refusals.
Both reviewers found the missing historical selector in the CLI.
Keep phase b open for that finding and the remaining storage checks.
Remote CI is deferred until promptset end.

On 2026-12-30 the [stage 44 draft CLI](../reports/prompt_44.md#draft-cli-phase-b-2026-12-30)
passed five focused tests on working changes over `66bdcce5` after
fixing numeric JSON output. Two independent reviews and the isolated
build found no further issue. Phase b still needs the storage failure
checks. Remote CI remains deferred until promptset end.

On 2026-12-30 the [stage 44 integrated replay](../reports/prompt_44.md#integrated-storage-replay-phase-b-2026-12-30)
passed both local checks at `121f0397`. Two concurrent reviewers checked
the source evidence and the integrated callers. Six reports and seven
portions qualify for phase c. Seven subjects remain excluded. Stage 40
is still blocked on ESP builds. Remote CI is deferred until promptset end.

On 2026-12-30 the [stage 44 review](../reports/prompt_44.md#integrated-storage-review-phase-c-2026-12-30)
passed both local checks at `edeead00`. Two independent reviewers found
no material defect. Phase d needs clean acceptance. Stage 40 remains
blocked on ESP builds. Remote CI is deferred until promptset end.

On 2026-12-30 the [stage 44 acceptance](../reports/prompt_44.md#storage-acceptance-phase-d-2026-12-30)
passed 9/9 wrapper checks and both focused checks at `0c123669`.
Two independent reviews confirmed the host scope across six reports
and seven verified portions. Seven subjects remain excluded. Stage 40
still needs ESP qualification. Remote CI is deferred until promptset end.

On 2026-12-31 the [stage 67 local review](../reports/prompt_67.md#draft-basic-audit-phase-b-2026-12-31)
passed all four focused checks at `ff3cacda`. The 47 subjects now
include explicit draft 0.9 raw Basic. The CLI reads logical files only
on that path. Two independent reviews found documentation gaps.
Phase c must review the revised guides and evidence. Remote CI remains
deferred to promptset end. Hardware and release gates remain open.

On 2026-12-31 the [stage 67 independent review](../reports/prompt_67.md#draft-basic-audit-phase-c-2026-12-31)
passed all four local checks at `9ff004a4`. Two concurrent reviewers
confirmed the revised guides and the limits of draft 0.9 Basic.
The 47 subjects, 320 template rows and 32 exclusions matched phase b.
Phase d needs clean acceptance. Remote CI is deferred to promptset
end. Hardware and release gates remain open.

On 2026-12-31 [stage 67 acceptance](../reports/prompt_67.md#draft-basic-acceptance-phase-d-2026-12-31)
passed 9/9 clean checks and all four local audit checks at `42188468`.
Two independent reviews confirmed 47 subjects, 320 template rows and
32 exclusions. The audit covers explicit draft 0.9 raw Basic. Stage 40
still lacks ESP qualification. Remote CI remains deferred to promptset
end. Hardware and release gates remain open.

On 2026-12-31 [stage 37](../reports/prompt_37.md) checked offline assembly
over `7f1cc97a`. Both list layouts and the separate profile passed focused
GCC, i686 and sanitizer tests. Reopened 44, 60 and 67 for storage review,
port snapshot integration and local subset review. At `039c7a66` both
[independent reviews](../reports/prompt_37.md#phase-c-independent-review-2026-12-31)
identified missing generation tests for the list and skipped nodes.
The added regressions passed the same focused builds. Stage 37 passed
[clean local acceptance](../reports/prompt_37.md#phase-d-acceptance-2026-12-31)
at `93ae5cf0` with 67 native tests. Stages 44, 60 and 67 remain open.
Remote CI remains deferred.

On 2026-12-31 the [stage 44 node replay](../reports/prompt_44.md#node-replay-phase-b-2026-12-31)
passed both focused checks over `d0bcf967`. Both lists yielded the expected
1198 bits. The 496-bit subset also matched. The expanded storage test compares
the worked prefix across sources and checks loss of the last page after
planning. The [phase c review](../reports/prompt_44.md#node-review-phase-c-2026-12-31)
at `2a8bedb9` found that a previous plan could mask missing spans.
Each limit now needs fresh spans. All twelve truncations left every
count zero and the output unchanged. Both focused checks passed and
fresh reviewers verified the repairs.

On 2026-12-31 [stage 44 acceptance](../reports/prompt_44.md#node-acceptance-phase-d-2026-12-31)
passed 9/9 clean checks including 67 native tests at `a6a94ce2`.
Both audit checks and two independent reviews passed for seven
subjects and eight verified portions. Six subjects remain excluded.
Stage 40 still lacks ESP qualification. Stages 60 and 67 remain open.
Remote CI is deferred until promptset end.

On 2026-12-31 [stage 60 phase b](../reports/prompt_60.md#offline-nodes-and-bridge-import-phase-b-2026-12-31)
passed eight focused tests in each of three host builds on edits over
`c3521c47`. Both 1198-bit node sets, ordinary Basic and three Template 33
decode rows passed. Two read-only reviews passed.

On 2026-12-31 [stage 60 phase c](../reports/prompt_60.md#offline-snapshot-verification-phase-c-2026-12-31)
verified the synchronized change at `81ace930` and the phase b native
receipt (67/67 tests). Two fresh independent reviews and all eight
focused tests in each of three host builds passed without source repairs.
Clean acceptance was pending at that checkpoint.

On 2026-12-31 [stage 60 acceptance](../reports/prompt_60.md#offline-snapshot-acceptance-phase-d-2026-12-31)
passed 9/9 clean checks at `6bd4548d`, including 67 Release tests.
Both independent reviews, the 32-bit and sanitizer runs and the
packaged examples passed. The host scope covers offline node sets,
ordinary identity, optional Template 33 and copied remote display facts.
Stage 67 remains open. Product and release gates remain unmet.
Remote CI is deferred until promptset end.

On 2026-12-31 [stage 67 phase b](../reports/prompt_67.md#offline-node-audit-phase-b-2026-12-31)
checked 48 subjects and 320 template handoffs over `10b30099`.
All four local checks passed. Two concurrent reviews found one stale
case 65 diagnostic. The plan and preflight now identify the missing
adapter, driver evidence and bench integration. Case 65 stays disabled.
Review the committed changes in phase c before clean acceptance.
Remote CI remains deferred until promptset end.

On 2026-12-31 [stage 67 phase c](../reports/prompt_67.md#offline-node-audit-phase-c-2026-12-31)
verified the nine-file change at `9e573003`. Both independent reviews
confirmed the offline limits. All four local checks and 295 port
lengths passed. The proposed scope matched phase b. Case 65 stays
disabled. Phase d needs clean acceptance on the synchronized commit.
Remote CI remains deferred until promptset end.

On 2026-12-31 [stage 67 acceptance](../reports/prompt_67.md#offline-node-acceptance-phase-d-2026-12-31)
completed the local review at `3a610519`. Clean acceptance passed 9/9
including 67 native tests. Both fresh reviews and all four local checks
confirmed the scope of 48 subjects, 31 exclusions and 320 template rows.
Stages 40 and 78 remain blocked. Case 65 stays disabled. Remote CI
including 71 and 61 remains deferred to promptset end. Release gates
remain open.

On 2027-01-01 [stage 38](../reports/prompt_38.md) paired raw Basic,
prefix and ordinary page operations on the working changes over
`46dede15`. Both origins passed under both tags without template code.
Reopened [44](../reports/prompt_44.md) and [67](../reports/prompt_67.md)
for this additional subject. Two independent phase c reviews covered
`e39af926`. Corrected the stage 1 refusal example and projection comment,
strengthened register refusal checks and reran the affected suites.
On 2027-01-02 clean acceptance passed on synchronized `73436593` (9/9
checks, 67/67 native tests). Two fresh independent reviews confirmed
the raw scope. The corrected client, raw suites, replay and ISO refusal
probes passed. Remote CI is deferred to promptset end.

On 2027-01-02 [stage 44 phase b](../reports/prompt_44.md#paired-storage-replay-phase-b-2027-01-02)
passed both focused checks over `ef9c77c1`. Replayed both origins and
the worked prefix on both geometries. Independent review caught a gap
in the new export checks. Four fault probes and a fresh review pair
confirmed the repair. Keep 44 PARTIAL for committed review and clean
acceptance. Stage 67 stays open. Remote CI remains deferred.

On 2027-01-02 [stage 44 phase c](../reports/prompt_44.md#paired-storage-review-phase-c-2027-01-02)
passed both focused checks at `820a09fc`. Two independent reviews found
no defect. Both rebuilt routes rejected the damaged logical images and
preserved the raw exports. All four fault probes detected the injected
errors. Keep 44 PARTIAL for clean phase d acceptance. Remote CI is deferred.

On 2027-01-02 [stage 44 acceptance](../reports/prompt_44.md#paired-storage-acceptance-phase-d-2027-01-02)
passed 9/9 local checks including 67 native tests at `8a411681`.
Both concurrent reviews cleared the eight delivered subjects. Fresh
provider, reader, region, i686 and sanitizer builds passed. Stage 40
remains host-only. Stage 67 stays open for local review. Remote CI
is deferred until promptset end.

On 2027-01-02 [stage 67 phase b](../reports/prompt_67.md#scope-after-stage-38)
passed the four local checks over `7f0da21e`. Reviewed 49 subjects,
13 verified portions of blocked stages and 320 template rows. Two
concurrent reviews confirmed the raw ISO limits and identified a
broken packaged link. All three archives passed after the repair.
Keep 67 PARTIAL for committed review and clean acceptance. Remote CI
including 71 and 61 is deferred until promptset end.

On 2027-01-02 two parallel [stage 67 reviews](../reports/prompt_67.md#paired-projection-review)
at `ec9a2c53` distinguished opaque ISO binding from unsupported
projection prefix inspection. Corrected the report. The four focused
checks passed using the phase b binaries and direct GCC retests.
Keep 67 PARTIAL pending clean acceptance. Remote CI remains deferred.

## External inputs

Record the operator's current access to the exact edition or setup, right to
use it, separate redistribution right and independent fixture availability.
Use YES, NO or UNKNOWN. A dash means fixtures have their own row or do not
apply. Replace the reference with the permitted locator for confirmed inputs.
For onewire-driver give the full reviewed OneWireEEPROM commit ID. Other
driver capabilities record the same commit in their Reference cells.
For `onewire-tag` give `refs/tags/TAG SHA` after independently resolving
the release tag to that commit. For [restricted review results](../reports/index.md#passing-results)
list permitted `urn:sha256:DIGEST` references separated by spaces in the
applicable row. Keep private material outside Git.
On 2026-12-26 the owner authorized unattended reading and downloads for
this project. The scheduled runner's sandbox opened the private review
copies listed below. Use them for internal review under the applicable
terms. Keep the texts private and publish only permitted locators and
original notes. The [standards audit](../audit-2026-12-16-standards.md)
and access to a text do not establish independent fixtures. Recheck
availability on the executing machine before use. The [Basic identity review](../reports/prompt_67.md#basic-identity-review-phase-d-2026-12-26),
[independent scalar review](../reports/prompt_67.md#scalar-field-review-phase-d-2026-12-26)
and [selector framing review](../reports/prompt_67.md#selector-framing-review-phase-d-2026-12-26)
rechecked access to all 11 listed IEEE and ISO base editions on 2026-12-26.
On 2026-12-27 [stage 67](../reports/prompt_67.md#calibration-and-consumers)
verified access again for all 11 and the three available companion
publications at `f169f391` in the
[final review](../reports/prompt_67.md#final-calibration-review-phase-d-2026-12-27).
Reopened all 14 for the [polynomial and table audit](../reports/prompt_67.md#array-and-field-reproduction)
at `b688e9b6` and the [independent review](../reports/prompt_67.md#polynomial-and-table-review-phase-c-2026-12-27)
at `4743ba45`. The [phase d review](../reports/prompt_67.md#polynomial-and-table-review-phase-d-2026-12-27)
rechecked all 14 at `54a22d54` on 2026-12-27 under the same internal
review permission. Rechecked all 14 for the [frequency response audit](../reports/prompt_67.md#field-and-array-checks)
at `fd87b4fa` and the [independent review](../reports/prompt_67.md#frequency-response-review-phase-c-2026-12-27)
at `a27eace8` on 2026-12-27. The [package retest](../reports/prompt_67.md#repacked-change-log)
used PlatformIO 6.1.19 and ESP-IDF 6.1.1 with the change log edits
over `a27eace8`. Target links retain their earlier scope. The
[phase d review](../reports/prompt_67.md#frequency-response-review-phase-d-2026-12-27)
reopened all 14 publications at `4facb647` on 2026-12-27 under the
same internal review permission. On 2026-12-27 the
[host TDL audit](../reports/prompt_67.md#host-definitions-and-opaque-user-nodes)
at `5021769e` rechecked all 14 editions, including IEEE 1451.4-2004
Clause 7 and A.5, and reproduced both stage 23 worksheets. The
[package retest](../reports/prompt_67.md#local-consumer-and-archive-checks)
used PlatformIO 6.1.19 and ESP-IDF 6.1.1 with the documentation edits.
The [phase c retest](../reports/prompt_67.md#host-tdl-review-phase-c-2026-12-27)
at `62642ecf` on 2026-12-27 reopened all 14 editions for internal
review, verified IEEE 1451.4-2004 Clause 7 and A.5 and reproduced both
TDL worksheets and all three package inventories. On 2026-12-27 the
[phase d review](../reports/prompt_67.md#host-tdl-review-phase-d-2026-12-27)
at `74e442dc` verified internal access again to all 14 base editions,
including IEEE 1451.4-2004 Table 4, Clause 7 and A.5. Both stage 23
worksheet digests and rejection locations matched. On 2026-12-27 the
[isolated branch audit](../reports/prompt_67.md#isolated-branch-checks)
at `0c408cc6` reopened all 14 for internal review. Rechecked IEEE
1451.4-2004 Table 4, 6.5.1–2, Clause 7 and A.5 and reproduced all
three TDL worksheets. The [local package trials](../reports/prompt_67.md#package-trials-with-the-example-guide)
used PlatformIO 6.1.19 and ESP-IDF 6.1.1 with the guide and change log
edits. The [phase c review](../reports/prompt_67.md#compiler-review-phase-c-2026-12-27)
at `98a2ad5f` on 2026-12-27 verified internal access again to all
14 editions, including the same 2004 locators. The three worksheets
and package inventories matched phase b. The [phase d review](../reports/prompt_67.md#compiler-review-phase-d-2026-12-27)
at `a11ccc3f` on 2026-12-27 reconfirmed internal access to all 14
base editions and checked IEEE 1451.4-2004 Table 4, 6.5.1–2, Clause 7
and A.5. All three TDL worksheets and the three package inventories
matched phase c. Target links retain their prior scope.
On 2026-12-27 at `1de8fbcd` the [five sensor review](../reports/prompt_67.md#resistance-and-divider-evidence)
reopened all 14 for internal use. Rechecked IEEE 1451.4-2004 Tables
A.9, A.17, A.22, B.6, B.19 and the A.5 listings for 32 and 39.
Reproduced the stage 25 worksheet and retained earlier fixture scopes.
The [local archive checks](../reports/prompt_67.md#five-sensor-package-trials)
used PlatformIO 6.1.19 and ESP-IDF 6.1.1 without a new target build.
The [phase c review](../reports/prompt_67.md#five-sensor-review-phase-c-2026-12-27)
at `698d856c` on 2026-12-27 reconfirmed internal access to the same
14 base editions, all 184 endpoint units in the two A.5 listings and
the stage 25 worksheet for both directions. Earlier fixture scopes stand.
On 2026-12-27 at `93a91ffb` the [acceptance review](../reports/prompt_67.md#five-sensor-review-phase-d-2026-12-27)
reopened all 14 for internal review and reproduced the same worksheet.
The [driver checks](../reports/prompt_67.md#driver-read-input) verified
both original read profiles on the provider's fake bus. Retain the MIT
notices. [Stage 40](../reports/prompt_40.md) rechecked all 65 exported
files and the provider tests on 2026-12-27. The host binding passed.
On 2026-12-28 the [native package review](../reports/prompt_56.md#ordinary-reader-phase-b-2026-12-28)
verified the same export against 65 Git blobs and passed 33 provider tests.
Internal access to IEEE 1451.4-2004 was rechecked for 5.1.2, 6.2.2,
6.3.1, 7.2.2 and Table A.1. The [phase c retest](../reports/prompt_56.md#ordinary-reader-phase-c-2026-12-28)
at `0f19ff14` reconfirmed the same access, export and 33 passing driver
tests. [Stage 56 acceptance](../reports/prompt_56.md#ordinary-reader-phase-d-acceptance-2026-12-28)
at `0e0011a1` rechecked the same IEEE locators and 65 driver files and
repeated all 33 tests successfully. The existing fixture scopes are unchanged.
The [stage 67 replay](../reports/prompt_67.md#reader-inputs-and-independent-replay)
on 2026-12-28 at `a447f8a6` reconfirmed internal access to all 14
base editions and the 2004 page and bridge locators. Verified the same
65 provider files and repeated all 33 tests. The host reader used
`Ds2431A2Plus` and original `Ds24b33` on a simulated bus.
The [phase c audit](../reports/prompt_67.md#ordinary-reader-audit-phase-c-2026-12-28)
at `fcdd0d3b` rechecked all 14 base editions, the same IEEE locators,
the 65-file export and all 33 provider tests. Fixture scopes are unchanged.
[Stage 67 acceptance](../reports/prompt_67.md#ordinary-reader-acceptance-phase-d-2026-12-28)
at `b0530197` confirmed the same internal access, locators, driver bytes
and 33 passing provider tests. No new fixture or hardware claim.
On 2026-12-28 at `9d35b62d` the [seven sensor replay](../reports/prompt_67.md#displacement-and-strain-replay)
reconfirmed internal access to all 14 base editions. Rechecked IEEE
1451.4-2004 Tables A.11–12, A.5 pp. 223–227 and B.3.2 pp. 256–262.
Reproduced the 105 stage 26 images, the same driver export and all
33 provider tests. Fixture scope and redistribution limits are unchanged.
At `1baac408` the [phase c review](../reports/prompt_67.md#seven-sensor-checks-phase-c-2026-12-28)
reconfirmed internal access to IEEE 1451.4-2004 and the same A.11–12,
A.5 and B.3.2 page ranges. Corrections remain unverified. The pinned
driver export matched and all 33 provider tests passed again.
At `6d432839` on 2026-12-28 the [acceptance review](../reports/prompt_67.md#accepted-seven-sensor-scope)
reconfirmed internal access to 14 base editions and the same IEEE
1451.4-2004 locators. All 65 provider files and 33 tests matched the
reviewed input. No change to fixture scope or redistribution rights.
Corrections remain unverified.
The [target error](../reports/prompt_40.md#target-builds) remains open.
No other driver capability or hardware result follows.
On 2026-12-29 [stage 78](../reports/prompt_78.md#source-checks) rechecked
internal access to IEEE 1451.4-2004 clauses 5.1.2, 6.2.2, 6.3.1 and 8.1–8.5,
Figures 10–14 and Tables 17–20. Reverified the 65-file driver export at
`3085b322` and eight host checks. No change to rights or fixture scope.

On 2026-12-29 [stage 78 replay](../reports/prompt_78.md#offline-replay)
reopened IEEE 1451.4-2004 internally at `c5cd7de9` for 5.1.1–2, 6.2.2,
6.3.1, 6.5, 7.4.5, 8.1.2.1–2, Table A.10 and A.5. Rechecked the
existing stage 15 worksheet and driver profiles. Corrections remain
unverified. No new rights, independent reader, fixture or board evidence.

On 2026-12-29 [stage 78 operator holds](../reports/prompt_78.md#operator-holds)
rechecked internal access to IEEE 1451.4-2004 at `6fc618de`, including
5.1.2, 6.2.2, 6.3.1, 8.1.2.1–2, 8.3–8.5, Figures 10 and 14 and Tables
17–20. Corrections remain unverified. The driver pin and supported
profiles are unchanged. No matching local release tag or new physical
or independent reader evidence.

On 2026-12-29 [stage 78 target checks](../reports/prompt_78.md#fixed-observation-builds)
reopened IEEE 1451.4-2004 internally at `c4ec789e` for the same locators.
Confirmed access to ESP-IDF 6.1.1 at `051e4c4eb20346e043cdd47bc388fde75ff8af63`
and the reviewed `3085b322` provider. Four configurations failed in
that provider from source and again from the unpacked component. No
release tag, board qualification, new permission or fixture evidence.

On 2026-12-29 [stage 78 frame import](../reports/prompt_78.md#saved-frame-import)
rechecked internal IEEE 1451.4-2004 access at `42c0275d` for 5.1.2,
6.2.2, 6.3.1, 8.1.2.1–2, 8.3–8.5, Figures 10 and 14, Tables 17–20
and A.10. Corrections remain unverified. Reverified the `3085b322`
export and the stage 15 worksheet. No new fixture, permission, reader
or physical evidence.

On 2026-12-29 [stage 78 rehearsal verification](../reports/prompt_78.md#rehearsal-verification)
rechecked internal access at `ccd367f5` to the same IEEE 1451.4-2004
locators, driver export and stage 15 worksheet. Corrections remain
unverified. No new permission, fixture, tag, independent reader or
hardware evidence.

On 2026-12-29 [stage 78 independent sensors](../reports/prompt_78.md#independent-sensors)
rechecked internal access at `8d7e2346` to the same IEEE 1451.4-2004
locators plus 4.2.2, 5.1.1, 6.4 and Figures 5–6. Corrections remain
unverified. Rechecked the pinned driver export and stage 15 worksheet.
The synthetic sensor pair adds no independent reader or hardware evidence.

On 2026-12-29 [stage 78 fixed simulations](../reports/prompt_78.md#fixed-builds-for-attended-simulations)
rechecked internal IEEE 1451.4-2004 access at `d740438f` for 5.1.2,
6.2.2, 6.3.1, 8.1.2.1–2, 8.2.1, 8.3–8.5, Figures 10 and 14,
Tables 17–20 and A.10. Corrections remain unverified. Rechecked the
provider pin and stage 15 worksheet. No new tag, fixture or board evidence.

On 2026-12-29 [stage 78 helper checks](../reports/prompt_78.md#bounded-helper-output)
rechecked internal access at `ca9869c` to the same IEEE 1451.4-2004
clauses, figures and tables. Corrections remain unverified. The driver
export and independent Template 33 worksheet still match their pins.
No new fixture, board or redistribution evidence.

On 2026-12-29 [stage 78 observer failures](../reports/prompt_78.md#observer-failures-and-bridge-references)
rechecked internal IEEE 1451.4-2004 access at `66c644c` for 5.1.1–2,
6.2.2, 6.3.1, 7.4.5.2.5, 8.1.2.1–2, 8.2.1, 8.3–8.5, Figures 10 and 14,
Tables 2–3, 9, 17–20 and A.10. Corrections remain unverified. Rechecked
the driver export and existing Basic and Template 33 worksheets. No new
rights, independent fixture, tag, reader or hardware evidence.

On 2026-12-29 [stage 78 attended selection](../reports/prompt_78.md#attended-selection-of-independent-sensors)
rechecked internal access at `618e7815` to IEEE 1451.4-2004, 4.2.2,
5.1.1–2, 6.2.2, 6.3.1, 6.4, 8.1.2.1–2, 8.2.1, 8.3–8.5, Figures 5–6
and 10–14, Tables 17–20 and A.10. Corrections remain unverified.
The driver export and stage 15 worksheet still match. No new tag,
rights, independent node-list fixture, reader or measurement evidence.

On 2026-12-29 at `526a76bc` the [stage 67 replay](../reports/prompt_67.md#temperature-field-replay)
reconfirmed internal access to all 14 available base publications.
Rechecked IEEE 1451.4-2004 Tables A.13–16, A.5 pp. 227–233, B.6,
B.3.3–4 and the [interface locators](../reports/prompt_78.md#source-checks).
The 65 provider files matched `3085b322` and 33 provider tests passed.
No new fixture, correction, tag, redistribution or hardware evidence.

On 2026-12-29 the [phase c review](../reports/prompt_67.md#temperature-and-bench-review-phase-c)
at `bcfa6244` reconfirmed internal access to the same 14 base
publications and rechecked the IEEE 1451.4-2004 temperature and
interface locators above. The existing worksheets and driver pin
still match. No change to permitted use or independent fixture scope.

On 2026-12-29 [stage 67 acceptance](../reports/prompt_67.md#accepted-temperature-and-bench-scope)
at `0887fec2` reconfirmed internal access to the 14 available base
publications. Rechecked IEEE 1451.4-2004 Tables A.13–16, A.5 pp. 227–233,
B.6, B.3.3–4 and the [interface locators](../reports/prompt_67.md#temperature-field-replay).
No new fixture, redistribution right, driver tag or hardware evidence.

On 2026-12-29 at `5ec269b4` the [stage 67 field replay](../reports/prompt_67.md#acceleration-and-force-field-replay)
reconfirmed internal access to all 14 available base publications.
Rechecked IEEE 1451.4-2004 Tables A.2, A.3 and A.21, A.5 pp. 173–181
and 242–246, 7.4.5.2.2, 7.4.5.4, Tables 15–16 and the cited B clauses.
Reproduced the [stage 28 worksheet](../reports/inputs/dynamic-force-v1.md)
without extending its semantic scope. The 65 provider files still
match `3085b322`. No new rights, driver pin or hardware result.

On 2026-12-29 at `e4f54801` the [phase c review](../reports/prompt_67.md#acceleration-and-force-review-phase-c)
rechecked internal access to the same 14 base editions and the
IEEE 1451.4-2004 locators above. All 48 worksheet records, three
chains and 4,793 shorter limits matched. No change to fixture scope,
template handoffs or redistribution rights.

On 2026-12-29 [stage 67 acceptance](../reports/prompt_67.md#acceleration-and-force-review-phase-d)
at `e270d7a1` reconfirmed internal access to the same 14 base editions
and the IEEE 1451.4-2004 locators above. The stage 28 worksheet matched
in full. No change to fixture scope, rights or the reviewed driver pin.

On 2026-12-29 at `96b3a835` the [microphone replay](../reports/prompt_67.md#microphone-field-replay)
reconfirmed authorized internal access to the same 14 base publications.
Rechecked IEEE 1451.4-2004 Tables A.4–6, A.5 pp. 181–191, Clause 7,
Annex B and the interface locators. Reproduced the [worksheet](../reports/inputs/acoustic-27-29-v1.md)
and verified the 65 provider files at `3085b322`. No new fixture
scope, redistribution rights, driver pin or physical evidence.

On 2026-12-29 at `8372fd17` the [independent review](../reports/prompt_67.md#microphone-review-phase-c)
rechecked internal access to all 14 available editions, the 2004 imprint,
acoustic and interface locators and the unchanged driver export. The
existing fixture permissions and branch limits still apply.

On 2026-12-29 at `c727f5fc` the [acceptance review](../reports/prompt_67.md#microphone-review-phase-d)
reopened all 14 available publications for internal use. Rechecked
IEEE 1451.4-2004 Tables A.4–6, the A.5 listings, Clause 7, Annex B
and interface locators. Verified the same 65 provider files at
`3085b322`. No new fixture scope, redistribution right or driver pin.

On 2026-12-29 at `05837737` the [extension audit](../reports/prompt_67.md#extension-field-replay)
reconfirmed internal access to all 14 available base publications.
Rechecked IEEE 1451.4-2004 Tables 2–4, Figures 5–7, clauses 6–7,
Annexes A, B, H and J and the stage 31 worksheet. The provider
export matched `3085b322`. No new rights, fixture scope or driver pin.

On 2026-12-29 at `1218808f` the [independent review](../reports/prompt_67.md#extension-review-phase-c)
reconfirmed internal access to the same 14 base publications and
the IEEE 1451.4-2004 locators above. The four file sums and digests,
twelve extension images and all 905 limits matched the worksheet.
All 65 provider files matched `3085b322`. No change to redistribution
rights, supported definitions or fixture scope.

On 2026-12-29 at `b08a8c43` the [acceptance review](../reports/prompt_67.md#extension-review-phase-d)
reopened the same 14 base publications for internal use. Rechecked
IEEE 1451.4-2004 Tables 2–4, Figures 5–7, clauses 6–7, Annexes A,
B, H and J and the extension worksheet. All 65 files of the reviewed
driver export matched `3085b322`. No new rights, driver pin or fixture
scope.

On 2026-12-29 at `3683c61d` the [sizing audit](../reports/prompt_67.md#sizing-source-checks)
reopened all 14 available base publications for internal use. Rechecked
the IEEE 1451.4-2004 sizing locators and reproduced the 12 sizing records
and stage 18 chain. All 65 files of the driver export matched `3085b322`.
The change at upstream `e7cdbd79` remains unqualified. No change to
permissions, fixture scope or the reviewed driver pin.

On 2026-12-29 at `257817de` the [phase c review](../reports/prompt_67.md#record-sizing-review-phase-c)
verified internal access to the same 14 base publications. Rechecked
the IEEE 1451.4-2004 printed headings for 6.2.2 p. 16 and 6.3.1 p. 18.
Reproduced all 12 sizing records and the three-sensor chain. All 65
driver files matched `3085b322`. No new rights, fixture scope or pin.

On 2026-12-30 at `902b3100` the [acceptance review](../reports/prompt_67.md#record-sizing-review-phase-d)
verified internal access to the same 14 base publications. Rechecked
IEEE 1451.4-2004 sizing locators, including 6.2.2 p. 16 and 6.3.1
p. 18. Reproduced all 12 sizing records and the three-sensor chain.
All 65 driver files matched `3085b322`. No change to permissions,
fixture scope or driver pin.

On 2026-12-30 at `450e5f36` the [edit audit](../reports/prompt_67.md#edit-inputs-and-limits)
verified internal access to all 14 available base publications.
Rechecked IEEE 1451.4-2004 clauses 5.1.1, 6.5, 7.2–7.4 and Annex A.
Reproduced the seven edit pairs and six probes. All 65 files of the
driver export matched `3085b322`. Rights and fixture scope are unchanged.

On 2026-12-30 at `b697a43e` the [phase c review](../reports/prompt_67.md#record-edit-review-phase-c)
reconfirmed internal access to the 14 base publications and rechecked
the IEEE 1451.4-2004 edit locators, both producer worksheets, seven
edit pairs and six probes. All 65 reviewed driver files matched
`3085b322`. No change to rights, fixture scope or driver selection.

On 2026-12-30 the [acceptance review](../reports/prompt_67.md#record-edit-review-phase-d)
at `f823d4f4` reverified internal access to 14 base publications and
the IEEE 1451.4-2004 edit locators. Reproduced both producer worksheets,
seven edit pairs and six probes. All 65 provider files matched
`3085b322`. Rights, fixture scope and target limits are unchanged.

On 2026-12-30 at `85591bd9` the [register audit](../reports/prompt_67.md#register-sources-and-replay)
reverified internal access to 14 base publications, IEEE 1451.4-2004
5.1.2, 6.2.2, 9.2.7 and Annex E, and the DS2430A Rev 3/26 status rules.
Both publisher and all four image digests in the [stage 36 worksheet](../reports/inputs/ds2430a-v1.md)
matched. All 65 files of the reviewed driver export matched `3085b322`.
Rights, fixture scope and driver selection are unchanged.

On 2026-12-30 at `3002ef22` the [phase c review](../reports/prompt_67.md#saved-register-review-phase-c)
reverified the same 14 base publications, register clauses, DS2430A
status rules, two manual hashes, four image hashes and driver export.
Use authorized local copies of the [two manuals](../reports/inputs/ds2430a-v1.md#sources-and-rights)
for internal comparison only. No permission for automated collection
from the publisher site or redistribution is recorded.

On 2026-12-30 at `9c333043` the [acceptance review](../reports/prompt_67.md#saved-register-review-phase-d)
reverified internal access to 14 base publications with PyMuPDF
1.27.2.2, including IEEE 1451.4-2004, 5.1.2, 6.2.2, 9.2.7 and Annex E.
Rechecked the DS2430A Rev 3/26 status rules. Both manual and all four
image digests matched. Raw FC and reader flag 1 remain distinct.
All 65 provider files matched `3085b322`. Rights and scope are unchanged.

On 2026-12-31 at `ff3cacda` the [draft Basic audit](../reports/prompt_67.md#draft-boundaries-and-replay)
reverified internal access to the 14 base publications with PyMuPDF
1.27.2.2. Rechecked IEEE 1451.4-2004, 5.1.1–2, 6.2.2, 6.3.1 Table 4,
6.5, 7.2.2, 7.2.6 Table 5, 9.2.7, Table A.1, Annex E and informative
Annex I p. 378. Reproduced all six [draft pairs and 29 suffixes](../reports/inputs/draft-records-v1.md#independent-reproduction).
The [two manual and four image digests](../reports/inputs/ds2430a-v1.md)
and all 65 provider files matched. Rights and fixture scope are unchanged.

On 2026-12-31 at `9ff004a4` the [stage 67 review](../reports/prompt_67.md#draft-basic-review-phase-c)
reopened all 14 base publications with PyMuPDF 1.27.2.2 under the same
internal review permission. Rechecked the IEEE 1451.4-2004 imprint and
the storage and draft locators above, including the informative Annex I
grid. Reproduced the six raw pairs and 29 suffixes. Both manual digests,
all four image digests and the 65 provider files matched. No new fixture
or redistribution rights.

On 2026-12-31 at `42188468` the [stage 67 acceptance review](../reports/prompt_67.md#draft-basic-review-phase-d)
reverified internal access to all 14 base publications with PyMuPDF
1.27.2.2. Rechecked the IEEE 1451.4-2004 imprint and storage and draft
locators above, including the grid on p. 378. Reproduced the six pairs
and 29 suffixes. Both manual digests, all four image digests and 65
provider files matched. Rights and fixture scope are unchanged.

IEEE 21451-001-2017 remains unavailable for review.
Corrections remain unverified. See [COMMON](COMMON.md).

Use the [source map](SOURCE_MAP.md) pins for peer API, tooling and profile
comparisons. Record the paths inspected and any upstream differences in the
report. A public comparison snapshot cannot supply `onewire-driver`.

On 2026-12-31 [stage 37](../reports/prompt_37.md) rechecked internal access
to IEEE 1451.4-2004 at `7f1cc97a` for 4.1, 4.2.2, 5.1–5.2, 5.4 and 6.2–6.4,
Table 4 and Figures 2, 5 and 6. Rechecked those locators at `039c7a66`,
including the raster labels for list alignment and field widths.
Reverified access, edition and locators at `93ae5cf0` for acceptance
and independently reproduced the [node worksheet](../reports/inputs/node-list-v1.md).
Corrections remain unverified.
No new publication rights, driver or hardware evidence.

On 2026-12-31 [stage 44](../reports/prompt_44.md#node-replay-phase-b-2026-12-31)
reverified internal access to IEEE 1451.4-2004 at `d0bcf967`, including
the node, register and draft locators. Reproduced the node and draft
worksheets and verified both register sources and four image digests.
Repeated these checks at `2a8bedb9` for the [independent review](../reports/prompt_44.md#independent-node-reviews-phase-c-2026-12-31).
Confirmed Tables 2 and 3 on printed pages 11 and 12 respectively.
At `a6a94ce2` [stage 44 acceptance](../reports/prompt_44.md#node-acceptance-phase-d-2026-12-31)
reverified the edition and locators, both worksheets, both register
sources and all four image digests.
At `c3521c47` on 2026-12-31 [stage 60](../reports/prompt_60.md#inputs-and-selected-scope)
rechecked internal IEEE 1451.4-2004 access, the node locators above,
6.5, 7.4.5.2.5, Tables 9, A.10 and A.22 and A.5 pp. 215–223. Reproduced
the node, Basic and bridge worksheets for this host consumer.
At `81ace930` the [phase c review](../reports/prompt_60.md#independent-snapshot-reviews-phase-c-2026-12-31)
reverified the base edition, imprint, same locators and Table A.1.
Both lists with original and fresh tails and the local bridge matched
the independent worksheets.
At `6bd4548d` [stage 60 acceptance](../reports/prompt_60.md#offline-snapshot-acceptance-phase-d-2026-12-31)
reverified internal IEEE 1451.4-2004 access, imprint and those locators
and reproduced the node, Basic and bridge expectations.
At `10b30099` the [stage 67 audit](../reports/prompt_67.md#node-sources-and-boundaries)
reopened all 14 available base publications internally with PyMuPDF
1.27.2.2. Verified the 2004 imprint and the node, bridge, register
and draft locators. Reproduced the node and bridge inputs, and
matched the two manual and four register image digests. IEEE
21451-001-2017 remains unavailable.
At `9e573003` the [stage 67 review](../reports/prompt_67.md#node-and-port-review-phase-c)
reverified internal access to the 14 base editions with PyMuPDF,
the IEEE 1451.4-2004 imprint and the same locators. Reproduced the
node and bridge worksheets and checked both saved register captures.
At `3a610519` the [stage 67 acceptance review](../reports/prompt_67.md#node-and-port-review-phase-d)
reopened all 14 available base publications internally with PyMuPDF.
Verified the 2004 imprint and the node, bridge, register and draft
locators. Reproduced both lists with both tails, the separate page
selection, the bridge and the two register observations.
On 2027-01-01 [stage 38](../reports/prompt_38.md) reverified the
IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010 base editions internally
with PyMuPDF 1.27.2.2. Compared the raw clauses, Tables 2–4 and A.1
and reproduced both worksheet cases. Phase c repeated these checks
at `e39af926`, including all 512 single-bit changes. On 2027-01-02
phase d rechecked both base editions and reproduced both independent
inputs at `73436593`. The scope and permissions below are unchanged.
Corrections remain unverified.
On 2027-01-02 [stage 44](../reports/prompt_44.md#paired-storage-replay-phase-b-2027-01-02)
reverified both base editions internally at `ef9c77c1` with PyMuPDF
1.27.2.2. Checked the raw, node, register and draft locators, both
register sources and the independent worksheet calculations. No new
redistribution, correction or device evidence.
On 2027-01-02 [stage 44 phase c](../reports/prompt_44.md#paired-storage-review-phase-c-2027-01-02)
reverified both base editions and the cited locators internally at
`820a09fc` with PyMuPDF 1.27.2.2. Reproduced both paired raw origins,
the node and draft worksheets and both register source checks. Rights
and fixture scopes are unchanged. Corrections remain unverified.

On 2027-01-02 [stage 44 acceptance](../reports/prompt_44.md#paired-storage-acceptance-phase-d-2027-01-02)
rechecked IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010 internally
with PyMuPDF 1.27.2.2 at `8a411681`. The paired raw, node, register
and draft checks passed within their existing fixture scopes.
Rights are unchanged. Corrections remain unverified.

On 2027-01-02 [stage 67](../reports/prompt_67.md#paired-raw-reproduction)
reverified 14 publication identities internally with PyMuPDF 1.27.2.2
at `7f0da21e`. Checked the IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010
raw locators, both worksheet origins and 512 single-bit changes.
Permissions and fixture scopes are unchanged. Corrections remain unverified.

On 2027-01-02 [stage 67 phase c](../reports/prompt_67.md#paired-raw-review-phase-c-2027-01-02)
rechecked the 14 publication identities and paired raw locators with
PyMuPDF 1.27.2.2 at `ec9a2c53`. Both worksheets reproduced. No change
to rights, fixtures or the open correction review.

| Input | Exact access | Permitted use | Redistribution | Independent fixtures | Reference |
| --- | --- | --- | --- | --- | --- |
| 1451-0-2007 | YES | YES | NO | — | IEEE 1451.0-2007, private review copy |
| 1451-0-2024 | YES | YES | NO | — | IEEE 1451.0-2024, private review copy |
| 1451-2-1997 | YES | YES | NO | UNKNOWN | IEEE 1451.2-1997, private review copy |
| 1451-3-2003 | YES | YES | NO | UNKNOWN | IEEE 1451.3-2003, private review copy |
| 1451-4-2004 | YES | YES | NO | — | IEEE 1451.4-2004 base edition, internal access rechecked 2026-12-26 for [grammar and integration roles](../reports/prompt_9.md), [Basic identity acceptance](../reports/prompt_10.md#phase-d-acceptance), [prefix review](../reports/prompt_57.md), the [expanded local audit](../reports/prompt_67.md), [scalar acceptance](../reports/prompt_74.md#phase-d-acceptance), [selector acceptance](../reports/prompt_75.md#phase-d-acceptance), [disputed template fields](../reports/prompt_74.md#d067-field-review), [Template 33](../reports/prompt_15.md), [Template 31](../reports/prompt_16.md), [Template 30](../reports/prompt_17.md) and [the sensor audit](../reports/prompt_18.md). Rechecked for [Template 40 acceptance](../reports/prompt_19.md#phase-d-acceptance) at `2abb59c` and [Template 41](../reports/prompt_20.md#phase-d-acceptance) at `5c6a3c1`, `4c17f41`, `0ff47bc` and `8a95a4a` on 2026-12-27. Reopened for [Template 42](../reports/prompt_21.md) at `44c0728`, `aedfa653` and `6e87af23` on 2026-12-27. Rechecked Tables A.18–20 and A.5 for the [stage 67 retest](../reports/prompt_67.md#field-and-array-checks) at `fd87b4fa`. Rechecked Clause 7 and informative C.1–2 and D.1 for the [user TDL parser](../reports/prompt_23.md) on 2026-12-27. Verified 7.3.3–4, 7.4.4, 7.4.7 and A.5 case boundaries for [controls and units](../reports/inputs/tdl-controls-v1.md) at `3dd6537e`. Rechecked Clause 7 including 7.3.1 and Table 16, and A.5 for [stage 23 review](../reports/prompt_23.md#phase-c-independent-review) at `80aca1ad` and [acceptance](../reports/prompt_23.md#phase-d-acceptance) at `0e509731`. Rechecked Table 4, 6.5.1–2, Clause 7 and A.5 for [user bodies](../reports/inputs/tdl-branches-v1.md) at `8d9b3de1` and [stage 24 review](../reports/prompt_24.md#phase-c-verification-2026-12-27) at `a5371d3c`. Rechecked the same locators for [stage 24 acceptance](../reports/prompt_24.md#phase-d-acceptance) at `57b476d5` on 2026-12-27. Rechecked Tables A.9, A.17, A.22 and A.5 for [32 and 39](../reports/prompt_25.md) at `1c636cb3`, `3d2ffbe9`, `d09e40fd`, `88ab51a8`, `fd04dc7e` and `3383c00a` on 2026-12-27. Rechecked 5.1.2, 6.2.2 and 6.3.1 for [ordinary reads](../reports/prompt_40.md#source-review) on 2026-12-27. Rechecked 5.1.1 and 5.1.2, 6.2.2, 6.3.1, 6.5.1, 7.2.2 and Table A.1 for the [storage audit](../reports/prompt_44.md#sources-and-fixtures), [phase c review](../reports/prompt_44.md#ordinary-reads-phase-c-2026-12-28) at `d31fb7e3` and [acceptance](../reports/prompt_44.md#ordinary-reads-phase-d-acceptance-2026-12-28) at `d5ddf249` on 2026-12-28. Rechecked Tables A.11–12, A.5 pp. 223–227 and B.3.2 for [stage 26](../reports/prompt_26.md) at `9c75d3f9`, [independent review](../reports/prompt_26.md#phase-c-independent-review) at `3c6daf85`, [acceptance](../reports/prompt_26.md#phase-d-acceptance) at `ae0e172a` and closure at `f5a9d6bc` on 2026-12-28. Rechecked Tables A.13–16, A.5 pp. 227–233, B.6 and B.3.3–4 for [stage 27](../reports/prompt_27.md) at `7b6da3eb` on 2026-12-28. Rechecked the edition, Tables A.13–16, A.5 pp. 227–233, B.6 and B.3.3–4 at `96c07bfa` for the [thermocouple API](../reports/prompt_27.md#thermocouple-api). Rechecked those locators at `40617e07` for the [RTD body](../reports/prompt_27.md#rtd-body) on 2026-12-28 and verified all 21 assigned words in listing order. Rechecked the same edition and locators for the [typed RTD API](../reports/prompt_27.md#typed-rtd-api) at `bedc6976` on 2026-12-28. Rechecked the same edition and locators for the [thermistor body](../reports/prompt_27.md#thermistor-body) at `8616a7ee` and the [typed thermistor API](../reports/prompt_27.md#typed-thermistor-api) at `d9b7a516` on 2026-12-29. Rechecked the same edition and locators for the [temperature group](../reports/prompt_27.md#temperature-group-checks) at `a026314d` and the [independent review](../reports/prompt_27.md#phase-c-independent-review) at `7eb0cd92` on 2026-12-29. Rechecked the same edition and locators for [stage 27 acceptance](../reports/prompt_27.md#phase-d-acceptance) at `3418b346` and closure at `c243d55b` on 2026-12-29. Rechecked Tables A.2, A.3 and A.21, A.5 pp. 173–181 and 242–246 and the B clauses for [stage 28](../reports/prompt_28.md) at `a9b85f14` and the [typed records](../reports/prompt_28.md#typed-records) including 7.4.5.4 and Tables 15–16 at `619f749e` on 2026-12-29. Rechecked the base edition and the same locators for [stage 28 review](../reports/prompt_28.md#phase-c-verification-2026-12-29) at `9a9e21c2` and [acceptance](../reports/prompt_28.md#phase-d-acceptance) at `23b92265` on 2026-12-29. Rechecked Tables A.4–6, A.5 pp. 181–191, Clause 7 and Annex B for [stage 29](../reports/prompt_29.md) at `6e17c1e8`, [typed records](../reports/prompt_29.md#typed-records) at `39ee2329`, [phase c review](../reports/prompt_29.md#phase-c-verification-2026-12-29) at `b800b2e7`, [initial acceptance](../reports/prompt_29.md#phase-d-acceptance-at-e27c18cc) at `e27c18cc` and [acceptance after repair](../reports/prompt_29.md#phase-d-acceptance) at `4bdfaedd` on 2026-12-29. Rechecked 6.5, 7.2, 7.3.4, 7.4 and Annexes A, B and J for [stage 31](../reports/prompt_31.md) at `b55c4ab5` and the [independent review](../reports/prompt_31.md#phase-c-independent-review) including H.1 at `6324f2b6`. Rechecked those locators for [stage 31 acceptance](../reports/prompt_31.md#phase-d-acceptance) at `31c21dce` on 2026-12-29. Rechecked 5.1.2, 6.2.2, 6.3.1, 6.5, 7.2, 7.4, A.2, Tables A.3, A.5–8, A.10 and A.21, the A.5 listings and B.6.2.9 for [record sizing](../reports/prompt_32.md) at `22229b15`, [independent review](../reports/prompt_32.md#phase-c-independent-review-2026-12-29) at `0b4917a0` and [acceptance](../reports/prompt_32.md#phase-d-acceptance) at `2ff01216` on 2026-12-29. Rechecked 5.1.1, 6.5 Figure 7, 7.2-7.4, Tables 6, 9, A.10, A.18 and A.22, A.2 and A.5 for [record editing](../reports/prompt_33.md) at `c75848ce`, [independent review](../reports/prompt_33.md#phase-c-independent-review-2026-12-30) at `5d084c26` and [acceptance](../reports/prompt_33.md#phase-d-acceptance) at `46ab25cb` on 2026-12-30. Rechecked 5.1.2, 6.2.2, 9.2.7 and Annex E for [offline register captures](../reports/prompt_36.md) at `0fffabee`, [independent review](../reports/prompt_36.md#phase-c-independent-review-2026-12-30) at `36b67cbe` and [acceptance](../reports/prompt_36.md#phase-d-acceptance) at `08f7e5ba` on 2026-12-30. Rechecked 5.1.1-2, 6.2.2, 6.3.1, 6.5, 7.2.2, 9.2.7, Table A.1 and Annex E for [stage 44 phase b](../reports/prompt_44.md#register-replay-phase-b-2026-12-30) at `ceca4386`, [phase c](../reports/prompt_44.md#register-replay-phase-c-2026-12-30) at `7c4f9b5d` and [acceptance](../reports/prompt_44.md#register-replay-acceptance-phase-d-2026-12-30) at `3c34fdf5` on 2026-12-30. Rechecked 5.1.1, Table 4, 6.5, 7.2.2, 7.2.6 Table 5, Table A.1 and informative Annex I p. 378 for [draft 0.9 Basic](../reports/prompt_73.md) at `69696536`, [independent review](../reports/prompt_73.md#phase-c-independent-review-2026-12-30) at `8d7a129b` and [acceptance](../reports/prompt_73.md#phase-d-acceptance-2026-12-30) at `fc2e570c` on 2026-12-30. Rechecked the storage and draft locators for [stage 44](../reports/prompt_44.md#draft-file-replay-phase-b-2026-12-30) at `86eb037b` and the [stage 44 draft CLI](../reports/prompt_44.md#draft-cli-phase-b-2026-12-30) at `66bdcce5` the same day. Rechecked for the [stage 44 integrated replay](../reports/prompt_44.md#integrated-storage-replay-phase-b-2026-12-30) at `121f0397`, the [stage 44 review](../reports/prompt_44.md#integrated-storage-review-phase-c-2026-12-30) at `edeead00` and [stage 44 acceptance](../reports/prompt_44.md#storage-acceptance-phase-d-2026-12-30) at `0c123669` on 2026-12-30. Corrections unverified. |
| 1451-5-2007 | YES | YES | NO | UNKNOWN | IEEE 1451.5-2007, private review copy |
| 1451-7-2010 | YES | YES | NO | UNKNOWN | IEEE 1451.7-2010, private review copy |
| 2007-vectors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | 2007 class images, D047 |
| 2024-vectors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Independent 2024 class images, D047 |
| 21450-2010 | YES | YES | NO | — | ISO/IEC/IEEE 21450:2010, private review copy |
| 21450-vectors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Paired 2007 and 21450 captures |
| 21451-2-2010 | YES | YES | NO | UNKNOWN | ISO/IEC/IEEE 21451-2:2010, private review copy |
| 21451-4-2010 | YES | YES | NO | — | ISO/IEC/IEEE 21451-4:2010, private review copy |
| 21451-7-2011 | YES | YES | NO | UNKNOWN | ISO/IEC/IEEE 21451-7:2011, private review copy |
| bench-class-1 | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Constant-current node and switching design |
| bench-class-2 | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Separate-line bridge setup |
| bench-maintenance | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Authorized scratch setup |
| bench-multi | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Documented multi-node topology |
| bench-records | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Original campaign logs and captures |
| bridge-editors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Two independent bridge editors |
| draft-records | YES | YES | YES | YES | Exact draft revision and known answers for draft 0.9 raw Basic only. [Original worksheet v1](../../tests/fixtures/draft-records-v1.json) and [Annex I locators, rights and independent reproduction](../reports/inputs/draft-records-v1.md) at `5e4b926e` on 2026-12-30. Reproduced at `69696536`, `8d7a129b` and `fc2e570c` for [stage 73](../reports/prompt_73.md) and at `86eb037b` for [stage 44](../reports/prompt_44.md#draft-file-replay-phase-b-2026-12-30). Reproduced for the [stage 44 draft CLI](../reports/prompt_44.md#draft-cli-phase-b-2026-12-30) at `66bdcce5` before editing and the [stage 44 integrated replay](../reports/prompt_44.md#integrated-storage-replay-phase-b-2026-12-30) at `121f0397`, the [stage 44 review](../reports/prompt_44.md#integrated-storage-review-phase-c-2026-12-30) at `edeead00` and [stage 44 acceptance](../reports/prompt_44.md#storage-acceptance-phase-d-2026-12-30) at `0c123669`. Six pairs in both directions with 64-one preamble and 2004 controls. Redistribution covers original inputs only. Beta, register mapping and [all draft template IDs](../reports/inputs/draft-records-v1.md#teds-q014) remain open. |
| driver-multi | UNKNOWN | UNKNOWN | UNKNOWN | — | Multi-region support |
| driver-register | UNKNOWN | UNKNOWN | UNKNOWN | — | DS2430A register and lock status |
| driver-write | UNKNOWN | UNKNOWN | UNKNOWN | — | Powered verified writes |
| ds2430a | YES | YES | NO | YES | Independent register, status and lock captures; datasheet public. [Stage 36 inputs v1](../reports/inputs/ds2430a-v1.md) for internal offline comparison of two published PCB Piezotronics reader outputs only. Both sources and image digests rechecked for [stage 36](../reports/prompt_36.md), [independent review](../reports/prompt_36.md#phase-c-independent-review-2026-12-30) at `36b67cbe` and [acceptance](../reports/prompt_36.md#phase-d-acceptance) at `08f7e5ba` on 2026-12-30. Reverified both manual and image digests for [stage 44 phase b](../reports/prompt_44.md#register-replay-phase-b-2026-12-30) at `ceca4386`, [phase c](../reports/prompt_44.md#register-replay-phase-c-2026-12-30) at `7c4f9b5d` and [acceptance](../reports/prompt_44.md#register-replay-acceptance-phase-d-2026-12-30) at `3c34fdf5` on 2026-12-30. Rechecked both manual and four image digests for the [stage 44 integrated replay](../reports/prompt_44.md#integrated-storage-replay-phase-b-2026-12-30) at `121f0397`, the [stage 44 review](../reports/prompt_44.md#integrated-storage-review-phase-c-2026-12-30) at `edeead00` and [stage 44 acceptance](../reports/prompt_44.md#storage-acceptance-phase-d-2026-12-30) at `0c123669` the same day. EE79 and 483C30 PDF references in order urn:sha256:01ce544ee9f35fcf9d4393481c7dee66f5a85700a35be5ff094f63056a40099d urn:sha256:dcb8146daf0b54651d887b096d40e2385056affe2b7cf751cee81d6ebe244602 |
| envelope-vectors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Both identifier widths, envelope only |
| iso-mixed-vectors | YES | YES | YES | YES | [Paired raw worksheet v1](../../tests/fixtures/iso-mixed-v1.json) and [origins, rights and independent reproduction](../reports/inputs/iso-mixed-v1.md) at `f909b4dc` on 2027-01-01. Synthetic raw Basic, prefix and ordinary pages only. No template or device evidence. Both origins reproduced for [stage 44](../reports/prompt_44.md#paired-storage-replay-phase-b-2027-01-02) at `ef9c77c1` on 2027-01-02. |
| mixed-vectors | YES | YES | YES | YES | stages=10,74,75,76,14,15,16,17,18,19,20,21,24,25,26,27,28,29,31,32,33 [Basic identity worksheet v1](../../tests/fixtures/basic-identity-v1.json), [derivation and scope](EVIDENCE.md#basic-identity-worksheet), [scalar worksheet v1](../../tests/fixtures/scalar-binding-v1.json), [scalar derivation and scope](../reports/inputs/scalar-binding-v1.md), [selector worksheet v1](../../tests/fixtures/selector-binding-v1.json), [selector derivation and scope](../reports/inputs/selector-binding-v1.md), [runtime worksheet v1](../../tests/fixtures/runtime-binding-v1.json), [runtime derivation and scope](../reports/inputs/runtime-binding-v1.md), [combined traversal v1](../reports/inputs/mixed-audit-v1.md), [bridge 33 worksheet v1](../../tests/fixtures/bridge-33-v1.json) (all 46 physical choices, three precisions and three bridge types, both directions, [reproduction](../../tests/check_bridge_vectors.py)), [current-loop worksheet v1](../../tests/fixtures/current-loop-31-v1.json) (46 physical choices, both spans, loop and external DC or bipolar DC, both directions, [reproduction](../../tests/check_current_loop_vectors.py)), [voltage worksheet v1](../../tests/fixtures/voltage-30-v1.json) (46 physical choices, four precisions, both couplings, unpowered and three supply types, both directions, [reproduction](../../tests/check_voltage_vectors.py)), [three-sensor audit v1](../../tests/fixtures/first-sensors-v1.json) (33, 31 and 30, both directions, 47 ordinary producer rows across all physical selections and an independently placed three-section record), [calibration table 40 worksheet v1](../../tests/fixtures/calibration-table-40-v1.json) (both domains and directions, counts 0, 1, 2, 4 and 127, isolated and after 30, [derivation](../reports/inputs/calibration-table-40-v1.md), [reproduction](../../tests/check_calibration_table_vectors.py)), [polynomial 41 worksheet v1](../../tests/fixtures/polynomial-41-v1.json) (both domains and directions, isolated and after 30, empty and unequal segments, counts through 255 and 127, [derivation and reproduction](../reports/inputs/polynomial-41-v1.md), [fixture check](../../tests/check_polynomial_vectors.py)), [frequency response 42 worksheet v1](../../tests/fixtures/frequency-response-42-v1.json) (both directions, counts 0, 1, 2, 3, 4 and 127, isolated and after 30, unaligned following 40, [derivation and reproduction](../reports/inputs/frequency-response-42-v1.md), [fixture check](../../tests/check_frequency_vectors.py)), [TDL branch worksheet v1](../../tests/fixtures/tdl-branches-v1.json) (stage 24, six MIT user sources, isolated IDs and bodies in both directions, 42 valid cases and four undefined selections, [rights, derivation and reproduction](../reports/inputs/tdl-branches-v1.md), rechecked at `a5371d3c` and `57b476d5`, human review pending), [resistance and divider worksheet v1](../../tests/fixtures/resistance-divider-v1.json) (stage 25, IDs 32 and 39, 46 physical choices each, four resistance precisions and mappings, fixed and stored ratios with three excitation types, both directions, [source access and reproduction](../reports/inputs/resistance-divider-v1.md), reproduced at `1c636cb3`, `3d2ffbe9`, `d09e40fd`, `88ab51a8`, `fd04dc7e` and `3383c00a`, [placement check](../../tests/check_resistance_divider_vectors.py)), [displacement and strain worksheet v1](../../tests/fixtures/displacement-strain-v1.json) (stage 26, both directions, 34 with five travel units and two precisions, 35 with 17 gauge choices and three bridge types, [source access and reproduction](../reports/inputs/displacement-strain-v1.md), reproduced at `3c6daf85`, `ae0e172a` and `f5a9d6bc` with the [worksheet checker](../../tests/check_displacement_strain_vectors.py)), [temperature worksheet v1](../../tests/fixtures/temperature-36-38-v1.json) (stage 27, both directions, 36 with nine types and two junction choices, 37 with four R0 choices and eight curves, 38 with Steinhart–Hart coefficients, [source access and independent reproduction](../reports/inputs/temperature-36-38-v1.md), reproduced at `7eb0cd92`, `3418b346` and `c243d55b` with the [worksheet checker](../../tests/check_temperature_vectors.py) and a separate calculation), [acceleration and force worksheet v1](../../tests/fixtures/dynamic-force-v1.json) (stage 28, 20 layouts for 25, 26 and 43, both directions for fixed IEPE acceleration and force and fixed amplifier-only gain, raw placement only for programmable and attached branches under D067, [source access and independent reproduction](../reports/inputs/dynamic-force-v1.md), reproduced at `a9b85f14`, `619f749e`, `9a9e21c2` and `23b92265`, [caller inputs](../../tests/check_dynamic_force_vectors.py)), [microphone worksheet v1](../../tests/fixtures/acoustic-27-29-v1.json) (stage 29, 31 layouts for 27–29, both directions for fixed sensitivity on 27, fixed preamplifier alone on 28 and capacitive microphone on 29, raw placement only for programmable and embedded paths under D067, all String5 lengths 0–31, [source access and independent reproduction](../reports/inputs/acoustic-27-29-v1.md), reproduced at `6e17c1e8`, `39ee2329`, `b800b2e7`, `e27c18cc` and `4bdfaedd` with the [worksheet checker](../../tests/check_acoustic_vectors.py) and a separate calculation), [extension worksheet v1](../../tests/fixtures/extensions-user-data-v1.json) (stage 31, synthetic manufacturer and user definitions in both directions, same ID across four owners, special start, user text and opaque stops, [source access and independent reproduction](../reports/inputs/extensions-user-data-v1.md), reproduced at `b55c4ab5`, `6324f2b6` and `31c21dce` on 2026-12-29, [caller inputs](../../tests/extension_vectors.py), no production registration), [record sizing worksheet v1](../../tests/fixtures/record-sizing-v1.json) (stage 32, Template 33 precisions 0, 1 and 2, full bridge in N, both directions, synthetic A, B and U, text and whole-page images, [source access and independent reproduction](../reports/inputs/record-sizing-v1.md) at `069b1148` on 2026-12-29, reproduced at `36ca1d5e`, `22229b15`, `0b4917a0` and `2ff01216` with the stage 18 chain of 33 precision-1, 31 fixed-bipolar and 30 stepped-ac for [stage 32](../reports/prompt_32.md)), [record edit worksheet v1](../../tests/fixtures/record-edit-v1.json) (stage 33, both directions for Template 33 precisions 0, 1 and 2, original ranges and bit differences, retained empty table, synthetic array and shift cases, [source access and independent reproduction](../reports/inputs/record-edit-v1.md) at `c953ab3b` on 2026-12-30, reproduced at `c75848ce`, `5d084c26` and `46ab25cb` for [stage 33](../reports/prompt_33.md)) |
| node-list | YES | YES | YES | YES | Independent multi-node image for stage 37. [Original offline worksheet v1](../../tests/fixtures/node-list-v1.json) and [IEEE 1451.4-2004 locators, rights and independent reproduction](../reports/inputs/node-list-v1.md) at `1e4f0368` on 2026-12-31. Two ordered lists, 1198 mapped bits each, and a separate non-1451.4 selection. No driver or hardware evidence. |
| onewire-driver | YES | YES | YES | — | 3085b322077fffb498471c98f0ff61a98af99f34 |
| onewire-profile | YES | YES | YES | — | [Original contract documents only](../reports/prompt_39.md#comparison-sources), [MIT with notices](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/LICENSE) |
| onewire-tag | UNKNOWN | UNKNOWN | UNKNOWN | — | No verified OneWireEEPROM release tag for bench firmware |
| peer-at21cs11 | YES | YES | YES | — | [AT21CS11 MIT](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/LICENSE) with notices, [scope](../reports/prompt_1.md#peer-snapshots) |
| peer-onewire | YES | YES | YES | — | [OneWireEEPROM MIT](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/LICENSE) with notices, [scope](../reports/prompt_1.md#peer-snapshots) |
| peer-tmp11x | YES | YES | YES | — | [TMP11x MIT](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/LICENSE) with notices, [scope](../reports/prompt_1.md#peer-snapshots) |
| peer-tmp1x2 | YES | YES | YES | — | [TMP1x2 MIT](https://github.com/janhavelka/TMP1x2/blob/0d5b1ab0858db48cb7ce5210097498e2b95461ca/LICENSE) with notices, [scope](../reports/prompt_1.md#peer-snapshots) |
| platformio | YES | YES | UNKNOWN | — | PlatformIO Core 6.1.19, local native and Arduino S3 builds rechecked 2026-12-26 in [stage 57](../reports/prompt_57.md) and 2026-12-27 at `2abb59c` in [stage 19](../reports/prompt_19.md#package-and-target-checks) and `3ddef724` in [stage 67](../reports/prompt_67.md#local-distributions). [Stage 67](../reports/prompt_67.md#package-reproduction) repeated the isolated native and Arduino S3 links with the documentation edits over `b688e9b6`. [Stage 21](../reports/prompt_21.md#package-and-target-checks) repeated both at `aedfa653` and with the documentation edits over `6e87af23` on 2026-12-27. [Stage 67](../reports/prompt_67.md#distribution-retest) retested the native and S3 clients with the writer repair over `fd87b4fa`. [Stage 40](../reports/prompt_40.md#target-builds) passed native 6.1.19 reader checks on 2026-12-27. Arduino S3 failed in the provider. |
| reference-reader | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Named reader and version |
| remote-ci | UNKNOWN | UNKNOWN | UNKNOWN | — | Repository Actions workflow |
| target-sdk | YES | YES | UNKNOWN | — | ESP-IDF v6.1.1 at 051e4c4eb20346e043cdd47bc388fde75ff8af63, local S2, S3, P4 and S31 links rechecked 2026-12-26 in [stage 57](../reports/prompt_57.md). [Stage 74](../reports/prompt_74.md#phase-d-acceptance) used the RV32 and Xtensa S3 toolchains for scalar tests. [Stage 19](../reports/prompt_19.md#package-and-target-checks) linked both clients on all four targets at `2abb59c` on 2026-12-27. [Stage 67](../reports/prompt_67.md#local-distributions) repeated all eight links at `3ddef724`. [Stage 20](../reports/prompt_20.md#package-and-target-checks) linked raw and polynomial clients on all four targets at `4c17f41` on 2026-12-27. [Stage 67](../reports/prompt_67.md#package-reproduction) linked raw, table and polynomial clients on all four targets with the documentation edits over `b688e9b6`. [Stage 21](../reports/prompt_21.md#package-and-target-checks) linked raw and frequency clients on all four targets at `aedfa653` and with the documentation edits over `6e87af23` on 2026-12-27. [Stage 67](../reports/prompt_67.md#distribution-retest) retested raw, table, polynomial and frequency clients on all four targets with the writer repair over `fd87b4fa`. [Stage 40](../reports/prompt_40.md#target-builds) verified component packing on 2026-12-27. All four IDF reader builds failed in the provider. |
| tdl-files | YES | YES | YES | YES | Reviewed and permitted definitions for stage 23, [original MIT user TDL v1](../../tests/fixtures/tdl-user-v1.json) and [independent trees, errors and reproduction](../reports/inputs/tdl-user-v1.md), plus [MIT controls and units v1](../../tests/fixtures/tdl-controls-v1.json) and [reviewed trees and failures](../reports/inputs/tdl-controls-v1.md). IEEE 1451.4-2004 base edition, corrections unverified. Both recipes reproduced at `80aca1ad` and `0e509731`. Stage 24 covers the six MIT sources and derived tables in the [branch worksheet](../reports/inputs/tdl-branches-v1.md). Reproduced all three recipes at `8d9b3de1`, `a5371d3c` and `57b476d5`. Excludes kit files and third-party definitions. |
| template-editors | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Two independent editors for selected members |
| tooling-tmp11x | YES | YES | YES | — | [TMP11x MIT](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/LICENSE) with notices, [scope](../reports/prompt_2.md#tooling-comparisons) |
| tooling-tmp1x2 | YES | YES | YES | — | [TMP1x2 MIT](https://github.com/janhavelka/TMP1x2/blob/0d5b1ab0858db48cb7ce5210097498e2b95461ca/LICENSE) with notices, [scope](../reports/prompt_2.md#tooling-comparisons) |
| virtual-container | UNKNOWN | UNKNOWN | UNKNOWN | UNKNOWN | Named specification and sample |
