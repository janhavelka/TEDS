# Prompt 44 — Review physical mappings and optional dependency isolation

| Field | Value |
| --- | --- |
| Stage | 44 |
| Status | COMPLETE |
| Revision | 8a411681d3481e6a78debc151547840862fbde42 |
| Outputs | `audit-storage` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Reopened on 2027-01-01 for [stage 38](prompt_38.md). The previous
scope excluded ISO raw operations. Its acceptance and reviews below
apply only to the recorded revisions.

### Paired storage acceptance, phase d, 2027-01-02

**The audit passed for offline storage and simulated ordinary reads.**
Clean acceptance receipt `20270102-115204-acceptance-41128` passed 9/9
checks on synchronized `8a411681`. Release CTest passed 67/67. The offline
example, whitespace, eligibility, repository validation (6,287 links),
822 prompt checks and repository regressions passed. The title and three
paths match request `20270102-112205`. This receipt predates the closure
update. Remote CI is deferred until promptset end.

Rechecked all 13 prompts, eight subject reports, nine verified portions,
seven clean producer receipts and both check digests. [39](prompt_39.md)
and [43](prompt_43.md) supply the prerequisites. No alternative or template
handoff applies. [35](prompt_35.md) contributes raw and logical files.
[40](prompt_40.md) contributes host reads only. The [five exclusions](#remaining-evidence)
have no delivered portions.

~~~audit-scope
{
  "subjects": {
    "35": {"revision": "1ba5b793d2022ba90760295c84c6a55369ca2f2d", "sha256": "e7789698e7548d21574701e854301e8bcc8bd817cb2d8be766efb648487fd29d"},
    "36": {"revision": "08f7e5ba51db95e3d8782c0a0ec83e97616d2ce8", "sha256": "25cc7c2e59b1d29a4175d61bc3a64fde1051a6819bf0eeab7a8e286fb7270d62"},
    "73": {"revision": "fc2e570c678d0318569830d03ed5b1ff09880adc", "sha256": "0b0a639015dd2e6b944b650156204198b714b0e15595ca12878f0868c22f1b83"},
    "37": {"revision": "93ae5cf0ac11bce7e865bfc6c2697accb409e518", "sha256": "800858d1b7fae958a7d916aebb2b717a190d2bff14c5e7001a818198879d2e02"},
    "38": {"revision": "73436593e347293f7a69089d24ca4978a5d24567", "sha256": "6d7bcdcc487e9f1272e6607232688d6229888e6bcd9324d2f41308f02adb6e17"},
    "39": {"revision": "d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972", "sha256": "0a5683b94183b3382d41112242d2710e8526e87fd4da5c4ba54b44263aa63c74"},
    "40": {"revision": "daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34", "sha256": "3b8a98eff6758b0a434d0264c2b7e23cdd4b247772f7dd224a0329d08e225b5f"},
    "43": {"revision": "7603b20da165f0a40ee17f3271726a1514db81c6", "sha256": "216741e234f8c1b55cc8414a0f2e1d465b7ed144c4962082b8e8879a04ee0b24"}
  },
  "checks": {
    "storage-contract": {"result": "PASS", "path": "tests/test_storage_routes.cpp", "sha256": "16033822a0e6df489b557f5fd303a84ab7441f109ca99ae6d3daeac4a9d186d0"},
    "raw-inspector": {"result": "PASS", "path": "tests/test_inspector.py", "sha256": "b37c6c95a7ca0c827a961139fd08c20a1c701c3a702fef1fc55a398a056acea2"}
  },
  "exclusions": [68, 72, 41, 42, 69],
  "gaps": [
    "Named containers, live register and multi-node acquisition, beta, unlocked-register mapping, draft bodies and unpaired ISO operations remain open.",
    "Stage 40 host reads passed on the test bus. ESP builds fail at the pinned provider. No maintenance, durable transaction or hardware verdict.",
    "POSIX-only file cases remain open. Remote CI is deferred by the owner until promptset end."
  ]
}
~~~

Rechecked both base editions and the [paired locators](inputs/iso-mixed-v1.md#editions-and-scope)
with PyMuPDF 1.27.2.2, including the [IEEE node, register and draft
references](#node-replay-phase-b-2026-12-31). Corrections remain unverified.
Reproduced both independent prefixes, six cuts and 512 single-bit
failures, both node lists, the separate selection, six draft pairs and
29 suffixes. Both register sources and four image digests matched.

Repeated the [phase b builds and commands](#storage-and-inspector-results)
in fresh directories under `44d-115204` with the same tools. The
[raw-only builds](prompt_38.md#focused-checks) passed boundaries, reader
and all four replay cases.

- **storage-contract PASS.** Provider 8/8, reader 20/20 including provider
  configuration and bench selection, region 5/5, i686 Release 7/7 and
  x86-64 ASan/UBSan 7/7. Both simulated devices preserved the previous
  capture on late cancellation. All 12 ordinary dumps retained their
  original bytes through 72 exports per source. For intact dumps the
  direct, saved and captured prefixes agreed at 64, 73 and 74 bits
  under both tags. Final-page damage blocked mapping at bit 768 or
  3840. IEEE capacity stayed at 992 or 3968 bits. File interpretation
  and bound planning returned `UnsupportedEdition` for ISO and preserved
  all outputs. The separate ISO raw call used the saved bytes.
  All 30,720 single-bit changes
  across both tags failed at the affected page and preserved the
  original, prior view and destination.
- Repeated the [node comparisons](#node-comparisons) and 22 exports.
  Both 312-bit register images and inverse pages matched. Two crossed
  pairs and 640 bit flips failed. Only eight of 263,169 observation
  pairs allowed assembly and planning. The register guide and 414
  bridge combinations plus limits and invalid cases passed.
- **raw-inspector PASS.** Both command suites, 192 short draft limits,
  60 paired inspections and ten exact exports passed per build. All
  30 ISO selections per build stopped before reporting fields or
  capacity. The isolated inspector passed 71 file, 27 selection and
  40 cross-layout cases. The separate port snapshot test passed.
- **Isolation PASS.** Verified 152 host archive members and built the
  inspector from the 146 files outside adapters. All three header
  sets and five clients passed, including 220 owner failures. Ninja
  dependencies, link lines and `nm` confirmed the [previous isolation
  results](#focused-results). Doxygen 1.13.2, host runner and generated
  version checks passed.

All 16 [comparison files](../prompts/SOURCE_MAP.md) and four MIT notices
were accessible. The [difference counts](#focused-verification) held.
OneWireEEPROM local origin/main `b5eb10b3` retains the typed maximum.
All 65 files used for simulation matched `3085b322077fffb498471c98f0ff61a98af99f34`.
The five saved ESP failures still apply to that pin. No newer provider
was qualified.

### Paired storage review, phase c, 2027-01-02

**storage-contract and raw-inspector passed** at synchronized
`820a09fc`. The five paths and title match request `20270102-110704`.
Receipt `20270102-111845-native-50284` passed 8/8 checks including 67
native tests on the working changes over `ef9c77c1`. Clean acceptance
remains with phase d.

Rechecked the 13 subjects, eight report digests, nine verified portions,
seven clean producer receipts and both check digests against the proposed
scope. The [five exclusions](#remaining-evidence) stand. Repeated the
[base edition and fixture checks](#paired-storage-replay-phase-b-2027-01-02)
with PyMuPDF 1.27.2.2, including both independent prefixes, six cuts,
512 single-bit failures, node and draft worksheets and register digests.
All 16 comparison paths and four licenses were accessible. Local
OneWireEEPROM origin/main at `fb009489` retains the typed maximum.
All 65 files used for simulation match `3085b322`. The five saved ESP
failures still apply to that pin.

A fresh Ninja configure stalled at the compiler ABI probe. CTest could
not create logs in the previous build and Python could not write to its
temporary test directory. Used a separate directory `44c-112205` and
the matching [phase b builds](#storage-and-inspector-results).

- Rebuilt both route callers and both inspectors directly with GNU
  15.1.0 using the Release flags, includes and archives from
  `ninja -C BUILD -t commands TARGET`. Rechecked all 146 isolated files.
  Both routes passed. Each of the [four faults](#paired-replay-reviews-phase-b-2027-01-02)
  failed at the retained-byte or export assertion as expected.
- Ran the matching executables from CTestTestfile.cmake directly.
  Provider 8/8, region 5/5, reader 16/16, i686 and ASan/UBSan 6/6
  each passed, including fake owner and simulated driver failures.
  The provider configuration and bench selection CMake scripts retain
  phase b evidence only. Rechecked Ninja dependencies, link lines and
  symbols and reran all 30,720 single-bit failures.
- Called `exercise(executable, directory)` from test_inspector.py and
  test_draft_inspector.py in separate writable directories. Both suites
  passed on both builds, as did 60 paired inspections and ten exact
  exports per build. All 30 ISO inspections per build stopped at mapping.

### Paired storage replay, phase b, 2027-01-02

**Both focused checks passed** on the working changes over synchronized
`ef9c77c1`. The [route test](../../tests/test_storage_routes.cpp) and
[fixture notes](../../tests/README.md#optional-region-contract) extend the previous
audit. Production code is unchanged. The stage 38 closure matched the
three paths and title in request `20270102-103704`. Its clean receipt
`20270102-103704-acceptance-46200` covers `73436593` only.

Checked all 13 subject prompts, eight reports, nine verified portions
and seven clean producer receipts. The [previous subjects](#node-replay-phase-b-2026-12-31)
retain their scope. The two prerequisites are [39](prompt_39.md) at
`d2dc4c1d` and [43](prompt_43.md) at `7603b20d`. No alternative or
template handoff applies. [40](prompt_40.md) contributes host reads only.
Its adapter and tests match `ea347de9`. The file helper, inspector,
region and driver paths are unchanged since `a6a94ce2`. Stage 38 changed
ordinary page and Basic dispatch. Rechecked its files at `73436593`,
the [stage 8](prompt_8.md) report digest `7ebd9df2`, three subjects
and three checks. The proposed scope passed `check_audit` for both
checks with [68, 72, 41, 42 and 69 excluded](#remaining-evidence).

Verified the IEEE 1451.4-2004 imprint of 14 December 2004 and the
ISO/IEC/IEEE 21451-4:2010 first edition dated 2010-05-15 internally
with PyMuPDF 1.27.2.2. Checked 5.1.1–2 Tables 2–3, 6.2.2, 6.3.1
Table 4, 6.5 Figure 7, 7.2.1–2 and A.1 Table A.1 in both editions.
Rechecked the IEEE [node and draft](#node-replay-phase-b-2026-12-31)
and [register](#scope-and-inputs) locators. Corrections remain unverified.
Python 3.12.10 reproduced the [paired worksheet](inputs/iso-mixed-v1.md)
(`df85d61d`) by shifted addition and low-first concatenation, including
all six cuts and 512 single-bit checksum failures. The two sums of
1137 and 1075 require check bytes 8F and CD. These are synthetic inputs.

#### Storage and inspector results

Used fresh builds under `44b-110704` with the [commands and versions](#reproduction),
[additional targets](#focused-results), [draft commands](#results-on-the-committed-cli)
and [node filters](#focused-verification). Repeated the
[raw builds](prompt_38.md#focused-checks) for boundaries, reader and
the four-case replay without templates. All passed.

- **storage-contract PASS.** Provider tests passed 8/8. After the
  [export repair](#paired-replay-reviews-phase-b-2027-01-02) the reader
  passed 20/20, region 5/5, i686 7/7 and x86-64 ASan/UBSan 7/7.
  For each first page (01, 8F or CD), use the same zero middle pages
  and FF final page. Replay 128 and 512 bytes intact and with the last
  byte changed from 01 to 02. The fake owner and simulated DS2431 A2+
  and original DS24B33 returned the original physical bytes. Late
  cancellation preserved the previous capture after both full reads.
  The region owner publishes only after matching reads, cleanup and
  final checks. The caller maps with `decodePagedImage`. No template
  dispatch, programming or lock command was reachable from these reads.
- Under each tag RAM, saved and captured payloads agreed. At 64 bits
  inspection ended after Basic. At 73 it failed at bit 66, field 6.
  At 74 the raw IDs were 25, 30 and 31. IEEE plans retained 992 or
  3968 bits. ISO file interpretation and bound planning returned
  `UnsupportedEdition` with all outputs preserved. The separate raw call
  took the original file bytes with the same ISO tag. Final-page damage
  withheld the logical image at bit 768 or 3840. All 72 ordinary exports
  per source matched. A separate installed-core caller flipped every
  bit of each intact dump individually under each tag. All 30,720 calls
  returned checksum failure at the affected page start and preserved
  the input, prior view and destination.
- Reproduced the [node worksheet](inputs/node-list-v1.md) and both
  730-bit cases. Repeated the [RAM and file comparisons](#node-comparisons)
  for 1198, 1198 and 496 bits, including 22 exports, stale bindings and
  truncation after planning. Verified [both register sources and four
  image digests](inputs/ds2430a-v1.md). Both 312-bit images and inverse
  pages matched. Two crossed pairs and 640 bit flips failed. Only eight
  of 263,169 observation pairs allowed assembly and planning. The register
  guide and 414 bridge combinations plus limits and invalid cases passed.
- **raw-inspector PASS.** Reproduced the [six draft pairs and 29
  suffixes](inputs/draft-records-v1.md#independent-reproduction).
  Both command suites, 192 short draft limits and the following 60
  inspections and ten exports passed per build. For each worksheet
  origin use its ten logical bytes and both intact and damaged sizes.
  Inspect at 64, 73 and 74 bits under both tags. All 30 ISO calls exited
  4 at mapping with unchecked integrity and no fields or capacity.
  IEEE returned the expected values, truncation or checksum failure.
  The isolated executable also passed 71 file, 27 selection and 40
  cross-layout cases. [Port snapshot](prompt_60.md) passed separately
  with the [reader build command](#node-review-phase-c-2026-12-31).
- **Isolation PASS.** Verified 152 host archive members. Built the
  inspector from the 146 files outside adapters. All three header sets
  and five clients passed, including 220 owner failures. Ninja dependencies,
  link lines and `nm` confirmed the [same isolation](#focused-results).
  The 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
  notices gave the [same difference counts](#focused-verification).
  OneWireEEPROM local origin/main advanced to `e05c65dc`. All 65 files
  of the separate export still match `3085b322077fffb498471c98f0ff61a98af99f34`.
  The five existing target logs retain the [stage 40 failure](#remaining-evidence).
  Doxygen 1.13.2, host runner and generated version checks passed.

### Node acceptance, phase d, 2026-12-31

**The storage audit passed for the available offline and simulated paths.**
Clean receipt `20261231-080112-acceptance-63312` passed 9/9 checks on
synchronized `a6a94ce2`, including 67 native tests, the offline example,
repository checks and both Python regression suites. The title and five
paths matched request `20261231-075204`. The earlier native receipt
`20261231-080007-native-31456` passed 8/8 on the edits over `2a8bedb9`.

Rechecked the 13 prompts, seven reports, eight verified portions and
six clean producer receipts. The [six exclusions](#remaining-evidence)
have no delivered portions. Stages 39 and 43 supply the required
handoffs. No alternative or template rows apply. The 16 comparison
paths, four licenses and local upstream differences matched the
[phase b comparison](#focused-verification). All 65 files of the separate
OneWireEEPROM export matched `3085b322077fffb498471c98f0ff61a98af99f34`.
The five saved target logs still show the stage 40 compile failure.

PyMuPDF 1.27.2.2 confirmed the IEEE 1451.4-2004 base edition, imprint
and [node, register and draft locators](#node-replay-phase-b-2026-12-31)
for internal review. Corrections remain unverified. Reproduced the
[node worksheet](inputs/node-list-v1.md), both 730-bit cases and the
[six draft pairs and 29 suffixes](inputs/draft-records-v1.md#independent-reproduction).
Both [register manuals and four image digests](inputs/ds2430a-v1.md) matched.

Repeated the [phase c checks](#node-review-phase-c-2026-12-31) in fresh
directories with the same commands and tools.

- **storage-contract PASS.** Provider 8/8, reader 20/20, region 5/5,
  i686 7/7 and x86-64 ASan/UBSan 7/7. Both 1198-bit assemblies and the
  496-bit subset matched in RAM and files. All 22 physical exports
  matched. The 96 byte faults failed at the expected page and node.
  The worked prefix agreed at 64, 73 and 74 bits across layouts.
  The simulated DS2431 A2+ and original DS24B33 preserved the previous
  capture on late cancellation. Both register images rebuilt exactly.
  The two crossed pairs and 640 bit flips failed. Only eight of 263,169
  observation pairs allowed assembly and planning. The register guide,
  414 bridge combinations, limits and invalid cases passed.
- **raw-inspector PASS.** Both command suites and 192 shorter draft
  limits passed per build. The isolated inspector passed 71 file,
  27 published selection and 40 cross-layout cases. The existing
  port example passed. Stage 60 still owns node snapshot integration.
- **Isolation PASS.** Verified 152 host archive members. Built the
  inspector from the 146 files outside adapters. All three header sets
  matched. Five clients passed, including 220 owner failures. Ninja
  and `nm` confirmed [the earlier linkage results](#focused-results).
  Doxygen 1.13.2, host runner and generated version checks passed.

### Node review, phase c, 2026-12-31

**Both focused checks passed** at `2a8bedb9` and the affected suites
passed again with the [test repairs](#independent-node-reviews-phase-c-2026-12-31).
The wrapper synchronized the title and five paths in request
`20261231-073704`. Native receipt `20261231-074650-native-53012` passed
8/8 checks including 67 tests on the phase b edits over `d0bcf967`.
Clean acceptance of the repaired test remains pending.

Rechecked all 13 prompts, seven subject reports, eight portion digests
and six clean producer receipts. The proposed scope passed `check_audit`
with both check digests and the same [six exclusions](#remaining-evidence).
39 and 43 supply the required paths. No alternative or template rows
apply. The [comparison pins](../prompts/SOURCE_MAP.md), four licenses
and upstream differences matched [phase b](#focused-verification).
All 65 files of the separate provider export matched `3085b322`.
The five historical stage 40 target logs still show the same failure.

PyMuPDF 1.27.2.2 confirmed the IEEE 1451.4-2004 base edition, imprint
and [phase b locators](#node-replay-phase-b-2026-12-31) for internal
review. Corrections remain unverified. Reproduced the [node worksheet](inputs/node-list-v1.md),
six [draft pairs and 29 suffixes](inputs/draft-records-v1.md#independent-reproduction)
and both worked lists. Verified both [register manuals and four image digests](inputs/ds2430a-v1.md).

Repeated the [focused builds](#focused-verification) in fresh directories
with the same options. Built `teds_port_tests` before running
`ctest --test-dir B -R '^teds_port_snapshot$' --output-on-failure --no-tests=error`.

- **storage-contract PASS.** Provider 8/8. Reader 20/20, region 5/5,
  i686 7/7 and x86-64 ASan/UBSan 7/7 before and after the test changes.
  The isolated caller repeated the [node comparisons](#node-comparisons).
  Both 1198-bit lists and the 496-bit subset matched in RAM and files.
  All 22 physical exports matched. Stale L or S, the 96 byte faults
  and truncation after planning prevented assembly. Both simulated
  ordinary profiles preserved the prior capture on late cancellation.
  Both register images rebuilt exactly. The crossed pairs and 640 bit
  flips failed. Eight of 263,169 observation pairs permitted assembly
  and planning. The register guide and 414 bridge combinations plus
  limits and invalid cases passed.
- **raw-inspector PASS.** Both command suites and all 192 shorter
  draft limits passed per build. The isolated inspector passed 71 file,
  27 published selection and 40 cross-layout cases. The existing port
  example passed. Stage 60 still owns node snapshot integration.
- **Isolation PASS.** Verified 152 host archive members and built the
  inspector from the 146 files outside adapters. All three header sets
  and five clients passed, including 220 owner failures. Ninja and
  `nm` confirmed [the earlier linkage results](#focused-results).
  Doxygen 1.13.2, host runner and generated version checks passed.
  Remote CI remains deferred until promptset end.

### Node replay, phase b, 2026-12-31

**Both focused checks passed** on the working changes over synchronized
`d0bcf967`. The only executable change is the [storage route test](../../tests/test_storage_routes.cpp).
The stage 37 closure commit matched the three documentation paths in
request `20261231-071341`. Its clean acceptance receipt covers
`93ae5cf0`. Review of the new test and clean acceptance remain pending.

Checked the 13 subject prompts, seven reports and eight portion digests.
The [six earlier subjects](#current-subjects-and-inputs) retain their
scope. [37](prompt_37.md) adds ordinary offline nodes. Its header,
implementation, caller and fixture match `93ae5cf0`. Rechecked the
six clean producer receipts and the [stage 40 host changes](prompt_40.md)
at `ea347de9`. The proposed scope passed `check_audit` for both checks,
with 38, 68, 72, 41, 42 and 69 [excluded](#remaining-evidence).
39 and 43 supply the required handoffs. No alternative or template rows apply.

PyMuPDF 1.27.2.2 verified the IEEE 1451.4-2004 base edition and
14 December imprint for internal review. Checked 4.1, 4.2.2, 5.1–5.2,
5.4, 6.2–6.4, Table 4 and Figures 2, 5 and 6 (pp. 7–20), the
[register and prefix references](#scope-and-inputs), 7.2.6 Table 5
and informative Annex I p. 378. Corrections remain unverified.
Python 3.12.10 reproduced the [node worksheet](inputs/node-list-v1.md)
by polynomial division, page sums, ROM lookup and low-first slicing.
It also reproduced the [draft pairs and suffixes](inputs/draft-records-v1.md#independent-reproduction)
and verified both [register sources](inputs/ds2430a-v1.md) and four image digests.

#### Node comparisons

Applied D035, D036 and D114. Compared the [registered cases](../../tests/test_node_image.cpp)
in RAM and through a temporary caller linked to the isolated installed
core and RawFile. Save each observation separately, read it as opaque
and repeat assembly with the original bindings. Compare with the
worksheet bytes and a separately saved logical file at 64, 73, 74 and
the full mapped bit count. All 22 physical exports matched, including
unrelated devices. After planning, remove one byte or one page from
the final selected capture. Assembly from both sources returned
`Truncated` at observation 1 (D) or 3 (X) with zero counts and unchanged
output. Replacing the list or skipped generation alone also failed.

| Input | Checked bytes | Mapped bits | Result |
| --- | ---: | ---: | --- |
| A B C D | 224 | 1198 | 280 list bits, five spans ending in `0xb67d` |
| S A B C D | 256 | 1198 | 344 list bits, same output, no S or list tail |
| X pages 0 and 2 | 64 of 96 | 496 | Physical starts 8 and 520 under Non1451_4 only |

At 64 bits each stopped after Basic. Longer views stopped at bit 66
with selector 1 for both lists and 3 for X. All 96 byte corruptions
of D's last page, the second list page and S failed with physical
coordinates. The [additional worked cases](../../tests/README.md)
use shorter lists with and without S to carry the ordinary replay's
prefix. Their three spans give 730 bits from 128 or 160 physical
bytes. The last set bit is at 729. Both retained the 64-bit Basic
stop, truncation at bit 66 for 73 bits and raw ID 25 at 74 bits.

#### Focused verification

Repeated the [host commands](#results-on-the-committed-cli) in fresh
builds with the same tools and options. Add target `teds_node_tests`
and CTest `teds_node_image` to each TEDS filter. Compared all 16
[pinned files](../prompts/SOURCE_MAP.md) and four MIT notices.
Against local origin/main the differing path counts were AT21CS11
3 at `4f5e20ce`, TMP1x2 0 at `04c73cdd`, TMP11x 4 at `49b8fb55`
and OneWireEEPROM 3 at `a3028803`. All 65 files of the separate
provider export matched `3085b322077fffb498471c98f0ff61a98af99f34`.
The five saved target logs still show the [compile failure](#remaining-evidence).

- **storage-contract PASS.** Provider 8/8, reader 20/20, region 5/5,
  i686 7/7 and x86-64 ASan/UBSan 7/7. Ordinary captures retained 992
  and 3968 bits. Last-page damage stopped at bit 768 or 3840. Both
  simulated profiles preserved the prior capture on late cancellation.
  Register images gave 312 bits each. Crossed pairs and 640 bit flips
  failed. Only eight of 263,169 observation pairs permitted assembly
  and planning. The register guide and 414 bridge combinations plus
  limits and invalid cases passed.
- **raw-inspector PASS.** Both command suites and all 192 shorter
  draft limits passed in each build. The isolated inspector passed
  71 file, 27 published selection and 40 cross-layout cases. The
  first separate snapshot run lacked the owner executable. Built
  `teds_port_tests` in the reader tree and reran `teds_port_snapshot`
  successfully. This covers the existing port example only.
- **Isolation PASS.** Verified 152 host archive members. Built the
  inspector from the 146 files outside adapters. Compared 28 core
  headers and 30 per optional install. Five clients passed including
  220 owner failures. Ninja dependencies and link lines plus `nm`
  confirmed the [same isolation](#focused-results). Doxygen 1.13.2,
  host runner and generated version checks passed. Remote CI is deferred.

### Storage acceptance, phase d, 2026-12-30

**The available storage paths passed both audit checks at `0c123669`.**
The wrapper synchronized the three paths from request `20261230-093705`.
Documentation receipt `20261230-094217-docs-74244` passed 7/7 over
`edeead00`. Clean acceptance `20261230-094653-acceptance-73340` passed
9/9 on the synchronized commit, including 66 native tests, the offline
example, repository checks and both Python regression suites.

Rechecked the [six subject reports](#current-subjects-and-inputs),
seven verified portions, five clean producer receipts and seven
[exclusions](#remaining-evidence). Stages 39 and 43 supply the required
handoffs. No alternative or template rows apply. The 16 comparison paths
and four licenses gave the [same results](#scope-of-this-replay).
All 65 files in the separate OneWireEEPROM export matched
`3085b322077fffb498471c98f0ff61a98af99f34`. The stage 40 verdict covers
host reads only. The five existing ESP logs still show the failure at
Transport.cpp:566.

Reopened IEEE 1451.4-2004 in PyMuPDF 1.27.2.2. Verified the imprint,
[storage locators](#scope-and-inputs), 7.2.6 Table 5 and informative
Annex I p. 378. Corrections remain unverified. Reproduced the six
[draft pairs and 29 suffixes](inputs/draft-records-v1.md#independent-reproduction)
and verified both manual and four [image digests](inputs/ds2430a-v1.md).

Repeated the [focused checks](#integrated-storage-review-phase-c-2026-12-30)
in fresh builds with the [same options](#results-on-the-committed-cli).

- **storage-contract PASS.** Provider 8/8, reader 19/19, region 4/4,
  i686 6/6 and x86-64 ASan/UBSan 6/6. Direct, saved and captured
  prefixes agreed at 64, 73 and 74 bits. The simulated DS2431 A2+
  and original DS24B33 preserved the prior capture on late cancellation.
  Both saved register images rebuilt exactly. Both crossed pairs and
  640 single-bit changes were rejected. Eight of 263,169 observation
  pairs permitted assembly and planning. The register guide and 414
  bridge combinations plus limits and invalid cases passed.
- **raw-inspector PASS.** Both command suites passed with and without
  the provider. Each build rejected all 192 shorter draft limits with
  the expected coordinates and no raw fields. The isolated inspector
  passed 71 file, 27 published selection and 40 cross-layout cases.
  The provider build also passed `teds_port_snapshot`.
- **Isolation PASS.** Verified 150 host archive members and built the
  inspector from the 144 files outside adapters. All three header sets
  matched. Five clients passed, including 220 injected owner failures.
  Doxygen, host runner and version checks passed.

See the [preceding scope](https://github.com/janhavelka/TEDS/blob/7f1cc97adcfa2e6d79c83fb7de185a982c7247a0/docs/reports/prompt_44.md) for the historical audit.

### Integrated storage review, phase c, 2026-12-30

**Both checks passed at `edeead00`.** The wrapper synchronized the
three requested paths from `20261230-091345`. Documentation receipt
`20261230-092111-docs-59096` passed 7/7 over `121f0397`. Clean acceptance
of this review remains pending.

Rechecked the [six subject reports](#current-subjects-and-inputs),
seven portion digests and five clean producer receipts. The proposed
scope passed `check_audit` with the same seven exclusions. Stages 39
and 43 supply the required paths. No alternative or template rows apply.
Rechecked the 16 comparison paths and four licenses. All 65 files in the
separate driver export matched `3085b322`. The five existing target logs
still show the [stage 40 failure](#remaining-evidence).

With PyMuPDF 1.27.2.2, verified the IEEE 1451.4-2004 imprint and
[storage locators](#scope-and-inputs), 7.2.6 Table 5 and informative
Annex I p. 378. Corrections remain unverified. Reproduced the
[draft worksheet](inputs/draft-records-v1.md#independent-reproduction)
and checked both manuals and all four [image digests](inputs/ds2430a-v1.md).

Repeated the [phase b builds and checks](#results-on-the-committed-cli)
in fresh directories with the same tools and options.

- **storage-contract PASS.** Provider 8/8, reader 19/19, region 4/4,
  i686 6/6 and ASan/UBSan 6/6. Direct, saved and captured prefixes
  agreed at 64, 73 and 74 bits. The two simulated profiles retained
  the prior capture on late cancellation. Both saved register images
  rebuilt exactly. The mapper rejected both crossed pairs and all 640
  bit flips. Only eight of 263,169 observation pairs allowed assembly
  and planning.
  The register guide and independent bridge worksheet passed.
- **raw-inspector PASS.** Both CLI suites passed with and without the
  provider. The provider build also passed `teds_port_snapshot`.
  In each inspector the asymmetric sample passed both full framings.
  Omitting the layout gave exit 2. All 192 shorter limits gave exit 3
  at the expected field or preamble, without raw fields. The isolated
  build passed 71 file, 27 published selection and 40 cross-layout cases.
- **Isolation PASS.** Checked 150 archive members, the 144-file build
  without adapters, all three header sets and five clients including
  220 fake-owner failures. Doxygen, host runner and version checks passed.

### Integrated storage replay, phase b, 2026-12-30

**Both local audit checks passed at `121f0397`.** The committed draft CLI
and the published reader kept their separate interpretations. The fake
owner and the simulated DS2431 A2+ and original DS24B33 preserved the
prior capture on late cancellation. Independent review of the full
change and clean acceptance remain pending.

The wrapper synchronized the title and 11 paths from request
`20261230-090342`. Native receipt `20261230-091135-native-28744` passed
8/8 checks including 66 tests on the edits over `66bdcce5`. The results
below come from fresh focused builds on the committed revision.

The [draft command suite](../../tests/test_draft_inspector.py) passed
with SHA-256 `0b428b44d6ab0899ef6a7d0b821b18ebf5bc1fdab80ba72acd406932246748fc`.

#### Current subjects and inputs

The proposed audit scope passed `check_audit` for six reports, seven
verified portions and both minimum checks. Checked the five clean
producer receipts for [35](prompt_35.md), [36](prompt_36.md),
[73](prompt_73.md), [39](prompt_39.md) and [43](prompt_43.md).
Only raw files qualify for 35. [40](prompt_40.md) contributes host
reads only. Its reader, provider selection and tests match `ea347de9`.
The [earlier comparison](#scope-of-this-replay) still applies except
that inspect.cpp now selects draft Basic explicitly. The published CLI
test matches `7603b20d`. The required handoffs are 39 and 43. There
are no alternatives or template rows. Excluded 37, 38, 68, 72, 41, 42
and 69 for the [remaining gaps](#remaining-evidence).

Rechecked the 16 comparison paths, four licenses and the same local
upstream differences as in the [file replay](#scope-of-this-replay).
All 65 files in the separate OneWireEEPROM export matched
`3085b322077fffb498471c98f0ff61a98af99f34`. The five existing ESP logs
still show the failure at Transport.cpp:566. No new target build.

Reopened IEEE 1451.4-2004 with PyMuPDF 1.27.2.2 at the [storage
locators](#scope-and-inputs), 7.2.6 Table 5 and informative Annex I
p. 378. Corrections remain unverified. Reproduced the [draft worksheet](inputs/draft-records-v1.md)
and verified both manual and four image digests for the [two saved
observations](inputs/ds2430a-v1.md). Retained raw FC and reader flag 1
separately. No hardware observation or editor exchange.

#### Results on the committed CLI

Used the [reproduction commands](#reproduction), [register additions](#focused-results)
and tool versions recorded there. For the reader also build
`teds_draft_tests` and include `draft_basic|draft_inspector` in the
`teds_` test filter. Run `python -B tests/test_draft_inspector.py EXE`
alongside the published command suite on the isolated inspector.

- **storage-contract PASS.** Provider 8/8, reader 19/19, region 4/4,
  i686 Release 6/6 and x86-64 ASan/UBSan 6/6. The [common replay](../../tests/test_storage_routes.cpp)
  agreed at 64 bits, truncated at bit 66 for a 73-bit limit and
  returned raw ID 25 at 74. Capacities stayed at 312, 992 and 3968
  bits. Damage stopped mapping at physical bits 0, 768 and 3840.
  The two saved observations yielded exact 39-byte results and original
  pages. Both crossed pairs and 640 single-bit changes failed. Of
  263,169 status pairs only eight permitted assembly and planning.
  The register guide and 414 bridge worksheet combinations plus limits
  and invalid cases passed.
- **raw-inspector PASS.** Both command suites passed with and without
  the provider. Repeated the 71 file cases, 27 published no-fallback
  cases and 40 cross-layout commands. The six draft pairs and 29
  suffixes retained their selected meaning and opaque tails. All 192
  shorter limits in the [draft CLI replay](#draft-cli-phase-b-2026-12-30)
  returned exit 3 with the expected coordinates and no raw fields.
- **Native isolation PASS.** Verified 150 host archive members. Built
  the inspector from the 144 files outside adapters. Compared 27 core
  headers and 29 headers in each optional install. Five clients passed,
  including 220 injected owner failures. Ninja showed one core per
  checked executable. Doxygen 1.13.2, `python -B tests/test_host_runner.py`
  and `python -B scripts/generate_version.py --check` passed.

### Draft CLI, phase b, 2026-12-30

**The inspector now accepts explicit draft 0.9 selection.** The
[retest](#draft-cli-review-phase-b-2026-12-30) covers the working
changes over `66bdcce5`. The full storage audit has yet to run on
these changes. The wrapper synchronized the previous
three paths from request `20261230-085204`. Receipt
`20261230-085802-docs-64152` passed 7/7 over `86eb037b` and predates
this fix. No new acceptance, hardware or remote CI result.

The [inspector](../../examples/host/inspect.cpp) takes `--draft 0.9`
and `--framing preamble` or `--framing slice` on logical files only
(D050, D074, D113). It passes the original bytes and selected bit
limit to inspectDraftBasic once. It uses no register mapper or
published edition on that path. The [example and exits](../../examples/README.md#draft-09-basic-from-a-logical-file)
document the JSON fields and rejection of conflicting selections.

The local proof covers the new command suite. The refreshed
[host-inspector digest](../../data/evidence.json) covers the existing
2004 prefix regression only. Validated 416 register entries and rechecked
the seven producer portion digests from the [file replay](#scope-of-this-replay).

Reopened the IEEE 1451.4-2004 base edition with PyMuPDF 1.27.2.2
and checked the [storage locators](#scope-and-inputs), 7.2.6 Table 5
and informative Annex I p. 378. Corrections remain unverified.
Python 3.12.10 reproduced the [independent worksheet](inputs/draft-records-v1.md#independent-reproduction)
before the change. Both framings matched all six raw tuples and
left all 29 suffixes opaque. The published reader retained the
14-bit preamble stop and 74-bit ID stop. Both one-bit tails gave
exit 4. Exact export retained the full suffix after limited inspection.
Beta remained unsupported. A damaged preamble returned Malformed
at bit zero without fields.

Using the [earlier flags and tools](#focused-host-checks) with tests
enabled and the adapter disabled, ran the following in a fresh build.

~~~powershell
cmake --build $out --target teds_inspect teds_draft_tests teds_register_tests teds_port_tests --parallel 4
ctest --test-dir $out -R '^teds_(draft_inspector|inspector|draft_basic|application_register|port_snapshot)$' --output-on-failure --no-tests=error
~~~

All five passed after the [JSON fix](#draft-cli-review-phase-b-2026-12-30).
Copied the 144 files outside adapters from the library.json export
list. Built teds_inspect alone from that copy with tests off. Both
Python command suites and the documented example passed. On the
asymmetric pair, ran every shorter limit (0–63 for slice, 0–127 for
preamble). All 192 returned exit 3 without raw fields. The preamble
truncated at zero without an index. Other offsets matched field starts
0/12/28/33/39 plus the selected origin, with indices 0–4.

Ninja and `nm -C --defined-only` showed one core archive and one
definition of each reader in the inspector. The draft encoder shares
the reader's archive member. The CLI exposes no encode operation.
Linked tests/selection.cpp and examples/consumer/src/main.cpp
separately against the isolated archive with the same warning flags,
C++17, `-O2 -DNDEBUG`, EXPECTED_VERSION from library.json and
`-Wl,-Map=client.map`. Both ran and their maps and symbols excluded
DraftBasic. All three executables excluded driver and adapter symbols.

### Draft file replay, phase b, 2026-12-30

**Draft 0.9 Basic passed through the library. The CLI lacks draft
selection.** At `86eb037b` all 70 saved inputs matched direct inspection
and exported unchanged. The [inspector](../../examples/host/inspect.cpp)
still requires an edition. The [review finding](#draft-file-review-phase-b-2026-12-30)
keeps the audit open. Earlier acceptance covers only the revisions below.

The wrapper synchronized the three stage 73 documents from request
`20261230-083641` at this commit. Its parent `fc2e570c` has the
[stage 73 acceptance](prompt_73.md#phase-d-acceptance-2026-12-30)
receipt. No new acceptance or remote CI result is claimed.

#### Scope of this replay

Checked all seven portion digests across [35](prompt_35.md),
[36](prompt_36.md), [73](prompt_73.md), [39](prompt_39.md),
[40](prompt_40.md) and [43](prompt_43.md). The [earlier comparison](#scope-and-inputs)
still applies to RawFile, Region.cpp, Reader and the projection caller.
StorageImage.h now imports DraftRevision from DraftBasic.h, which
adds Beta. StorageImage.cpp and the register suite match `08f7e5ba`.
The draft codec, tests and fixture match `fc2e570c`. Stages 39 and 43
supply the raw prerequisites. No alternative or template gate applies.
The seven other subjects have no reports. See [remaining evidence](#remaining-evidence).

Rechecked the 16 [comparison paths](../prompts/SOURCE_MAP.md) and
four MIT notices. The same paths differ from local origin/main as in
the earlier comparison. OneWireEEPROM origin/main is now `72704bd9`.
The selected provider remains `3085b322`. No provider ran in this slice.

Reopened IEEE 1451.4-2004 internally with PyMuPDF 1.27.2.2. Checked
the imprint and [storage locators](#scope-and-inputs), plus 7.2.6
Table 5 p. 25 and the informative Annex I grid on p. 378. Corrections
remain unverified. Draft 0.9 starts at 0/12/28/33/39 relative to Basic
and ends at 64. Add 64 for the preambled form. The last serial bit is
therefore bit 127. D041, D050, D112 and D113 keep revision, framing,
published edition and register provenance separate. Python 3.12.10
reproduced the [worksheet](inputs/draft-records-v1.md#independent-reproduction)
digest, six field pairs, short limits, overflow values and 29 suffixes.

#### Focused host checks

Used CMake 4.0.1, Ninja 1.12.1 and MinGW GCC 15.1.0 in a fresh build.
The following commands passed with `$out` set to the build directory.

~~~powershell
$flags = '-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake -G Ninja -S . -B $out -DTEDS_BUILD_EXAMPLES=ON -DTEDS_BUILD_TESTS=OFF -DTEDS_BUILD_ONEWIRE_ADAPTER=OFF -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=$flags"
cmake --build $out --target teds_inspect --parallel 4
python -B tests/test_inspector.py "$out/teds_inspect.exe"
$opts = $flags.Split(' ')
foreach ($test in 'draft_basic','application_register') {
    g++ -std=c++17 -O2 -DNDEBUG @opts -Iinclude "tests/test_$test.cpp" "$out/libteds.a" -o "$out/$test.exe"
    & "$out/$test.exe"
}
~~~

Ninja showed one core archive on the inspector link. `nm -C` showed
the published prefix reader and no draft codec, adapter or driver
symbols there. The register test linked assembly without the draft codec.

Two temporary callers used the same compiler flags, the RawFile object
and that archive. To repeat the checks (R004, R007, R011, R024, R025) use
the following inputs and assertions.

- Save each worksheet Basic pair as both 16 bytes and its last eight
  bytes. Also append each of the 29 suffixes to each framing of
  `asymmetric`. Read all 70 files as opaque. RawFile::logical refused
  them without changing the prior view. Supply RawFile::original() and
  direct bytes separately to inspectDraftBasic with explicit revision
  and framing. At 63 or 127 bits serial truncated at 39 or 103, field 4.
  Exact Basic matched all five fields. At full length every added tail
  remained unsupported from bit 64 or 128. None, Beta and revision 99
  failed without changing the seeded result. All 70 exports matched.
- Using X and Y in [the register test](../../tests/test_application_register.cpp),
  retain the 2004 edition and vary only the draft tag (0.9, Beta, 99)
  and the raw observation (FC, FF). All 12 cases returned
  UnsupportedEdition and Unchecked from assembly and planning, preserving
  both destinations. These synthetic controls establish no draft mapping.
- Run `inspect --source FILE --layout logical --edition Ieee1451_4_2004`
  and `export --source FILE --output COPY` on all 70 files. All 35
  preambled cases stopped at 14 with manufacturer 16383. Six bare slices
  gave the 2004 fields at 64. All 29 extended slices stopped at 74 with
  selector zero, exact ID and range flag and 14 uninspected bits.
  Adding `--bits 73` to those 29 gave exit 3 at 66, field 6, without
  raw fields. All exports and source files matched. These 169 commands
  cover published inspection and opaque export only.

### Register replay acceptance, phase d, 2026-12-30

**The available host storage paths passed at `3c34fdf5`.** Direct RAM,
saved files and captured images agreed at 64, 73 and 74 bits. The
offline register mapper required matching provenance and lock evidence.
Both ordinary devices ran on the simulated bus. Live register acquisition
and [other open cases](#remaining-evidence) remain outside this verdict.

The wrapper verified main equal to origin/main. The title and three
paths match request `20261230-055204`. Documentation receipt
`20261230-055815-docs-56960` passed 7/7 over `7c4f9b5d`. Clean acceptance
`20261230-060253-acceptance-68604` passed 9/9 on `3c34fdf5`, including
64/64 Release tests, 822 prompt checks and repository regressions.
The offline example reported model 9029, serial 11259375, Chr5 code 18
and 84 free bytes.

Repeated the [phase c checks](#register-replay-phase-c-2026-12-30)
in fresh builds with the same commands, versions and filters.

- **storage-contract PASS.** Provider 8/8, reader 17/17, region 4/4,
  i686 6/6 and ASan/UBSan 6/6. Late cancellation preserved the prior
  capture on both geometries. The replay caught all eight injected
  faults. Both [independent observations](inputs/ds2430a-v1.md) produced
  the expected 39 bytes and original pages. Both crossed pairs and
  640 single-bit changes failed. Of 263,169 status pairs only the eight
  confirming lock allowed assembly and page planning. The register
  guide and 414 bridge combinations, limits and invalid cases passed.
- **raw-inspector PASS.** The driver-free build passed the command
  suite, 71 file cases, 27 draft refusals and 40 cross-layout commands.
  Capacities stayed at 312, 992 and 3968 bits. A damaged final page
  stopped even a 64-bit inspection. Exact exports preserved the source.
- **Isolation PASS.** Checked all 148 archive members, the 142-file
  build without adapters, all three header installations and five
  clients including 220 owner failures. Ninja and `nm` confirmed one
  core per checked executable and no reader or driver definitions in
  the inspector or core-only clients. Doxygen 1.13.2, host runner and
  generated version checks passed.

Rechecked the [IEEE 1451.4-2004 locators](#scope-and-inputs) internally
with PyMuPDF 1.27.2.2, both manual digests and four image digests.
Corrections remain unverified. Rechecked 16 comparison paths, four
licenses, local upstream differences and all 65 provider files. The
five existing ESP logs still show the failure at `3085b322`. No new
target or remote run was made.

#### Accepted storage scope

Reviewed all 13 subject prompts, five reports, six verified portions
and four clean producer receipts. Stages 39 and 43 supply the required
handoffs. Only raw files from 35 and host reads from 40 qualify.
No alternative or template selection applies.

See the [previous scope](https://github.com/janhavelka/TEDS/blob/69696536d452f8c1ad7766bda43498317eaa0bd1/docs/reports/prompt_44.md) for the audit at `3c34fdf5`.

### Register replay, phase c, 2026-12-30

**Both minimum checks passed at `7c4f9b5d`.** The wrapper verified main
equal to origin/main. The title and five paths match request
`20261230-052204`. Native receipt `20261230-053514-native-54748` passed
8/8 checks including 64 Release tests on the edits over `ceca4386`.
Clean acceptance of the reviewed changes remains pending.

Rechecked all 13 subject prompts, the [five producer reports](#scope-and-inputs),
six portion digests and four clean producer receipts. The refreshed
scope passed `check_audit` with the same eight exclusions and no template
rows. Rechecked the 16 comparison paths, four licenses, local upstream
differences and 65 provider files at `3085b322`. All five ESP logs still
show the [stage 40 failure](#remaining-evidence). No target build here.

Reopened IEEE 1451.4-2004 with PyMuPDF 1.27.2.2 at the [phase b
locators](#scope-and-inputs). Table 4 is on p. 19. Informative Annex E
starts on p. 324. Corrections remain unverified. Checked both publisher
digests and four image digests against the [input worksheet](inputs/ds2430a-v1.md).
Kept A's raw FC and B's reader flag 1 distinct. Both 39-byte images and
rebuilt pages matched. Both crossed pairs and 640 single-bit changes
failed as expected. Only eight of 263,169 status pairs published outputs.

Repeated the [phase b checks](#focused-results) in fresh builds with
the same versions and filters.

- **storage-contract PASS.** Provider 8/8, reader 17/17, region 4/4,
  i686 6/6 and ASan/UBSan 6/6. Both simulated devices preserved the
  prior capture on late cancellation. All eight [fault injections](#register-replay-reviews-phase-b-2026-12-30)
  failed at the expected assertions. The register guide and 414 bridge
  worksheet combinations, limits and invalid cases passed.
- **raw-inspector PASS.** The isolated command suite, 71 file cases
  and 27 draft refusals passed. Another 40 commands checked both
  independent observations using the procedure below.
- **Isolation PASS.** Verified 148 host members and built the inspector
  without the six adapter files. Checked 26 headers in the core install
  and 28 in each adapter install. Five clients passed, including 220
  owner failures.
  Ninja dependencies and linked symbols confirmed the phase b provider
  boundaries. Doxygen 1.13.2, host runner and version checks passed.

For each observation, use the worksheet's logical image and two
synthetic dumps. Pad the image with zeros to four or sixteen 31-byte
blocks and prefix each block with its additive inverse modulo 256.
Run the [inspector](../../examples/README.md#offline-inspector) with
`--synthetic`, explicit layout and 2004 edition. At 64, 73 and 74 bits
all three files agreed on Basic only, truncation at bit 66 and ID 25
respectively. At 312 bits each left 238 bits uninspected. Each refused
one bit beyond its own capacity and exported the complete original.
Changing only the last byte of each dump to 01 blocked even the 64-bit
view at physical bit 768 or 3840. These files supply no device evidence.

### Register replay, phase b, 2026-12-30

**The same prefix gave the same result on all three layouts.** The
[replay](../../tests/test_storage_routes.cpp) and [fixture notes](../../tests/README.md#optional-region-contract)
extend `audit-storage` over synchronized `ceca4386`. These results cover
the working tests. The wrapper's title and paths match stage 36 closure
request `20261230-050438`. Clean receipt `20261230-050438-acceptance-24912`
passed 9/9 with 64 CTests on `08f7e5ba`, before this audit change.

#### Scope and inputs

Rechecked all 13 subject prompts, five reports, six verified portions
and clean local receipts for 35, 36, 39 and 43. The draft scope passed
`check_audit` for both minimum checks. No alternative or template gate
applies and the subjects publish no template rows. Excluded 73, 37, 38,
68, 72, 41, 42 and 69, which have no reports. See the [open cases](#remaining-evidence).

| Subject and report revision | Compared with the current tree |
| --- | --- |
| [35](prompt_35.md) `1ba5b793` | RawFile and test_raw_file.cpp match for logical images and raw dumps. Named containers remain blocked. |
| [36](prompt_36.md) `08f7e5ba` | StorageImage.h, StorageImage.cpp, the register suite and worksheet match. Offline assembly and page plans only. |
| [39](prompt_39.md) `d2dc4c1d` | Required storage contract. Region.cpp, ReadSource.cpp, owner fixtures and tests match. Region.h adds a namespace comment. Stage 36 extended the core storage API. |
| [40](prompt_40.md) `daa0b49a` plus reported changes | Reader, provider selection and test_onewire_read.cpp match `ea347de9`. Retained the verified host portion and the ESP failure separately. |
| [43](prompt_43.md) `7603b20d` | Required raw inspector. test_inspector.py matches. The projection consumer in inspect.cpp matches `b39628a6`. |

Reopened IEEE 1451.4-2004 internally with PyMuPDF 1.27.2.2. Confirmed
the 14 December imprint, 5.1.1–2 and Tables 2–3 (pp. 10–12), 6.2.2
(p. 16), 6.3.1 and Table 4 (pp. 18–19), 6.5 Figure 7 (p. 21),
7.2.2 (p. 24) and Table A.1 (p. 126). Apply D036, D037 and D112.
The bank order in 9.2.7 (p. 77) and informative Annex E (p. 328)
does not change register-first assembly. Corrections remain unverified.

Rechecked the [independent inputs](inputs/ds2430a-v1.md) for internal
comparison only. Both publisher digests and all four image digests
matched. Python reproduced the fields, checksum inverses, crossed
residues D8 and 28 and synthetic X/Y collision. The two private callers
for images and status pairs passed against the isolated core. Observation
A retained raw status FC and B retained reader flag 1. Both yielded the
expected 39 bytes and rebuilt pages. The mapper rejected both crossed
pairs and all 640 single-bit changes.
Of 263,169 observation pairs, only eight confirmed a lock and published
outputs. The guide and register suite passed, including opaque draft
refusal, conflicting keys and both checksum-valid swaps. The MMF example
still supports only the first 74 bits.

Checked the 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
notices at the immutable pins. Against local origin/main, three AT21CS11
paths changed at `beb82c64`, none in TMP1x2 at `04c73cdd`, all four in
TMP11x at `49b8fb55` and all three OneWireEEPROM documents at `b7162e94`.
Matched all 65 files of the separate MIT provider export to
[3085b322077fffb498471c98f0ff61a98af99f34](https://github.com/janhavelka/OneWireEEPROM/tree/3085b322077fffb498471c98f0ff61a98af99f34).
No provider files shipped or pin changes made.

#### Focused results

**storage-contract PASS** for the available portions of R004, R005,
R011, R012, R016 and R022. At 64 bits the result was Basic only.
At 73 the ID truncated at bit 66, field 6. At 74 the selector was
zero and the raw ID was 25.

- The two opaque files supply separate register and page spans. The
  synthetic owner supplies the key and lock observation. Assembly checks
  both before calling the offline decoder. Register sum 250 and payload
  sum 517 require check byte 01. All 39 bytes matched direct RAM and
  the saved logical file, including A5 at logical byte 30. The file
  accepted 312 bits and refused 313. Damage at page byte 31 left the
  destination unchanged with checksum failure at page zero, bit zero.
  Both original regions exported exactly on success and failure.
- The two ordinary geometries retained 992 and 3968 bits, distinct
  bindings and full dumps. The fake owner and simulated driver passed
  the [ordinary replay](#results-on-the-working-changes), including
  late cancellation, both cleanup checks, replacement, exact fits,
  excess and damaged final pages at bits 768 and 3840. Recomputed all
  640 ordinary byte fault locations. The reader calls Driver::read
  through the region owner. Only matching complete snapshots after
  cleanup and the final check reach the caller. Files and callers share
  decodePagedImage. No template dispatch or programming command was
  reachable. DS24B33 reads can invalidate prior staging. R012 covers
  passive preflight, offline planning and simulated uncertainty only.

**raw-inspector PASS** for R007 and R025. Verified 148 host archive
members and built the inspector from the 142 outside adapters. Its
command suite, 71 file cases and 27 draft refusals passed, including
44 checksum failures and seven exact exports. The CLI has no live
register path.

**Native isolation PASS** for R011 and the local part of R024. All
five [external clients](#results-on-the-working-changes) passed,
including 220 owner failures. Matched 26 core and 28 headers in each
optional installation. Ninja showed one core per checked executable
and no SDK or driver dependencies in core or inspector objects.
The provider-enabled region test lists the driver archive transitively.
`nm -C --defined-only` found neither Reader::capture nor Driver::read
there or in the inspector and core-only clients. Each reader client
and both driver tests had one of each. Only those two tests and the
host bench support library compile FakeBus.cpp. Wrong pins and duplicate
providers failed configuration as expected.

Used fresh builds under `44b-052204` with the [reproduction commands](#reproduction)
and the same tool versions. Add target `teds_register_tests` and CTest
`teds_application_register` to each TEDS filter. For the reader also
build `teds_bench_checks` and include `bench_selection`, `bench_observation`
and `bench_(62|64)_Ds(2431A2Plus|24b33)` under the same `teds_` prefix.
These are host simulations. Provider 8/8, reader 17/17, region 4/4,
i686 Release 6/6 and x86-64 ASan/UBSan 6/6 passed. The [stage 15](prompt_15.md)
precision-1 full-bridge decode inputs still match `f019370f`. Recomputed
C4/39/6F and passed 414 worksheet combinations plus limits and invalid
cases. Doxygen 1.13.2, host runner and generated version checks passed.
Whitespace checks passed and `python scripts/check_promptset.py --next`
validated 80 stages and selected 44.

### Ordinary reads, phase d acceptance, 2026-12-28

**The available storage paths passed at `d5ddf249`.** Direct RAM,
saved files, the fake owner and the pinned driver on a simulated bus
agreed at 64, 73 and 74 bits. The [remaining evidence](#remaining-evidence)
includes the failed ESP builds and untested device paths.

The wrapper verified main equal to origin/main. The five paths and title
match request `20261228-015203`. Native receipt `20261228-020145-native-29116`
passed 8/8 checks including 43 Release tests on edits over `d31fb7e3`.
Acceptance receipt `20261228-020321-acceptance-29196` passed 9/9 on
clean `d5ddf249`, including 43/43 Release tests, 802 prompt checks and
repository regressions. The offline example reported model 9029, serial
11259375, Chr5 code 18 and 84 free bytes.

Repeated the [focused checks](#reproduction) on that commit. Reused
the provider, optional builds and five client builds in `44b-012208`.
Used `44d-020320` for fresh installations, the host archive, isolated
inspector and disposable probes.

- **storage-contract PASS.** Provider 8/8, reader 10/10, region 3/3,
  i686 5/5 and x86-64 ASan/UBSan 5/5. Cancelling after two successful
  full reads left the prior capture of the other size unchanged.
  A new request retained the complete dump. Damage to the last byte
  blocked logical output at bit 768 or 3840 even for a 64-bit prefix.
  The bridge worksheet passed all 414 combinations, limits and invalid cases.
- **raw-inspector PASS.** All 96 host archive members matched. Built
  the inspector from the 90 files outside adapters. Its command suite,
  71 file cases and 27 draft-refusal checks passed, including seven
  byte-exact exports and 44 checksum failures.
- **Isolation PASS on Windows.** All five clients passed, including
  220 region failures. Rechecked installed headers, Ninja dependencies
  and linked symbols. Only the two driver tests compiled the fake bus.
  The fresh core archive differed only in member timestamps. All 19
  objects matched and a client rebuilt against that installation passed.
  Doxygen 1.13.2, host runner and generated version checks passed.

Rechecked all 13 prompts, [four reports](#current-subjects), five
verified portions and the acceptance receipts for 35, 39 and 43.
No alternative or template handoff applies. Reverified the
[IEEE 1451.4-2004 locators](#sources-and-fixtures), 16 comparison paths,
four licenses and all 65 provider files at `3085b322`. The phase c
upstream comparisons still apply. The five stage 40 logs confirm the
same provider compile error. No ESP build was repeated here.

The 4 subjects and 9 exclusions remain in the
[previous scope](https://github.com/janhavelka/TEDS/blob/0fffabeee3eeafabc7b3ca18170eb164553901bd/docs/reports/prompt_44.md).

### Ordinary reads, phase c, 2026-12-28

**Cancellation preserved the prior capture after two successful reads
on each profile.** Reviewed the six paths in `ea347de9..d31fb7e3`.
The title and paths match request `20261228-012208`. The wrapper verified
main and origin/main at `d31fb7e3`. Receipt
`20261228-013642-native-63064` passed 8/8 checks including 43 Release
tests on the phase b edits over `ea347de9`.

The phase c checks covered the working [replay](../../tests/test_storage_routes.cpp)
and [fixture clarification](../../tests/README.md#optional-region-contract)
over `d31fb7e3`. No production code changed.

Rechecked [the subjects](#current-subjects), all five producer portions,
the three clean acceptance receipts and the [2004 locators](#sources-and-fixtures).
The draft scope passed `check_audit` for the four unchanged report
digests, nine exclusions and both test references. Rechecked
the 16 peer paths and licenses. OneWireEEPROM local upstream advanced
to `b3db81e3`. The same three documents differ from the comparison pin.
Verified all 65 provider files again at `3085b322` before testing.

Repeated [the focused commands](#reproduction) after the fixture fix,
reusing the provider and four optional builds in `44b-012208`. Used
`44c-015203` for the isolated inspector, archive and disposable probes.

- **storage-contract PASS.** Provider 8/8, reader 10/10, region 3/3,
  i686 5/5 and x86-64 ASan/UBSan 5/5. The bridge worksheet passed all
  414 combinations, limits and invalid cases. Independently split the
  worked bytes at bits 64, 66 and 74 and recomputed 01/FF, 7F and
  C4/39/6F. Flipping bit zero at each of 640 physical byte positions
  in Python identified just the affected page. All 40 register and page
  flips broke the combined sum.
- **raw-inspector PASS.** Verified 96 host archive members. Built from
  the 90 files outside adapters and passed the CLI suite, 71 file cases
  and 27 draft-refusal checks. Ran all five external clients, including
  the 220 installed region failures. Matched 18, 20 and 20 installed
  headers against core, region and reader sources. Ninja and nm confirmed
  [the isolation results](#results-on-the-working-changes). Doxygen,
  the host runner and the generated version check passed.

Whitespace checks passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected 44.

### Ordinary reads, phase b, 2026-12-28

**Both host profiles passed the same storage replay.** The working
[test](../../tests/test_storage_routes.cpp), [registration](../../CMakeLists.txt)
and [fixture notes](../../tests/README.md#optional-region-contract)
extend `audit-storage` over `ea347de9bb63f577e4f52ae3d2cf5d4fc119dee8`.
The wrapper synchronized that revision with origin/main. The 28 paths
match request `20261227-192203`. Receipt `20261227-194609-native-60832`
passed 8/8 including 43 Release tests on stage 40 edits over `daa0b49a`.
It does not cover this replay.

#### Current subjects

Rechecked the 13 original prompts, five verified portion entries and
the clean 9/9 acceptance receipts for 35, 39 and 43 at the revisions
below. Stages 39 and 43 supply the two mandatory prerequisites.
No alternative or template gate applies. The four reports publish no
template handoff rows. Excluded 36, 73, 37, 38, 68, 72, 41, 42 and 69
because none has a report. See [remaining evidence](#remaining-evidence).

| Report revision | Evidence checked against the working tree |
| --- | --- |
| [35](prompt_35.md) `1ba5b793` | Both `logical-image` and `raw-dump`. RawFile.h, RawFile.cpp and test_raw_file.cpp match. Named containers remain blocked. |
| [39](prompt_39.md) `d2dc4c1d` | `storage-contract`. Region.cpp, RegionOwner.h, ReaderDevice.h, test_region.cpp, ReadSource.cpp and StorageImage.h match. Region.h adds a namespace comment. The optional target now selects a provider. |
| [40](prompt_40.md) `daa0b49a` plus its reported changes | The verified `onewire-driver` portion is committed at `ea347de9`. Rechecked Reader.h, Reader.cpp, provider selection and test_onewire_read.cpp there. The ESP failure remains open. |
| [43](prompt_43.md) `7603b20d` | `host-inspector`. test_inspector.py matches. inspect.cpp now uses [54](prompt_54.md)'s projection and matches `b39628a6`. BasicTEDS.cpp and Prefix.cpp have changed since 8, including shared Basic layout. Reran raw boundaries and projection. |

#### Sources and fixtures

Reopened IEEE 1451.4-2004 internally with PyMuPDF 1.27.2.2. Verified
5.1.1–2 and Tables 2–3 pp. 10–12, 6.2.2 p. 16, 6.3.1 pp. 18–19,
6.5.1 p. 21, 7.2.2 p. 24 and Table A.1 p. 126. Corrections remain
unverified. Internal review only. Applied D036, D037, D041, D054,
D072–D074 and D092. Repacked the [worked example](#focused-checks)
independently. MMF AN11E supports only the first 74 bits. The high six
bits, page tails and fault cases are synthetic.

The [stage 15](prompt_15.md) Template 33 precision-1 decode example
uses the full bridge row at `f019370f63e6f15aa50d5c725ae58e992cfd3c76`.
The worksheet, generator and Bridge33.cpp match. Recomputed C4, 39
and 6F from its 37 bytes and the separate final user byte 91. The RAM
and driver clients agreed through 294 bits and retained the tail. This
client check adds no template dispatch to the adapter or inspector.

Checked the 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
notices through read-only Git. AT21CS11 and TMP1x2 match local upstream
refs `2cdf531c` and `9cd8afe8`. All four TMP11x paths differ at
`892a93e6`, as do all three OneWireEEPROM documents at `106a07b5`.
Excluded sibling working changes. Verified all 65 exported files against
Git blobs at [OneWireEEPROM 3085b322077fffb498471c98f0ff61a98af99f34](https://github.com/janhavelka/OneWireEEPROM/tree/3085b322077fffb498471c98f0ff61a98af99f34).
MIT requires retaining copyright and permission notices. The project
ships no provider or test transport.

#### Results on the working changes

- **storage-contract PASS** for R004, R005, R011, R016 and R022.
  At address zero the new replay uses the same four dumps for the
  fake owner, driver and file. DS2431 and original DS24B33 retain
  their own ROM, route, epoch, generations and 128 or 512 bytes.
  Four and sixteen pages yield 992 and 3968 bits. Both exact fits and
  one-bit excesses behaved as expected. The file retains its own path,
  layout, edition and limit. Direct RAM, saved and captured views gave
  Basic only at 64, truncation at bit 66/index 6 at 73 and ID 25 at 74.
  The first payload ends in A5 and the last in 01. Changing only 01 to
  02 blocked extraction at bit 768 or 3840 even for a 64-bit request.
  All four original exports matched. The register primitive separately
  passed the 7F combined checksum, register-first placement and all 40
  corruptions without establishing lock or source association.
- [Reader](../../adapters/onewire/src/Reader.cpp) requests only ordinary
  reads. The pinned Driver::read checks scope, target, range and cleanup.
  [Owner](../../adapters/onewire/src/Region.cpp) uses readSnapshot twice
  before publication. Owner capacity calls planPagedStorage. The caller
  and RawFile both use decodePagedImage, which checks every page before
  copying. Cancellation after the second full stream preserved a prior
  capture of the other size. Only a separate successful request reached
  the mapper. The [driver suite](../../tests/test_onewire_read.cpp)
  passed 1,800 error/count cases with failed release, source replacement,
  reentry, deadline, unequal reads and loss of participation tests.
  Traces showed no program, copy or lock command. DS24B33 reads can still
  invalidate staging. R012 covers passive preflight and fake uncertainty
  only. There is no durable update result.
- **raw-inspector PASS** for R007 and R025. Built teds_inspect from
  the 90 host archive files outside adapters. The [CLI suite](../../tests/test_inspector.py)
  passed without the adapter tree, including opaque exports, aliases,
  bit differences and invalid selections. Repeated the 71 file and 27
  draft-refusal checks [described below](#focused-checks). All passed,
  including 44 individual checksum failures and seven exact exports.
- **Native isolation PASS** for R011 and the local portion of R024.
  Both manifests and 96 host members passed archive checks. Compared
  18 headers in the core installation and 20 in each optional installation
  against their sources. The installed core and region clients passed,
  including 220 injected failures.
  The [reader clients](../../tests/onewire_client) passed from the unpacked
  archive and installed package. The same installation supported a
  core-only import without a provider. Ninja and nm showed one core per
  checked executable, one Reader::capture and Driver::read in each
  reader client, neither in the core-only client or inspector. Only the
  two driver tests compiled FakeBus.cpp. Core and inspector dependencies
  contained no SDK or driver headers. Duplicate and wrong-pin providers
  failed configuration with the expected diagnostics.

#### Reproduction

Windows, Python 3.12.10, CMake 4.0.1, Ninja 1.12.1, GCC 15.1.0.
Used separate directories under `44b-012208`. Repeat the eight
[provider tests](prompt_67.md#driver-read-input) with Release defaults
and the [stage 40 host configuration](prompt_40.md#host-verification).
Use B for the provider-enabled TEDS build.

~~~sh
python -B tests/check_bridge_vectors.py
cmake --build B --parallel 5 --target teds_storage_routes teds_region_tests teds_tests teds_reader_tests teds_boundary_tests teds_file_tests teds_projection_tests teds_inspect teds_onewire_read
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(onewire_read|onewire_provider|storage_routes|region|foundation|reader|boundaries|raw_file|projection|inspector)$'
python -B tests/test_distribution.py --host H
cmake --install B --prefix I
~~~

PASS 8/8 provider tests, 414 worksheet combinations plus limits and
invalid cases, 10/10 above and 3/3 region, boundaries and storage routes
with both provider options omitted. PASS 5/5 for each of the two
[LLVM-MinGW 23.1.8 configurations](prompt_40.md#host-verification)
using i686 Release and x86-64 Debug with ASan and UBSan. Rebuilt and
reran storage routes in all four builds after strengthening the prior
capture check. Doxygen 1.13.2 with redirected output, host runner
regressions and generated version check passed. The documented CTest
filter selected and passed all three driver checks. The draft scope
passed `check_audit` for four report references, nine exclusions and
the storage replay and inspector test digests. Whitespace checks and
`python scripts/check_promptset.py --next` passed and selected 44.

### Reopened for stage 40, 2026-12-27

The [ordinary reader](prompt_40.md) adds two driver-backed storage paths.
Repeat the storage comparisons, error campaign and provider isolation
with both profiles. Include the failed SDK builds as a separate gap.

The dated results below cover the earlier scope at `834d1554` only.
The previous report is preserved at
[daa0b49a](https://github.com/janhavelka/TEDS/blob/daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34/docs/reports/prompt_44.md).

### Phase d, acceptance, 2026-12-25

The `audit-storage` review passed for the available offline and simulated
paths. The same prefix produced the same result at each bit limit across
RAM, files and both simulated chips. A bad final page prevented logical
output even at 64 bits. The complete original remained available for
export. The inspector built and ran without the adapter tree.

The wrapper verified main equal to origin/main at `834d1554`. Its title
and three paths match request `20261225-205205`. Native receipt
`20261225-210302-native-100756` passed 8/8 on working edits over
`b93301ec`. Acceptance receipt `20261225-210357-acceptance-40412`
passed 9/9 on clean `834d1554`.

- Release CTest passed 9/9 with the adapter off. The offline example
  reported model 9029, serial 11259375, Chr5 code 18 and 84 free bytes.
  Whitespace, prompt selection, repository validation, 795 prompt checks
  and repository regressions passed.
- Repeated the [focused checks](#focused-checks) with the listed tools
  in `storage44-d-210357`. PASS 7/7 with the adapter enabled, including
  the repaired replay and fake owner failure suite. The two temporary
  omissions from phases b and c both failed as expected with exit 1.
  MinGW reported symbolic links unavailable.
- PASS for the driver-free command suite, 71 additional file cases and
  27 checks for draft fallback. Both installed clients passed, including
  all 220 failure injections in the enabled client. Verified both 44-path
  manifests. The nine installed core headers and the optional adapter
  header matched their sources. Ninja listed one core per executable.
  Only the two optional tests and the enabled client linked the adapter.
- PASS for Doxygen 1.13.2 with output under the build directory,
  `python -B tests/test_host_runner.py` and
  `python -B scripts/generate_version.py --check`.

Rechecked the [inputs](#inputs) and producer receipts at their recorded
revisions. Stage 35 contributes both `logical-image` and `raw-dump`.
No template handoff or alternative applies. All 16 comparison paths
and four MIT notices gave the same results as phase b. None of the
five inspected OneWireEEPROM revisions provides chip access.

### Phase c, 2026-12-25

The wrapper synchronized main and origin/main at `b93301ec`. The title
and six paths match request `20261225-203705`. Native receipt
`20261225-204647-native-96076` passed 8/8 checks including Release CTest
9/9 on the working changes over `f9a5427c` with the adapter off.
The results below cover the reviewed commit and the working
[replay repair](../../tests/test_storage_routes.cpp) described under
[Review](#review). The replay supplied the local portion before acceptance.

Rechecked the 13 subjects, [inputs](#inputs) and test digests.
Stages 35, 39 and 43 have passing acceptance receipts at their listed
revisions. Both raw portions of 35 remain applicable. Its named format
is still blocked. The 16 peer paths, four licenses and local upstream
differences match phase b. No additional provider or handoff applies.

Repeated the [focused checks](#focused-checks) with the same tools in
`storage44-c-205205` under the assigned build directory.

- PASS 7/7 with the adapter enabled before and after the test repair.
  The file test reported symbolic links unavailable.
- PASS for the inspector built from 41 manifest files without the
  adapter tree, its command suite, 71 file cases and 27 checks for
  draft fallback. Both 44-path manifests passed `validate_exports`.
- PASS for both installed clients and all 220 injected failures.
  Compared all nine core and ten extended installation headers with
  their sources. Checked Ninja dependencies and link lists again.
  Only the region test, replay and enabled external client link the
  adapter. Each executable links one core.
- PASS for Doxygen 1.13.2 with only `OUTPUT_DIRECTORY` redirected to
  the build directory, `python -B tests/test_host_runner.py` and
  `python -B scripts/generate_version.py --check`.
- PASS for 89 claims in `check_evidence`, `git diff --check f9a5427c`
  and `python scripts/check_promptset.py --next`. Stage 44 remains next.

### Phase b, 2026-12-25

The available paths agree on raw prefix results. Corruption outside the
requested prefix blocks mapping while preserving a complete raw capture.
The host inspector built without the adapter tree. This `audit-storage`
checkpoint covered the working test and CMake changes over
`f9a5427cfee22a59b1ba33d22da85942a6d33214`. No production source changed.

### Inputs

Reread the [storage prompts](../prompts/README.md#ordered-prompts) and
checked all 13 possible subjects. Three have evidence. No alternative
or template handoff applies. Matched each verified test digest and
compared the files at the reported commits with this checkout.

| Subject | Reviewed contribution |
| --- | --- |
| [35](prompt_35.md) at `1ba5b793` | Both verified portions, `logical-image` and `raw-dump`. The [file helper](../../examples/host/RawFile.cpp) and [file tests](../../tests/test_raw_file.cpp) match. Later stages added page selection and the CLI. Named containers remain blocked. |
| [39](prompt_39.md) at `d2dc4c1d` | `storage-contract`. The [optional target](../../adapters/onewire/CMakeLists.txt), Region header and source, [fake owner](../../tests/RegionOwner.h), reader, mapper and [failure suite](../../tests/test_region.cpp) match. Stage 43 added host targets outside the adapter. |
| [43](prompt_43.md) at `7603b20d` | `host-inspector`. Only its report, index and progress changed through the base. Request `20261225-201351` matches. Wrapper acceptance `20261225-201351-acceptance-54424` passed 9/9 on that clean source. Receipt `20261225-202056-docs-39812` passed 7/7 for closure. Neither covers the new test. |

The five raw implementations and [replay](raw-reader-replay.md) match
[stage 8](prompt_8.md) at `25cdde35`. Used the project's [format notes](../format-baseline.md)
for IEEE 1451.4-2004 §5.1.1 Tables 2–3, §§5.1.2, 6.2.2 and 6.3.1,
and D036, D037, D054 and D072–D074. The [selector and raw ID](../format-baseline.md#record-structure)
follow §§6.5.1 and 7.2.2, Table A.1 and D041.
The [worked fields](../../tests/README.md#boundary-and-independent-checks)
from MMF AN11E support only the first 74 bits. The remaining bits and
pages are original synthetic fixtures. Access and use rights for the
licensed texts remain unknown. No new correction review or physical
capture was performed.

Read all 16 paths and four MIT notices at the [comparison pins](../prompts/SOURCE_MAP.md)
with read-only Git. Original peer materials permit comparison and reuse
with notices. No peer code was imported. Local upstream refs match
AT21CS11 and TMP1x2. All four TMP11x paths differ at `2e9861a9`.
All three OneWireEEPROM documents differ at `3668f2bf`. Checked
`033b45dd` profile and result distinctions against the bounded operations
and coherent capture guidance at `5152e445` and the local upstream ref
[recorded by 39](prompt_39.md#comparison-sources). The trees inspected
at those revisions, `27713de` and `9c7181d` expose only ROM and CRC helpers.
No driver provider is configured.

### Focused checks

Windows, MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1 and Python 3.12.10.
Used `storage44-b-203705` in the assigned build directory. From the
checkout set `$out` to a separate optional build directory.

~~~powershell
$flags = '-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake -S . -B $out -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_INSTALL=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=$flags"
cmake --build $out --parallel 3 --target teds_storage_routes teds_region_tests teds_tests teds_reader_tests teds_boundary_tests teds_file_tests teds_inspect
ctest --test-dir $out -C Release --output-on-failure --no-tests=error -R '^teds_(storage_routes|region|foundation|reader|boundaries|raw_file|inspector)$'
~~~

PASS 7/7, including the phase b replay. The new
[test](../../tests/test_storage_routes.cpp) is registered in
[CMake](../../CMakeLists.txt) only for native tests with the adapter
enabled. [Fixture notes](../../tests/README.md#optional-region-contract)
describe the independent page construction.

| Route | Capacity and provenance | Observed result |
| --- | --- | --- |
| Direct and saved logical | Ten bytes, 80 bits. File path, explicit layout, edition and limit. No page integrity evidence. | At 64 bits, Basic only. At 73, truncated at bit 66, field 6. At 74, selector 0 and raw ID 25. |
| Saved paged | 64, 128 and 512 physical bytes yield 496, 992 and 3968 bits. File origin only. | Same prefix. At 74 bits one physical page is required. Failure on the final page locates bit 256, 768 or 3840 respectively. |
| Simulated DS2431 and original DS24B33 | 128 and 512 bytes from address zero. Opaque ROM, chip key, port, route, epoch 7 and generations 11 and 13 retained. | Two fresh acquisitions, 20 and 80 reads respectively. Same logical bytes as the corresponding dumps. Exact capacity fits and one extra bit needs another page. |
| Application register primitive | [Foundation test](../../tests/test_foundation.cpp) uses eight literal bytes followed by payload 0 through 30. | Sum 1200 + 465 needs checksum 7F. All 39 logical bytes match. Each of 40 single-byte corruptions preserves the prior output. No lock or association verdict. |

- **Storage contract, PASS** (R004, R005, R012, R016, R022).
  [Capture](../../adapters/onewire/src/Region.cpp) uses [readSnapshot](../../src/ReadSource.cpp)
  twice. The caller maps only a successful capture. Both it and the
  saved dump use [decodePagedImage](../../src/StorageImage.cpp) before
  prefix inspection. Capacity uses the same offline planner. No template
  handling, programming or locking callback exists in this binding.
  The region suite checked counts, cleanup, unequal reads, cached replies,
  replacement, cancellation, deadline, reentry, blank evidence and
  nonzero allocation. Passive preflight checked protected neighbors
  and budgets. The interrupted second unit remained uncertain in the fake.
  No durable transaction was executed.
- **Raw inspector, PASS** (R007, R011, R025). The [command suite](../../tests/test_inspector.py)
  checked raw stops, unknown content, tag refusal, diff, aliases, limits
  and unchanged export. The file suite checked opaque input and failed
  reads. The replay matched all four exports including both damaged dumps.
  Independently packed 61, 70, 1, 2, 514, 0, 25 and 63 at bits 0, 14,
  29, 34, 40, 64, 66 and 74 in Python. The ten bytes sum to 602.
  With the A5 tail and final 01 the respective page checksums are 01
  and FF. In 71 additional offline invocations checked the three limits
  above, exact capacity and one bit over on all four file sizes.
  Incrementing byte 0 or 31 of each physical page separately gave 44
  failures at the page start with exit 5 and no fields. All seven exports
  matched their originals. In 27 further checks the 2004 reader kept
  IDs 0–24 and 255 out of range and stopped at 74 despite a following
  ID 33 pattern. A 64-one preamble stopped at manufacturer code 16383
  after 14 bits. No draft fallback occurred.
- **Isolation, PASS for native builds** (R011, R024). `validate_exports`
  matched both 44-path manifests. Copied those files except the three
  adapter paths. Configured that copy with the flags above, install and
  examples enabled, tests and adapter off. Built `teds_inspect` alone
  and passed `python -B tests/test_inspector.py <executable>` again.
  Checked source includes, Ninja dependencies and link lists. Each
  executable links one core. Only the two optional tests link the
  adapter in the enabled build. No SDK or OneWireEEPROM dependency.
  Installed both builds into separate prefixes with `cmake --install`.
  All nine and ten headers respectively matched the source files.
  Separate `find_package(TEDS 0.1 CONFIG REQUIRED)` callers reported
  `0.1.0-dev.1` and rejected a 993-bit fit in four pages. Only the
  enabled client could select `TEDS::onewire`.
- **Installed adapter with test-only fake, PASS**. In the enabled caller, start afresh with
  [RegionOwner](../../tests/RegionOwner.h) for each injection. Return
  transport failure with an exact count at every read (20 + 80), change
  only the epoch at every owner observation (28 + 88), then fail each
  cleanup separately (2 + 2). All 220 cases returned the expected error,
  paired starts and finishes and preserved the old binding, bytes and
  view. Discard dirty scratch and treat the old result as stale.
- **Local checks, PASS**. `check_evidence` validated 89 claims.
  `python -B tests/test_host_runner.py`, `python -B scripts/generate_version.py --check`,
  `git diff --check` and `python scripts/check_promptset.py --next`
  passed. The checker selected 44.

## Review

### Final paired replay reviews, phase d, 2027-01-02

Two fresh independent reviewers examined `ef9c77c1..8a411681` in
parallel. The source reviewer reproduced the seven fields, checksum
bytes 01, 8F and CD, capacities and final-page offsets 768 and 3840. The
consumer reviewer checked cancellation, failed cleanup, replacement,
ISO refusal, export through EOF and single-provider linkage. Both
verified the scope and found no blocking defect.

I traced publication through the final owner check and the offline
page decoder. A damaged page leaves the complete raw capture available
and withholds the logical view. No programming, locking or template
dispatch was reachable through these reads. All [four injected file
faults](#paired-replay-reviews-phase-b-2027-01-02) failed the expected
assertions. The node replay also caught a changed destination and each
of five nonzero counts on truncation. No source fix or producer
reopening was needed.

### Paired replay reviews, phase c, 2027-01-02

Two fresh independent reviewers examined `ef9c77c1..820a09fc` in
parallel. The source reviewer reproduced the seven fields, three page
checksums and 15,360 single-bit failures before tag dispatch. The
consumer reviewer checked cancellation, provenance, both ISO refusals,
export through EOF and provider linkage. Neither found a defect.

I traced both acquisitions through cleanup and the final owner check.
Only a successful capture reaches the offline mapper. A damaged final
page withholds the logical view while the original stays available.
Each source exports 72 complete ordinary images before the next read.
The ISO raw call uses the original bytes separately. No production
change or producer reopening was needed.

### Paired replay reviews, phase b, 2027-01-02

Two concurrent independent reviewers checked the original source
expectations and integrated callers over `ef9c77c1`. Both found the
first test revision exported only after the ISO selection. Rereading
the file could hide damage to the retained IEEE image. Reproduced
four missed faults in disposable RawFile.cpp copies. Return WriteError
for IEEE paged export, zero the last byte after failed IEEE mapping,
zero it only at 73 bits, or zero it on ISO refusal at 73 bits on
damaged dumps. All four passed the initial replay.

The test now compares retained bytes and exports to a distinct path
for each source, tag and limit before rereading. Each faulty copy
now exits 1. Repeated the affected suites. A fresh concurrent pair
independently verified the source expectations and the revised caller
checks, including all 144 ordinary exports in the driver build.
No further finding or producer invalidation.

### Final node reviews, phase d, 2026-12-31

Two fresh independent reviewers examined `d0bcf967..a6a94ce2` in
parallel. The source reviewer checked the base edition, corrected table
references and independent expectations. The consumer reviewer checked
the committed test, publication order, provider and linkage. Neither
found a defect requiring a source change.

The consumer reviewer distinguished the [twelve worked truncations](../../tests/test_storage_routes.cpp)
from the temporary caller, which previously checked only span and mapped
bit counts. I extended that caller to check all five counts on truncation
of D or X and stale generations of L or S. Every failure left all five
zero and the output unchanged. The committed test caught all eight
[injected faults](#independent-node-reviews-phase-c-2026-12-31).
The original mapper passed the rerun.

I reread the prompt and integrated diff and traced binding checks,
both read acquisitions, cleanup and the final owner check. The caller
uses the offline mapper. No template dispatch, program or lock command
was reachable through the reader. The [DS24B33 staging limitation](prompt_40.md)
remains. No producer evidence changed.

### Independent node reviews, phase c, 2026-12-31

Two independent read-only reviewers examined `d0bcf967..2a8bedb9`
in parallel. The source reviewer reproduced the bit layouts and found
two citations that omitted p. 12. I checked the table headings and
grids and corrected both references. Table 2 is on p. 11 and Table 3
on p. 12.

The consumer reviewer found that [replayNodes](../../tests/test_storage_routes.cpp)
could reuse the preceding limit's spans. In two disposable builds I
made `planNodeImage` return success and the correct counts without
writing spans, once at 73 bits and once at 74. Both passed the old
test. Each limit now starts with empty spans. Both faulty builds
failed the span check.
I also checked all five counts on failure against [NodeResult](../../include/TEDS/NodeImage.h).
All twelve retained-plan truncations identified D, returned zero counts
and preserved all 92 output bytes. Setting each count to one separately
or changing the first output byte on failure tripped the new assertion.
The unmodified mapper passed the rerun.

Two fresh parallel reviewers rechecked the source and consumer changes
over `2a8bedb9` and found no further issue. I reread the prompt and
integrated diff and traced the two targeted reads through cleanup and
the owner's final check. The caller maps the capture with the offline
decoder. No template dispatch, program or lock command was reachable.
The [DS24B33 staging caveat](prompt_40.md) remains. No production code
changed or producer evidence was invalidated.

### Node reviews, phase b, 2026-12-31

Two independent read-only reviews ran in parallel at `d0bcf967`.
The source reviewer checked the base edition, diagram fields, URN
remainders, list extents and independent expectations. The consumer
reviewer compared the literal captures and checked bounds, publication,
read-only grants and dependency isolation. I repeated the worksheet
calculations and traced `verify` and `walk` through the page mapper.
The ordinary reader uses only the read grant and passes both acquisitions
through the owner checks before publication. No template dispatch,
program or lock route was found. The [DS24B33 staging caveat](prompt_40.md)
still applies.

Both reviewers found the same coverage gap. The original missing-page
test rejected a short capture before planning and used sentinel spans
for assembly. I confirmed this in `Case::reject`. The expanded route
test now retains a valid plan, then shortens D to 32 or 63 bytes at
each prefix limit. All twelve cases identified D and preserved the
guarded output. A disposable mapper that cleared output byte zero on
truncation failed the new assertion. The unmodified mapper passed
the rerun. No producer changes were needed.

### Final storage reviews, phase d, 2026-12-30

Two fresh read-only reviewers worked in parallel on `86eb037b..0c123669`.
The source reviewer independently derived the field layouts, register
checksum collisions, capacities and damage offsets. The consumer reviewer
traced publication and package boundaries and ran 260 read-only probes
on each phase c inspector. Neither found a material defect.

Rechecked the [prompt](../prompts/44_audit-storage.md) against the full
diff. Confirmed the last draft serial bit at 127, capacities of 312,
992 and 3968 bits and checksum offsets of 0, 768 and 3840. Checked
both acquisitions, cleanup and the final owner check before publication.
The offline mapper checks all pages before copying. Each checked link
used one core. Neither inspector contained driver or adapter symbols.
The reader object referenced only provider planning, ROM validation,
profile selection and read.

All eight [disposable faults](#register-replay-reviews-phase-b-2026-12-30)
failed at the expected assertions. The wider driver suite passed with
temporary binding and length checks and rejected both injected assignments.
No source repair or producer reopening was needed.

### Independent review of the draft integration, phase c, 2026-12-30

Two fresh read-only reviewers worked in parallel on `86eb037b..edeead00`.
The source reviewer independently derived the two Basic layouts, suffix
stops, register collisions, capacity and integrity offsets. The consumer
reviewer traced capture publication, file preservation and linking and
ran 165 probes on each phase b inspector. Neither found a material defect.

Rechecked the [prompt](../prompts/44_audit-storage.md) against the full
diff. Confirmed the source calculations, including the 25th serial bit
and the 312, 992 and 3968-bit capacities. The owner checks both reads
and cleanup before publication. The offline mapper verifies every page
before copying. Ninja showed one core per checked executable. Neither
inspector pulled in the driver. The adapter reader object references
only provider planning, ROM validation, profile selection and read.

All eight [disposable faults](#register-replay-reviews-phase-b-2026-12-30)
failed at the expected assertions. The wider driver suite with extra
binding and length checks passed and caught both injected assignments.
Those extra checks remain temporary. No source repair or producer
invalidation was needed.

### Integrated storage reviews, phase b, 2026-12-30

Two fresh read-only reviewers worked in parallel on `66bdcce5..121f0397`.
The source reviewer independently checked the worksheets, register
order, checksum collisions, capacities and stops. The caller reviewer
traced both acquisitions, cleanup, final owner checks and link boundaries.
Neither found a material defect.

Reproduced both sets of results. Both driver tests contain Driver::write
in the linked provider. Checked the adapter's Reader object with
`nm -C -u`. Its provider references are planMemory, romCrcValid,
resolveProfile and Driver::read. The read traces showed no staging or
copy commands. The inspector, region and register tests had no driver
read or write definitions.

Repeated the [eight disposable fault probes](#register-replay-reviews-phase-b-2026-12-30).
Each failed at the expected assertion. The permanent replay checks the
prior binding and length on late cancellation. For the wider driver
suite the [additional assertions](#ordinary-reader-reviews-phase-c-2026-12-28)
remain in a temporary copy. It passed all 1,800 count and error cases
and rejected both failure-only assignments. No source edits or
invalidated producer evidence in this replay.

### Draft CLI review, phase b, 2026-12-30

The initial focused run failed both CLI tests and the port comparison.
The shared JSON writer streamed the byte-sized version number as a
character. Reproduced on the asymmetric input, restored the unsigned
conversion and reran all five tests successfully.

Two fresh reviewers worked concurrently and read-only on the corrected
diff over `66bdcce5`. The source reviewer checked the edition, both
grids, six pairs, 29 suffixes and 24 boundary probes. The caller
reviewer checked the parser, JSON, packaging and link boundaries and
ran 204 probes. Neither found a material defect. Repeated the 192
short limits and inspected the link evidence. The [stage 43 raw
suite](prompt_43.md) remains unchanged. This checkpoint adds separate
draft coverage and leaves the adapter and core unchanged.

### Draft file review, phase b, 2026-12-30

Two fresh read-only reviewers worked in parallel at `86eb037b`.
One independently derived the field boundaries, stops and suffixes
from the source and checked the worksheet. The other traced caller
errors, register rejection, linkage and file handling. Both found the
[conditional CLI selector](../prompts/43_host-inspector.md) missing
after stage 73. Neither found a draft codec defect.

Confirmed in the argument parser and on the 16-byte `asymmetric` file.
With `inspect --source FILE --layout logical`, adding the probe options
`--draft 0.9 --framing preamble` returned InvalidArgument, exit 2.
The parser requires an edition and has no historical option.
`--edition Draft0_9` also failed, as required by D050. Retain the
[raw inspector result](prompt_43.md#next-action) for its tested scope.
The [CLI contract](../prompts/CLI_CONTRACT.md) requires a separate
selector. No source changes in this checkpoint.

### Register replay reviews, phase d, 2026-12-30

Two fresh read-only reviewers worked in parallel on `ceca4386..3c34fdf5`.
The source reviewer independently checked the register order, status
evidence, checksum collisions, bit limits and damage offsets. The caller
reviewer traced failed reads through cleanup and publication, checked
raw export and verified the package and link boundaries. Both confirmed
the six producer portions. Neither found a defect. Rechecked the
integrated diff against [44](../prompts/44_audit-storage.md) and repeated
the focused tests above. No source repair or producer reopening was needed.

### Register replay reviews, phase c, 2026-12-30

Two fresh read-only reviewers worked in parallel on `ceca4386..7c4f9b5d`.
The source reviewer independently derived the combined checksum,
capacities, prefix stops and damage offsets. The caller reviewer traced
the register mapper, file views, owner cleanup and publication, checked
the negative tests and inspected link lines and symbols. Neither found
a defect. Rechecked the diff against [44](../prompts/44_audit-storage.md)
and reproduced both sets of results. No code change or producer
invalidation was needed.

### Register replay reviews, phase b, 2026-12-30

Two concurrent independent reviewers checked the source evidence and
integrated callers at `ceca4386`. Both found that the existing register
suite stopped before prefix inspection. Confirmed the missing comparison
and added the shared replay. Also corrected the fake transport notes
after checking the host bench targets.

A fresh pair reviewed the working changes. The caller reviewer found
that an empty prior view hid output changes on rejection. In disposable
RawFile.cpp copies, clear the view on opaque input or zero just its byte
count or bit limit on oversized logical input. All three passed the
initial replay. Each now exits 1 after seeding a valid 74-bit view and
checking all three fields. Repeated the five earlier ordinary fault
probes and the strengthened driver suite with 1,800 error/count cases.
All injected faults were detected. A final concurrent pair independently
verified the revised tests and source expectations without further
findings. Reread [44](../prompts/44_audit-storage.md) against the diff.
No production changes or invalidated producer evidence.

### Ordinary reader reviews, phase d, 2026-12-28

Two fresh read-only reviewers worked in parallel on `ea347de9..d5ddf249`.
The source reviewer independently confirmed selector and ID boundaries,
page capacities, integrity offsets and the register and bridge checksums.
The consumer reviewer traced publication, cleanup, export and provider
isolation. Neither found a material defect. The permanent replay checks
the prior binding and length on late cancellation. The wider failure
checks for those fields remain a [disposable probe](#ordinary-reader-reviews-phase-c-2026-12-28).

Reproduced the fixture calculations and reran the strengthened driver
suite, including all 1,800 count and error combinations. The replay
rejected all five injected faults. The wider probe also rejected both
failure-only assignments. Reread [44](../prompts/44_audit-storage.md)
against the full diff. No source changes followed acceptance.

### Ordinary reader reviews, phase c, 2026-12-28

Two concurrent read-only reviewers checked the source expectations
and integrated behavior at `ea347de9..d31fb7e3`. Both found the prior
capture assigned known erasure to key 1 or 2. Confirmed in
[device](../../tests/RegionOwner.h) and [the region test](../../tests/test_region.cpp).
Kept the opposite geometry and selected synthetic key 3 for that
capture. Both driver profiles still report unknown erasure. The replay
now checks both original driver results for a successful, full,
targeted acquisition before checking the cancelled call's old view.

The consumer reviewer also identified missing binding and length
assertions outside cancellation in the [stage 40 suite](../../tests/test_onewire_read.cpp).
In a disposable copy, set the prior length to 64 and require that
length and the original empty binding on every failure. The suite
passed, including all 1,800 count and error combinations. Repeating
the phase b failure-only assignments to source and length separately
made both this copy and the replay exit 1. Dropping the first diagnostic
on failure also failed the replay. The fake-owner byte 31 omission
and 73-bit file omission still failed. These probes cannot establish
delivery by a backend that reports bytes it never supplied.

Two fresh parallel reviewers rechecked the working fix against the
source and consumer contracts. Neither found a further material issue.
Reread [44](../prompts/44_audit-storage.md) against the full changes.
No producer evidence was invalidated.

### Ordinary reader reviews, phase b, 2026-12-28

Two concurrent read-only reviewers checked `ea347de9`. The source
reviewer reconstructed the independent page, selector and register
expectations. Both reviewers found different tails in the file and
driver fixtures. The existing driver prefix case uses checksum A6
and zeros. Kept it and added the shared 01/FF dumps to the replay.
The consumer reviewer found that the driver failure test omitted
binding and length checks. A temporary Reader.cpp assigning
`result.source = target_` on failure passed both original tests.
The new cancellation case rejected it.

Two fresh parallel reviewers examined the working test and build
changes. Added the replay to the documented test filter. Reproduced
a second blind spot by assigning `result.bytes.size = target_.pages.size`
on failure. A prior view of the same size missed it. The final fixture
uses the other geometry, distinct bytes and a known blank classification.
Both failure-only changes now exit 1 in the replay. The earlier byte 31
and 73-bit file omissions also failed as expected. All fault changes
were confined to disposable build files. No production defect found.

### Phase d

Two fresh independent read-only reviews ran in parallel on
`f9a5427c..834d1554`. The source reviewer reproduced the bit boundaries,
selector and ID ranges, checksums, capacities and failure offsets. The
consumer reviewer traced publication through both reads, cleanup and
the final owner check, then checked mapping, export and link isolation.
Neither found a material defect.

Reread [44](../prompts/44_audit-storage.md) against the full diff.
Confirmed distinct initial values for all 256 possible bytes. Rebuilt
both fault probes against the accepted libraries. Skipping physical
byte 31 failed at capture and skipping the 73-bit file copy failed at
the payload comparison. No source changes followed acceptance.

### Phase c

Two independent read-only reviews ran in parallel on `f9a5427c..b93301ec`.
The source reviewer reproduced the prefix, truncation, page and register
checksums and physical offsets. Added the selector and ID locators above.
The consumer reviewer found that the second capture buffer started with
the expected value A5 at physical byte 31.

Reproduced with a temporary copy of [RegionOwner.h](../../tests/RegionOwner.h).
On acquisition two at address 26, save byte 5 of the destination before
the read and restore it afterwards without changing the reported count.
The original replay exited 0. Each buffer now starts with the fixture
bytes XORed with a different nonzero mask. The same omission failed
at capture with exit 1. The phase b skipped file copy also failed with
exit 1 at the payload comparison. Both unmodified paths passed.

Two fresh parallel reviewers checked the working fix against the source
and caller contracts. For all 256 byte values both initial bytes differ
from the expected value and from each other. Confirmed this independently
and rechecked publication through cleanup and the final owner check.
Reread [44](../prompts/44_audit-storage.md) against the full diff.
No production changes or invalidated producer evidence.

### Phase b

Two concurrent read-only reviews on `f9a5427c` independently derived
the fixture expectations and traced integrated capture, mapping, file
publication and linking. Neither found a production defect. The separate
tests used different page tails. Added one common replay for both chip
profiles and the saved dumps.

Two fresh parallel reviewers checked the working test, its registration
and fixture notes. The source reviewer confirmed both checksums and
failure offsets. The consumer reviewer identified stale workspace reuse
between successful limits. Reproduced in a temporary file helper by
redirecting the 73-bit decode into private scratch while returning the
caller's unwritten buffer. The original replay passed that faulty copy.
Resetting the workspace at each limit rejected it with exit 1. The
unmodified helper passed the seven tests above. Reread [44](../prompts/44_audit-storage.md)
against the integrated diff. No producer evidence was invalidated.

## Next action

Verify the wrapper's closure commit and synchronization. Refresh the
[local subset audit](prompt_67.md) with this scope. Repeat the affected
failure cases after each new mapper, adapter or provider change.

### Previous handoff

Verify the wrapper closure commit and sync. Include this scope in
the [local subset audit](prompt_67.md). Repeat the affected checks
when a provider or storage path changes. Remote CI is deferred until
promptset end.

### Earlier handoff

The wrapper owns the documentation commit and sync. Whitespace checks
passed. `python scripts/check_promptset.py --next` validated 77 stages
and selected [56](../prompts/56_consumer-packaging.md). Refresh the
[consumer package review](prompt_56.md) for the ordinary reader.
Keep the [subset review](prompt_67.md) open until its inputs are current.

### Remaining evidence

Reopen this audit for each new mapping or adapter and repeat its
failure cases and the common replay.

| Open work | Evidence needed and retest |
| --- | --- |
| 35 named portion | Permitted `virtual-container` specification and independent sample. Check truncated headers, conflicting metadata and exact export. |
| 72 | [Offline mapping](prompt_36.md) passed. After 40, require `driver-register` at that pin. Cross-pair sources, vary lock evidence and interrupt between regions. |
| 73 | [Draft 0.9 Basic](prompt_73.md) has independent pairs. Both library framings and the logical CLI passed at `a6a94ce2`. Keep beta, unlocked-register mapping and draft bodies excluded. |
| 68 | [Offline mapping](prompt_37.md) passed. After 40 require `driver-multi` at the same pin. Replay ordered assembly, replacement and last-page damage during acquisition. Register-bearing members also need 72. |
| 38 | [Paired raw inputs](inputs/iso-mixed-v1.md) passed under both tags. Corrections remain unverified. Require independent pairs and applicable producer pins before adding ISO planning, file interpretation, semantic or special mappings. |
| 40 | Rechecked five [stage 40 logs](prompt_40.md#target-builds). At the reviewed pin Transport.cpp:566 mixes unsigned int and uint32_t in std::max. [10701de](https://github.com/janhavelka/OneWireEEPROM/commit/10701de37103af6d20d5ed204b5ff485d57f49dd) specifies the type, also seen at local upstream `a3028803` and `e05c65dc`. No new provider qualification or ESP run here. Review a corrected pin, rerun both host profiles, all four IDF targets and Arduino S3, then repeat this audit. |
| 41, 42, 69 | [33](prompt_33.md) supplies bridge edits. Independent mixed vectors for 41 remain missing. Require 40 and same-pin `driver-write` for execution and use [31](prompt_31.md) for extensions. Repeat page ordering, torn copies, persistence loss, restart and explicit recovery on both sizes. |

Repeat file and CLI suites on POSIX for symlinks and file-size limits.
Stage 70 needs a complete adapter and must compare [60's snapshots](prompt_60.md).
Repeat [56](prompt_56.md) on any adapter change. The [subset review](prompt_67.md)
remains open. Candidate distribution and target checks remain with 71 and 61.
Remote CI, including Linux sanitizer, 32-bit and Clang jobs, is deferred
by the owner until promptset end. Hardware, editor interoperability,
conformance, calibration and release gates remain open.
