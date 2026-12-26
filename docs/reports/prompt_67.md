# Prompt 67 — Review the tested subset and outstanding evidence

| Field | Value |
| --- | --- |
| Stage | 67 |
| Status | PARTIAL |
| Revision | 05ee1e3ee40e1b47e258fc86fed619e2b3cb5936 |
| Outputs | `tested-subset-review` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

**Local verdict, 2026-12-26.** The offline reader can preserve an entire
capture and inspect a raw IEEE 1451.4-2004 prefix. Even a matching page
checksum and an in-range template number supply no decoded body, verified
identity, calibration or permission to operate a device. Host consumers,
simulated region access and synthetic conversion mechanisms passed the
focused checks below. One geometric conversion needed repair.

Phase b covers the listed base and the working changes described below.
The wrapper verified main equal to origin/main at that base. Its three
paths match request `20261226-024550`. Documentation receipt
`20261226-025431-docs-109804` passed 7/7 over `f95408aa`. Acceptance
`20261226-024550-acceptance-29260` passed 9/9 on clean `f95408aa`,
including 13/13 native tests, seven clients and the offline example.
Only the stage 60 report, index and progress changed between those commits.
Neither receipt covers this repair. Full review and acceptance remain open.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_scalar.cpp", "sha256": "1438035f60f0d5647fe7582c8f7b81bd7a19f72b3c5c504aecaeb0e88f4d431c"}
}
~~~

### Reviewed inputs

Checked the [sequence](../prompts/SEQUENCE.json), original prompts,
[handoffs](../prompts/HANDOFFS.md) and [requirements](../requirements.md).
All 19 earlier reports with evidence have an ancestor revision and a
matching successful local acceptance receipt. Checked their result files,
including both verified portions of blocked 35, and the earlier audit
references. No alternative prerequisite or template selection applies.
The [index](index.md) gives full tested revisions.

| Subjects and tested commits | Scope carried forward and changes checked |
| --- | --- |
| [1](prompt_1.md) `43c9ecb4`, [2](prompt_2.md) `faa5b043`, [3](prompt_3.md) `03248c50`, [4](prompt_4.md) `ca422639` | Replayed the [caller](reader-walkthrough.md). Checked the host runner, evolving repository tests and [register](evidence-register.md). The original API at `78737c84` predates the current borrowed views. |
| [5](prompt_5.md) `9bbbb8b5`, [6](prompt_6.md) `ce504f3c`, [7](prompt_7.md) `1aaf6465`, [8](prompt_8.md) `25cdde35` | The five raw implementations and [fault replay](raw-reader-replay.md) match 8. Later boundary and reader tests include allocation profiles and the shared fake from 39. |
| [11](prompt_11.md) `3e16eecf`, [12](prompt_12.md) `5ff91d9e`, [13](prompt_13.md) `a289d809` | 13 extracted scalar validation and interpretation. Retested the conversion repair with Descriptor v1 and DecodedResult v1. Synthetic framing and definitions only. |
| [35](prompt_35.md) `1ba5b793`, [39](prompt_39.md) `d2dc4c1d`, [43](prompt_43.md) `7603b20d`, [44](prompt_44.md) `834d1554` | `audit-storage` covers raw-dump and logical-image, the fake and CLI. File helper, fake, region implementation and replay match 44. The region header gained a namespace comment. The CLI now consumes 54. |
| [54](prompt_54.md) `b39628a6`, [55](prompt_55.md) `06515c79` | `audit-editions` covers raw projection, expiry, export and refusal. Projection, inspector and both refusal tests match 55. |
| [56](prompt_56.md) `b286b7b8`, [60](prompt_60.md) `f95408aa` | `consumer-packaging` gained five port files and the seventh client for `port-snapshot`. The selection probe is unchanged. The two-file remote receiver is independent of the local owner. |

Read the 16 paths and four licences at the immutable [source map](../prompts/SOURCE_MAP.md)
pins using read-only Git. MIT permits comparison of those original files
with notices. AT21CS11 and TMP1x2 match local upstream refs. All four
TMP11x paths differ at `7ca35e4d` and all three OneWireEEPROM documents
at `cd2e0489`. The latter has CRC, ROM and types in production. Its
local HEAD differs. Neither is a reviewed provider. The historical
`27713de`, `9c7181d`, `5152e44` and `5bdcab4` comparisons confer no
driver capability. No sibling code or private input was imported.

### Claim boundaries

Used the [recorded clause interpretations](../format-baseline.md),
[fixture provenance](../../tests/README.md) and [source records](../references/sources.json).
The owner's [standards review](../audit-2026-12-16-standards.md) supplies
locators. No new licensed access, permission, corrections review or
independent full record was established. The MMF example supports only
the first 74 bits. Other replay bytes are synthetic.

