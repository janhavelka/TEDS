# Prompt 20 — Implement polynomial calibration template 41

| Field | Value |
| --- | --- |
| Stage | 20 |
| Status | BLOCKED |
| Revision | 8a95a4a150731ada5a9d24f6293301bf34c62af5 |
| Outputs | `polynomial-41` |
| Checks | BLOCKED |
| Classes | source-review, host-test, target-build |

## Evidence

### Phase d acceptance

**Local acceptance passed on 2026-12-27 at `8a95a4a`.**
The [publication blocker](#next-action) affects all four handoffs.
The commit title and 14 paths match the request. The wrapper verified
main equal to origin/main at 03:37:16. Native receipt
`20261227-033639-native-44220` passed eight checks including 32/32
tests on the working changes over `0ff47bc`. Clean acceptance receipt
`20261227-033718-acceptance-59940` covers the committed revision above.

All nine checks passed with the Release configuration below. The 32
CTest tests included the polynomial worksheet, caller and 243-bit
example. Trial `ade471d4` verified 80 host archive members, the archive
regressions and all twelve clients, including the two separate calibration
links. The offline Basic example reported 40 logical bytes and 84 free.
Whitespace, prompt eligibility, repository validation, 802 prompt
regressions and the repository regressions passed. These receipts
cover the named inputs only.

### Earlier acceptance at 0ff47bc

**Local acceptance passed on 2026-12-27 at `0ff47bc`.** The phase c
request matches the title and all ten paths. Native receipt
`20261227-031928-native-15596` passed 32/32 on the changes over
`4c17f41`. The wrapper verified main equal to origin/main at 03:20:46.
Acceptance receipt `20261227-032051-acceptance-60456` records
`clean_source=true` on `0ff47bcc29a891f402e30272c22974c24e449d11`.
The later receipt above covers the revised package text and register.

All nine acceptance checks passed.

- Git whitespace, [Release configure and build](../prompts/VERIFICATION.md#native-code-and-consumers)
  and 32/32 CTest tests. MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1,
  C++17 with the [native warning flags](../../.github/workflows/ci.yml),
  examples and tests enabled, adapter off, four parallel jobs.
- `teds_polynomial_41` passed the worksheet and the expanded failure
  checks. `teds_polynomial_example` reported three terms in 243 bits
  and a second start of 49.9995%. The offline Basic example reported
  40 logical bytes and 84 free.
- `teds_consumers` trial `f11dd68d` checked 80 host archive members,
  archive regressions, installation and twelve [clients](../../tests/consumers.cmake).
  The two calibration clients selected their respective definitions
  and shared traversal. Both definitions stayed out of the other ten.
  The first phase d checkpoint cited this trial.
- CPython 3.12.10 passed `python -B scripts/check_promptset.py --next`,
  `python -B scripts/check_repository.py`, `python -B scripts/test_check_promptset.py`
  (802 cases) and `python -B tests/test_repository.py`.

### Template handoffs

| Branch | Decode | Encode |
| --- | --- | --- |
| `electrical` | PASS, domain 0 | PASS, domain 0 |
| `physical` | PASS, domain 1 | PASS, domain 1 |

Each result at `8a95a4a` uses the independent MIT
[worksheet](../../tests/fixtures/polynomial-41-v1.json) at SHA-256
`70784487d1ad4b3f44e86873fb28946bd882a1363ec12298c1ab24498f02fbab`.
The public calls cover isolated records. The internal traversal also
checks the [stage 17](prompt_17.md) `zero-ten-none` prefix in both
directions. Fresh writes require positive counts and finite numeric
requests. Retained writes preserve zero counts and nonfinite payloads.
These results establish no association or calibration admission.

The [manifest](../../data/templates-1451-4-2004.json) stays partial
pending [joint publication](#next-action). These two verified portions
identify the host caller and the package test used for the target links.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_polynomial_41.cpp", "sha256": "ce56114d50bc9e351b7e186d657d66f9dcc0153b1fe1af73afb30c004a13c60c"},
  "target-sdk": {"result": "PASS", "path": "tests/test_distribution.py", "sha256": "163efaf20609850e1e482856df05d5d07f0b92c2b6637707249b251435653249"}
}
~~~

### Phase c checkpoint, 2026-12-27

Reviewed the 39 paths from `5c6a3c1f9f59bfa5058f82c51e66d224d9693ed2`
to `4c17f417cfd449fff962462af2702a4a09e05721`. The phase b request matches the commit. The
wrapper verified main equal to origin/main at 02:54:33. Native receipt
`20261227-025323-native-53320` covers the working changes over
`5c6a3c1` with `clean_source=false`. Both inventories, whitespace,
Release configure and build, 32/32 CTest tests, prompt eligibility and
repository checks passed. Clean acceptance and handoffs were pending.

The CTest log for trial `35dd5290` shows 80 host archive members,
archive regressions and all twelve [clients](../../tests/consumers.cmake).
The polynomial and table clients each selected their own definition
and shared runtime. The other ten excluded both. The log also shows
the polynomial worksheet and the 243-bit example. The register kept
the prior host revision until the committed matrix passed.

### Phase b base, 2026-12-27

The [worksheet](../../tests/fixtures/polynomial-41-v1.json) was frozen
at `5c6a3c1` before implementation. The phase b checks below covered
working changes over that base.

### Sources and dependencies

- [Stage 14](prompt_14.md#schema-and-runtime-verdict) at
  `f019370f63e6f15aa50d5c725ae58e992cfd3c76` supplies the common
  identity, scalar, selector and runtime verdict. Compared the sources
  and tests at that revision. Only Template 40 and its umbrella include
  were added to the core before this base. The [Template 30](prompt_17.md)
  `zero-ten-none` prefix and its worksheet are unchanged. No alternative
  prerequisite or dependency on Template 40 handoffs.
- PyMuPDF 1.27.2.2 verified readable IEEE 1451.4-2004 base text under
  internal review permission. Rechecked Table A.19 p. 165, A.5 pp. 241–242,
  B.5.2.2 pp. 277–278, 7.3.4 and 7.4.5 against the
  [independent derivation](inputs/polynomial-41-v1.md). No verified
  corrections or redistribution of the publication. The fixture and
  original implementation are MIT. No ISO inference.
- Read all file sets at the four [comparison pins](../prompts/SOURCE_MAP.md).
  Compared those paths with local tracking refs. AT21CS11 `2cdf531c`
  and TMP1x2 `9cd8afe8` matched their pins on those paths. All four
  TMP11x paths differed at `892a93e6`, as did the three OneWireEEPROM
  documents at `8de5e9d5` (local HEAD `d6ef6cd3`). No peer code or
  driver dependency.

### Delivery and limits

[Descriptor v1](../../src/Polynomial41.h) supplies only the body.
[The traversal](../../src/Descriptor.cpp) checks the remaining bits
at each property and three optional array limits before iteration.
Each pass starts with the same caps. With n segments and k total terms,
the body consumes 9 + 20n + 39k bits, 3 + 4n + 3k work units, eight
scratch codes, n + k paths and 2 + 2(n + k) occurrences. The
[public API](../../include/TEDS/Polynomial41.h) projects DecodedResult v1
into caller arrays. The [implementation](../../src/Polynomial41.cpp)
shares [workspace and overlap checks](../../src/CalibrationStorage.h)
with Template 40. Workspace scales with caller bounds.

D085 follows the listing's two levels of StructArray under the nesting
exception in 7.3.4 p. 29. The six Cal properties
grant no permissions. Follow [the field rules](../templates.md#polynomial-calibration)
for S022, S024, D026, D033 and D065–D069. Start code 8190 reaches
100.737%, power code 126 reaches +31. All ones excludes a start, power
or Single. Both counts retain all codes. Zero flags an empty calibration
at either level. Reject fresh empty requests, retain unchanged codes
through the binding and continue past empty segments. Preserve order,
sign and nonfinite payloads without applying a correction.

### Phase b focused checks

- PASS with CPython 3.12.10. Repeated both offline calculations before
  coding. The frozen digest matched. Ran
  `python -B tests/check_polynomial_vectors.py` with output path
  `polynomial_vectors.inc` under the build directory. It checked the
  28 literal images and six large image hashes.
- PASS for [the caller](../../tests/test_polynomial_41.cpp) with
  MinGW GCC 15.1.0 using SSE and x87 and LLVM-MinGW 23.1.8 using
  x86-64, i686 and x86-64 ASan plus UBSan. Compile with the
  [workflow](../../.github/workflows/ci.yml) C++17 warning flags,
  `-O2`, include directories `include`, `src` and the generated include
  directory. Link Polynomial41, Voltage30, BasicTEDS, BasicIdentity,
  Descriptor, BitStream, Sections, SelectorBinding, Scalar and ScalarBinding
  from `src`. Run each executable. Use `-mfpmath=387` for x87 and
  `-O1` with the workflow sanitizer flags for ASan plus UBSan.
- Both `electrical` and `physical` passed literal decode, retained
  encode and representable fresh encode alone and after the 220-bit
  voltage prefix. Omissions preserve the suffix at 74 or 230.
  The unequal segments use 303 body bits and 380 or 536 whole bits.
  Checked 1,224 shorter limits, two malformed counts at 377, all eight
  rounding rows, three independent caps, missing or surplus inputs,
  short result slots, overlap, nonfinite requests and unchanged outputs.
  Each large image failed under caps of one. At 255 × 127 the isolated
  record used 1,268,201 bits in each domain.
- PASS with the same GCC flags for `test_descriptor`, `test_runtime_binding`,
  `test_mixed_audit`, `test_selector_binding`, `test_calibration_table_40`,
  `test_voltage_30` and `test_boundaries`. Add Calibration40, StorageImage,
  Prefix and ReadSource.
  Generate the respective includes with `tests/runtime_vectors.py`,
  `tests/selector_vectors.py`, `tests/check_calibration_table_vectors.py`
  and `tests/check_voltage_vectors.py` as in [CMake](../../CMakeLists.txt).
  The initial selector link omitted Prefix. Adding that unit fixed the
  standalone command.
- PASS for the [example](../../examples/host/polynomial.cpp), 243 bits
  and 49.9995% second start. Doxygen 1.13.2 passed `tests/Doxyfile` after
  separating the two result count comments. The expanded
  [inventory regression](../../tests/test_repository.py) passed via
  `check_inventories` on a disposable source copy. Refreshed the
  [stage 4](prompt_4.md) regression digest and [67](prompt_67.md)
  subject reference without extending either accepted scope.
- PASS for `python -B scripts/check_repository.py` in a disposable copy
  containing the new paths. Checked the 80 package paths, the 50 existing
  handoffs and the register changes. The clause map, Template 41 gap,
  runtime, selector and descriptor inputs, consumer matrix and verification
  guide changed twelve digests. The guide update adds no prefix or target
  result. `git diff --check` and `git diff --cached --check` passed with
  an empty index diff. `python -B scripts/check_promptset.py --next`
  selected stage 20.

### Phase c focused checks

- PASS on `4c17f41`. Repeated both [offline calculations](inputs/polynomial-41-v1.md)
  and `python -B tests/check_polynomial_vectors.py` with CPython 3.12.10.
  The frozen digest, 28 literal images, six large hashes, 1,224 cuts,
  two malformed counts and eight rounding rows agreed. Rechecked the
  LF digest of the definition and the unchanged stage 17 prefix.
  `python -B tests/check_voltage_vectors.py` passed 1,472 combinations.
  `python -B tests/check_calibration_table_vectors.py` passed 20 images
  and 536 pairs. The 16 peer comparisons matched the phase b results.
- PASS for `doxygen tests/Doxyfile` (1.13.2) and
  `python -B tests/test_host_runner.py`. Compared all 80 package inputs
  to `4c17f41` with checkout line endings normalized. The phase c edits
  leave those files unchanged. Updated the two SDK build references,
  the five open edition claims and the Template 41 review digest.
- PASS on the expanded caller over `4c17f41` in all five phase b builds.
  Use the absolute GCC path for x87. The LLVM tools directory also
  supplies a g++ launcher that rejected `-mfpmath=387`. The i686 binary
  initially picked up the wrong libc++.dll. Put the matching LLVM-MinGW
  target bin directory first on PATH at execution.
- A disposable public encoder probe passed on SSE and x87 with
  GCC 15.1.0 at `-O2`. For each adjacent start or power pair form the
  binary64 midpoint and both immediate neighbors. Compute endpoints
  as 123i / 10000 and i / 2 − 32 respectively. Compare distances in
  extended precision, choosing even codes on ties. Read the resulting
  bits at 83 and 103 in a single-term isolated record. Each build passed
  24,570 start requests (3,028 ties) and 378 power requests (126 ties).

### Package and target checks

#### Committed package at 8a95a4a

Repeated the [phase c procedure](#phase-c-links) on the accepted tree.
Both packers verified all 80 members and rejected the altered archives.
Compared all 80 inputs with Git and all unpacked component files with
the preceding phase d package, including the serialized manifest.
The contents matched.

| Archive | SHA-256 |
| --- | --- |
| PlatformIO Core 6.1.19 | `0d4532dfca30eaa5b4aeabd5847ec9604d1fd31ca3394a365bd3d8292981161f` |
| ESP-IDF 6.1.1 | `01e4316a2e8d8203962d901ee898cbab82dfbd7570c8064fb40ed1b7a835de6e` |

The first PlatformIO pack used Core 6.2.2. Repeated the pack and isolated
native client with the pinned managed 6.1.19 executable. Use the same
executable explicitly for Arduino when the writable Core directory
contains a different launcher. The S3 link from the unpacked component
used 21,584 RAM bytes and 282,105 flash bytes.

Verified the ESP-IDF revision below. Rebuilt raw and polynomial clients
for all four targets with GNU 15.2.0. Checked the component path in each
CMake cache. All eight binary sizes and symbol selections matched the
phase c results below. Updated the host, archive and standalone build
references in the [register](../../data/evidence.json). No hardware ran.

#### Earlier phase d comparison

All 80 package inputs matched between
`4c17f41` and `0ff47bc`. Verified the saved component digest and
unpacked bytes, including the serialized manifest. Rechecked the
eight binary sizes and target symbols below. The links cover `4c17f41`.

Repeated both packers on the updated README and change log over
`0ff47bc` with the commands below. Each verified 80 members and the
archive regressions. The isolated PlatformIO native client passed.
Only those two documents changed in the unpacked component.

| Working archive | SHA-256 |
| --- | --- |
| PlatformIO Core 6.1.19 | `02849dbadcd7f7085f0d74684114e2771ec0de4064416567e76c2cf7edf09da4` |
| ESP-IDF 6.1.1 | `959ce36ce131c699601f2e98fe678d4adb76c382b943da94b03ffc6379b18c84` |

#### Phase c links

PASS at `4c17f41`. Both packers checked 80 paths and bytes and rejected
the altered archives. Follow the [isolated procedure](prompt_15.md#target-and-distribution-evidence)
with the following inputs.

| Archive | SHA-256 |
| --- | --- |
| PlatformIO Core 6.1.19 | `5bc3e4c57c5dd00ebaaed995092e88ac132a4aa5c3b2a6cd72866da5db202a77` |
| ESP-IDF 6.1.1, component manager 3.1.3 | `670bf4e0ba3ddd5454382037e06d85ee2aef40e4c7d380431ba67ca5bbca8247` |

- `python -B tests/test_distribution.py` ran the isolated native 1.2.1
  client. Arduino S3 initially failed to open the default uv cache.
  Use the managed 6.1.19 executable with writable build-local Core,
  platform, packages and cache as in [stage 19](prompt_19.md#package-and-target-checks).
  `pio run -d B/component/examples/consumer -e esp32s3 -j 4` linked
  the raw client from the unpacked component with platform 55.3.311
  and Arduino 3.3.11 (21,584 RAM bytes, 282,105 flash bytes).
- Verified ESP-IDF `051e4c4eb20346e043cdd47bc388fde75ff8af63` and the
  local clangd against the SDK archive and checksum. Activated 6.1.1
  and ran `python -B tests/test_distribution.py --component B`.
  Built the packaged raw client via the Windows IDF launcher with GNU
  15.2.0. Saved each binary, ELF and map. For the second link change
  only the disposable client's main.cpp. Use the packaged polynomial
  example with main renamed to checkPolynomial, return zero after
  printing and print the return code from app_main.

| Target | Raw .bin bytes | Polynomial .bin bytes |
| --- | ---: | ---: |
| ESP32-S2 | 124704 | 158928 |
| ESP32-S3 | 153360 | 188064 |
| ESP32-P4 | 170272 | 211360 |
| ESP32-S31 | 153008 | 191936 |

Target `nm -C --defined-only` found the definition, workspace query,
measure, encode and decode only in the polynomial clients and
`inspectPrefixBits` only in the raw ones. Neither set linked sensor
definitions, Template 40 or a chip driver. No firmware ran.

## Review

### Phase b

Reread the [prompt](../prompts/20_polynomial-41.md) against the integrated
changes. Two parallel read-only reviews covered the base plus the working
implementation. The source reviewer rebuilt all literal records and large
hashes, confirmed roles, scales and maxima, and raised a grammar question
resolved in phase c. The caller reviewer traced bounds,
publication and overlap. Added fresh paired requests, missing segment
storage, surplus terms and separate byte-short staging and destination
checks. All five focused builds passed after those additions.

### Phase c at 4c17f41

Two fresh independent read-only reviews ran in parallel. The source
reviewer reconstructed the literal images, large hashes and unequal
cut map. The review found an omitted exception in the clause map.
Rechecked the base edition and locators above with PyMuPDF 1.27.2.2.
Clause 7.3.4 p. 29 allows another StructArray inside the repeated list.
A.5 pp. 241–242 uses exactly that structure. Corrected [D085](../decisions.md),
the [clause map](../ieee1451-4.md), [architecture](../architecture.md#bound-records)
and [stage 14 guidance](prompt_14.md#schema-and-runtime-verdict).
The common audit tested no Template 41 body. Refreshed the stage 14
reference in [67](prompt_67.md) without extending its accepted scope.

The caller reviewer traced nested limits, storage sharing with 40,
publication on failure, omitted definitions and installed selection.
Added the suggested decode check with room for all 20 occurrences
and no paths. The record and both output arrays retain their sentinels.
Also checked retained writes in both placements. A total cap of five
rejects the last count at bit 292 or 448 without changing the destination.
Six reproduces the exact image. Reread the prompt against the integrated
change. No production code change was needed.

The [inventory regression](../../tests/test_repository.py) passed via
`check_inventories` on a disposable copy. The register validated 143
claims and 50 existing handoffs. Substituting a zero digest in memory
for this report invalidated just the Template 41 gap. Changing the
clause map invalidated five edition gaps. The polynomial example or
consumer matrix affected only the host build claim. Both Git whitespace
checks passed and `python -B scripts/check_promptset.py --next`
selected 20.

### Phase d at 0ff47bc

Two fresh independent read-only reviews ran in parallel on
`5c6a3c1..0ff47bc`. The source reviewer independently reproduced the
28 literal images, six large hashes, 1,224 cut positions, two malformed
counts and eight rounding rows. The caller reviewer checked count and
workspace failures, retained requests, opaque suffixes, archive isolation
and receipt scope. Neither found a codec or fixture defect.

Reread the [prompt](../prompts/20_polynomial-41.md) against the integrated
change. PyMuPDF 1.27.2.2 reconfirmed internal access to the IEEE
1451.4-2004 base edition and the locators above, including the 7.3.4
nesting exception. Corrections remain unverified. Repeated the
[two independent calculations](inputs/polynomial-41-v1.md) and all
three phase c worksheet commands. The descriptor and fixture digests
matched. The stage 14 comparison and both stage 17 prefix rows still
apply. All 16 peer comparisons reproduced the phase b results.

Rechecked all 50 published handoffs and 144 register claims. The five
edition digests track the clause map. The verification guide changed
the prefix and standalone build digests without adding a target result.
Changing this report invalidated just the two Template 41 review gaps.

In a disposable copy, adding four rows to the partial report failed
producer validation. Marking it complete failed against the partial
manifest. Marking the definition implemented then failed against the
two review gaps. Replacing those gaps with the four matching member
claims passed `python -B scripts/check_repository.py` with 54 handoffs
and 146 claims. All 50 earlier rows were unchanged. Appending a newline
to the report, Polynomial41.cpp, the C++ test or the fixture checker
in turn invalidated exactly those four claims. No trial rows were
published.

`doxygen tests/Doxyfile` (1.13.2), `python -B tests/test_host_runner.py`
and both Git whitespace checks passed. The index diff was empty.
`python -B scripts/check_promptset.py --next` selected stage 20.

### Phase d at 8a95a4a

Two new independent read-only reviews ran in parallel on
`5c6a3c1..8a95a4a`, including the 14 changed paths since `0ff47bc`.
The source reviewer reproduced all 28 literal images, six large hashes,
1,224 truncation positions, two malformed counts and eight rounding
cases. The caller reviewer traced the three limits, retained writes,
workspace and archive selection. Both confirmed the publication problem.
Neither found a codec or fixture defect.

Rechecked IEEE 1451.4-2004 with PyMuPDF 1.27.2.2 at the cited locators,
including 7.3.4, Table 6 and 7.4.5. Corrections remain unverified.
Repeated both independent calculations and the three phase c worksheet
commands. The unequal case occupies 380 or 536 bits. A total cap of
five stops at 292 or 448. The maximum isolated image uses 1,268,201
bits. Rechecked the stage 14 bindings, both stage 17 prefix rows,
all 16 peer comparisons, 50 published handoffs and 144 register claims.
Doxygen and the host runner regression passed again.

Repeated the disposable publication test. The first attempt retained
the old report revision and failed the producer check. Using `8a95a4a`
in the report, index and four rows together with the implemented
manifest and matching evidence passed repository validation with 54
handoffs and 146 claims. The same four file changes tested above
each invalidated the four trial claims. No trial rows were published.

Reread the prompt against the integrated changes. On the blocked
checkpoint, both Git whitespace checks and
`python -B scripts/check_repository.py` passed. The two gap digests
and three build digests changed. All 50 published rows remain intact.
`python -B scripts/check_promptset.py --next` selected stage 67.

## Next action

**BLOCKED until the wrapper supports a checked joint update of the
report and both JSON files.** As in [stage 19](prompt_19.md#next-action),
the [prompt checker](../../scripts/check_promptset.py) requires a complete
single-template producer and an implemented [manifest](../../data/templates-1451-4-2004.json)
entry together. The [evidence checker](../../scripts/check_evidence.py)
requires matching member claims and pins the entire report even for the
two review gaps. The wrapper permits only documentation at completion
and classifies both JSON files as source.

When joint publication is available, repeat clean acceptance on
synchronized source and replay the worksheet. Publish electrical and
physical decode and encode rows with matching revisions, implementation
paths and refreshed digests. Recheck both validators and affected consumers.
Keep both verified portions in the [local audit](prompt_67.md).

Stage 22 owns wider sensor combinations. Repeat package and target
checks under [verification](../prompts/VERIFICATION.md) on any changed
package. Stage 57 needs target resource measurements. Stage 59 needs
permitted exchange fixtures from two named editors. Physical operation,
calibration admission and conformance remain open. Remote CI is deferred
by the owner to promptset end. No release qualification.