| Requirements | Operation and limit |
| --- | --- |
| R002, R003, R014 | LSB-first read/write, widths 1–64. Both raw Basic directions preserve manufacturer, model, letter code, version and serial at offsets 0/14/29/34/40 with widths 14/15/5/6/24 (5.1.1, Tables 2–3). Raw patterns include reserved values. No Chr5 conversion or registration check. |
| R007, R018, R020 | Inspection only (6.3.1 Table 4, 6.5, 7.2.2, Table A.1). Outside 17–16381 stop after 14 bits. Ordinary Basic alone stops at 64. Selectors 1–3 stop at 66. Selector 0 retains all first IDs at 74 and flags those outside 25–43. No scan into a body. Truncation leaves outputs unchanged. |
| R004, R005, R017, R021, R023 | Simple 32/31 mapping in both directions. Check every page before extraction. Encode complete caller blocks. Plan rounded bytes, residual bits and fit separately. Subsets need a separate non-1451.4 profile. The 8-byte register plus 32-byte page helper covers the combined sum and 39 logical bytes (5.1.2, 6.2.2). No lock detection, automatic fill, device pairing or node assembly. Balanced corruption can pass the sum. |
| R011, R012, R016, R022 | Single bounded read with optional owner checks. Scratch can change on failure. The optional region contract needs two fresh equal captures under one lease, successful cleanup and final checks. Passive footprint and protection checks plus synthetic interruption states only. No programming, durable backup or recovery implementation. |
| R025, R028 | Host files and CLI preserve complete originals through opaque input or failed inspection. Comparison and new-file export include padding and checksums. Projection requires a live owner key. No reduced-view writeback. The port example separates manual declarations, imports, raw observations and copied display facts. |
| R006, R008, R010 | Internal signed, unsigned, binary32, linear and geometric conversions, section traversal and descriptor sizing, inspection, decode and body write use invented fields. Inspection retains validated sections. Failed complete decode publishes none. No normative types, units, TDL compiler, calibration or whole-record editing. |
| R009, R015, R019, R026, R027 | Of 15 publications, four companions have no edition tag. Only the 2004 mixed-mode tag enables format operations. The [edition matrix](prompt_55.md#edition-and-profile-exclusions) applies in both directions to each missing codec. All 20 [2024 topics](prompt_55.md#2024-topic-reconciliation) lack codecs, including the separately inventoried location fields. Only framing has source review. |
| R001, R024, R013 | C++17 host archive and consumer selection, including adapter omission. No current SDK archive, target link, board measurement, physical reader or interoperability verdict. |

All 19 [templates](../templates.md) remain planned. No branch has
either a decode or encode handoff. This includes 33/31/30, calibration
40–42 and groups 32/39, 34–35, 36–38, 25/26/43 and 27–29. The register
has 91 claims across 41 coverage entries, with 19 regressions, three
build records, four exclusions and 65 gaps. Build records and older CI
in reports 2–8 and the [foundation](../verification.md#standalone-build-evidence)
apply only to their tested commits. No current target evidence follows.

### Focused checks and consumer substitutions

Windows, Python 3.12.10, MinGW GCC 15.1.0, CMake 4.0.1 and Ninja 1.12.1.
Used a fresh `audit67-b-030705` in the assigned build directory. PASS
below applies to the focused host checks, including a second archive
after the repair and public example changes.

- **packaging**. Ran `python -B tests/test_distribution.py --host DIR`
  with a fresh directory per run. Both manifests matched the tracked
  inventory. All 50 files matched byte for byte. All 27 archive rejection
  cases passed.
  Final local tarball SHA-256
  `85b2cb678f598a99fd758ee1acb4e8563da9daca9010c8780ad18121ccf2f33a`
  identifies this run only. The [matrix](../../tests/consumers.cmake)
  also checks dirty and relocated installs and version selection via
  the wrapper's native test. The installed region client exercises
  capacity and invalid preflight. Repeated reads require the test fake.
- **storage-verdict**. Ran [region failures](../../tests/test_region.cpp)
  and [route replay](../../tests/test_storage_routes.cpp) against the
  unpacked code. The same 64/73/74 limits gave Basic only, truncation
  at bit 66/index 6 and ID 25 from RAM, file and both simulated chips.
  DS2431 and original DS24B33 preserved separate bindings, 20/80 reads
  and 992/3968 available bits. Unequal repeats, changed epochs and failed
  cleanup withheld publication. A bad last page prevented logical output.
- **edition-verdict**. Ran [projection](../../tests/test_projection.cpp)
  and `python -B tests/test_inspector.py INSPECTOR`. Expired handles
  returned no view. All ten other tags and Unspecified refused prefix
  inspection. Bound opaque originals remained exportable while live.
  Host mapping refused the ten unsupported publication tags without
  publishing decoded fields.
- **consumer-handoff**. Ran both port examples and
  `python -B tests/test_port.py PORT_TEST INSPECTOR`. Four prefix
  comparisons and four mapping diagnostics passed. Late completion,
  replacement, pending, unreadable or missing expected owner records and
  stale remote updates withheld use. Port 2 stayed usable. No measurement
  control or calibration followed.

To reproduce the link checks, compile each unpacked `src/*.cpp` separately
with the [stage 60 flags](prompt_60.md#focused-checks) and unpacked
include root. Use `ar rcs libcore.a` with those eight objects and a
separate archive for Region. Link each caller below with
`-Wl,-Map,client.map` in its own output directory and inspect that map
and `nm -C --defined-only`. Use the adapter include root for region tests,
`-municode` for the MinGW inspector and `-Isrc` for internal tests.
Link RawFile.cpp with the inspector and route replay, and Owner.cpp
with the local port and port test. The [CMake registrations](../../CMakeLists.txt)
give the corresponding test files and include paths.

| Substitution | Calls and actual archive members |
| --- | --- |
| Logical bytes | [Minimal selection](../../tests/selection.cpp) with `EXPECTED_VERSION` set to the package string. Projection calls `inspectPrefixBits`. Prefix, BasicTEDS and BitStream only. |
| File or paged dump | Inspector and projection test added StorageImage. `RawFile::logical` uses `decodePagedImage` for pages. Changing the edition requires no new capture. |
| Callback or local port | [Stage 1 replay](reader-walkthrough.md#replay) and local owner added ReadSource to those four. Replacing the source at the final transfer withheld the new view. The walkthrough's first ID is 33. |
| Simulated chip | Region and storage route tests added Region to those five. Change the binding and capacity. Both use `readSnapshot` and the offline mapper. |
| Template selection | Synthetic descriptor test linked Descriptor, Sections, Scalar and BitStream. Omitting its table left 40 bits opaque from bit 2. None of the raw callers pulled in these three internal mechanisms. |
| Disabled or remote | Consumer main with `READER_DISABLED` and receiver built from just Remote.h and remote.cpp each linked neither library. |

The CLI and port owner call the same projection. Basic owns one field
layout for both directions. Prefix delegates to it. The simulated adapter
does no template dispatch. Found no duplicate parser, production template
table, driver or SDK dependency in these paths.

Independently packed 61, 70, 1, 2, 514, 0, 25 and 63 by shifting
to bits 0, 14, 29, 34, 40, 64, 66 and 74. Replayed the
[example](../../examples/README.md#offline-inspector) and swept 0–74
meaningful bits, 256 IDs, three other selectors and 19 nonordinary first
values. All matched. Added 20 zero bytes and A5 to the ten-byte payload.
Checksum 01, zero middle pages and a last page of FF, 30 zeros and 01
gave four and sixteen pages. All 40 alternate edition/layout/size checks
refused interpretation. Flipping bit zero of byte 31 on each page in
turn caused 20 mapping failures even at 64 bits. Both damaged final-page
exports matched exactly. Ordinary MinGW paths worked. Extended drive
paths and stream names returned exit 2.

## Review

Two independent read-only reviews ran concurrently at `05ee1e3e`.
The source reviewer reconstructed the prefix and page arithmetic and
identified the [geometric overflow](../functional-audit-2026-12-25.md).
The consumer reviewer checked failures, maps and packaging. Confirmed
the outdated tooling inventory and ambiguous SDK, lock and fill claims
against the manifests, CMake registration, Region and StorageImage.
Updated the [tooling plan](../tooling-plan.md), architecture, format and
consumer guides, README, example and changelog. Reread the complete
[prompt](../prompts/67_final-independent-audit.md) against the working
diff. `git diff --check` passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected 67.

### Geometric conversion

The extended [scalar test](../../tests/test_scalar.cpp) failed on the
base. A temporary single stored field using the descriptor test's
dispatch decoded `3D` at six bits as `OutOfRange` before the repair.
The two-bit code 3 should give 2²⁰⁰ for start 2⁻¹⁰⁰⁰ and ratio 2⁴⁰⁰.
An intermediate power of 2¹²⁰⁰ overflowed. A first split-power fix
passed that case but a fresh numeric reviewer found a rounded overflow
at the largest double. Confirmed with exact Python fractions and GCC.

[Scalar.cpp](../../src/Scalar.cpp) now normalizes factors, carries the
product residual through at most 32 iterations and applies the binary
exponent at the end for large powers with small starts. The logarithm
only selects the evaluation path. D066 still compares distances in
field units. A further independent review checked bounds and the revised
products. This supplies no general correctly rounded math guarantee.

Repeated the [scalar](prompt_11.md#focused-checks) and
[descriptor](prompt_13.md#behavior-and-checks) GCC tests with default math and
`-mfpmath=387` on this 64-bit host. All four runs passed. The descriptor
probe decoded the expected value, encoded it over `31` at bit 2 to
recover `3D` and preserved `31` on genuine overflow with ratio 2⁷⁰⁰.
The [fixed vectors](../../tests/README.md#synthetic-scalar-fields)
include both exponent parities, the adjacent overflow and all 511
usable powers from the [structure audit](../audit-2026-12-25-structure.md).

Separately, 1,408 endpoint comparisons passed. Use Python Random(67),
widths 2–12, each with and without the maximum code excluded. For each
last usable code n, draw 16 ratios `2**(uniform(1030,2020)/n)`. Use
the largest double divided by the exact rational power, rounded to
double, both neighbors and `2**randint(-1022,-1000)` as starts per draw.
Compared the exact Fraction product rounded once with the decoded
endpoint or overflow rejection. Each accepted endpoint encoded back
to n with zero error.

Refreshed the scalar test pin in 11 and only the scalar and descriptor
review digests in [evidence.json](../../data/evidence.json). Original
fixture revisions remain historical. `check_evidence`,
`python -B scripts/generate_version.py --check`,
`python -B tests/test_host_runner.py` and Doxygen 1.13.2 with
`tests/Doxyfile` and temporary output passed.

The structure audit also identifies limits in automatic drift detection.
Compared BasicTEDS.h with stage 8 and RegionOwner.h, ReaderDevice.h and
Region.cpp with 39 directly. They match. Checked all 19 catalogue ranges
against the inventory and all 16 sensor maxima plus 69 framing bits,
rounded bytes and free bytes against the sizing tables. No mismatch.
Repeat these comparisons on change. The digest and budget checkers alone
do not cover every such input.

## Next action

Review the full committed change against [67](../prompts/67_final-independent-audit.md)
and repeat the focused checks before clean wrapper acceptance. Record
the complete audit scope only at closure. Repeat this review whenever
deliveries change. The wrapper owns checks, commit and sync.

- **Codec and file gaps.** Follow the [input table](../prompts/PROGRESS.md#external-inputs)
  and [edition matrix](prompt_55.md#edition-and-profile-exclusions).
  Obtain permitted text and corrections for 9, then independent mixed
  vectors for 10, 74–76 and 14. Test each definition alone and omitted,
  both directions per branch. Include reviewed TDL files for 23–24.
  Recheck 18, 22, 30 and 31–34. For 35 supply the named specification
  and independent sample. Repeat truncation, conflict and export tests.
  Retest POSIX aliases and interrupted output on Linux.
- **Storage and interfaces.** Use the [storage prerequisites](prompt_44.md#next-action)
  for 36–38, 40–42, 68–69 and 72–73. No reviewed chip access pin
  exists. After transport tests on one driver commit, repeat 56 and
  run 70 including the port cases. No driver-only, register pairing,
  multi-node, maintenance, recovery or draft verdict exists.
- **Independent exchange and products.** No reports for 57–59 or 62–66.
  Resume 57 with a verified target SDK, enabled and omitted builds,
  resource measurements and link maps for the selected firmware.
  Require two named independent editors and permitted branch fixtures
  for bridge 58 and each exchange in 59. Require the exact stage 33 edit
  evidence for edited re-import. Follow the [product matrix](../consumer-integration.md#port-snapshot-readiness)
  for SensorCore 142–145, regenerated FieldCore profiles and local and
  remote MachineCore separately. All remain unmet. For each authorized
  Class 2, maintenance, Class 1 or multi-node campaign require its own
  [tag, target, setup, reader and measurements](index.md#physical-campaigns).
  No product, hardware or independent editor was operated.
- **Distribution and release.** Remote CI deferred by owner to promptset
  end. No reports for 71 or 61. After restoration on synchronized main,
  use the [workflow](../../.github/workflows/ci.yml) and
  [verification procedure](../prompts/VERIFICATION.md) on a reviewed
  candidate. Verify PlatformIO 6.1.19 and ESP-IDF 6.1.1 packages, both
  digests, isolated clients, Arduino S3 and IDF S2/S3/P4/S31 builds.
  Run 71 before 61 with current report references, native, sanitizer,
  32-bit, Clang and documentation jobs. Repeat on changed inputs.
  The separate D053 release check needs 34, 61, 70 and 71 at that
  revision plus 66 for physical claims. No release or adoption approval.
