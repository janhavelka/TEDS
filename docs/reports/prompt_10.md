# Prompt 10 — Validate Basic TEDS identity and Chr5

| Field | Value |
| --- | --- |
| Stage | 10 |
| Status | COMPLETE |
| Revision | 6a449979e5635583e2f00f28eae838fffba8dabd |
| Outputs | `basic-identity` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Retest on 2026-12-26

Ordinary writes now report width and letter errors in wire order.
[Stage 14](prompt_14.md) records the correction and rerun. The passing
result below pins the extended test. Earlier receipts apply to their
original revisions.

### Phase d acceptance

On 2026-12-26 the six paths and title in request `20261226-123704`
matched `6a449979`. The wrapper verified main equal to origin/main.
Native receipt `20261226-124540-native-55504` passed 8/8 on the edits
over `c8213176`, including a rebuild of the identity test. Clean acceptance
`20261226-124615-acceptance-93756` passed 9/9 on the full revision above.
The closure changes cover this report, its index and the progress ledger.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_identity.cpp", "sha256": "d50f2cd17f58b3bd5dd7f4575f72e8876451e8141e4324bac3b2981042367f34"}
}
~~~

Windows, MinGW GCC 15.1.0, CMake and CTest 4.0.1, Ninja 1.12.1,
Python 3.12.10. The wrapper's [local checks](../prompts/VERIFICATION.md)
passed Git whitespace, Release configure and build, 16/16 CTest,
the offline example, eligibility, the repository checker, 802 prompt
checks and the repository regressions. Ninja reused current objects.

- `teds_identity` and `teds_basic_vectors` passed with the phase c
  boundary cases and v1 worksheet. The consumer test verified 52 archive
  members and five raw link modes. Disabled and remote clients omitted
  TEDS. `nm -C --defined-only` confirmed that the identity test contained
  all five new functions. The inspector, projection, embedded, port and
  port test executables contained none of them.
- Built a temporary caller in `identity10-d-124614` with the phase b
  compiler flags and the accepted `libteds.a`. Tested every combination
  of 14-bit selector and Chr5 code at 65 bits. Set model, version number
  and serial to their maxima and copied the selector's low bit to bit 64.
  All 524,288 cases passed. Ordinary reads gave 98,190 warnings.
  Exactly 425,490 writes succeeded and preserved byte nine. All refusals
  preserved the destination. The 608 nonordinary reads stopped at the
  selector with the expected status.
- `python -B tests/test_host_runner.py` and Doxygen 1.13.2 with
  `tests/Doxyfile` and a separate output directory passed. MinGW lacked
  symlink creation in `teds_raw_file`. Repeat that test on a host with
  symlink support for the file export cases.
- Rechecked the base edition, printed date and cited locators with
  PyMuPDF 1.27.2.2, including J.1–2 on pp. 380–382. All 32 Table 9
  cells matched the worksheet. Recovered all 35 field tuples by
  successive division. Stage 9, worksheet and test digests matched.
  The comparison pins and upstream differences below still apply.

### Phase c, 2026-12-26

The 27 paths and title in request `20261226-122206` match `c8213176`.
The wrapper verified main equal to origin/main at that revision. Native
receipt `20261226-123434-native-100704` passed 8/8 on working changes over
`cfa8ce72`, including 16/16 Release tests. The log includes both new tests
and `teds_consumers`.

### Phase b, 2026-12-26

The focused host results below cover working changes over worksheet
revision `cfa8ce727c1a36d0b3c5f83e2edc6992cfc19067`.
The [stage 9](prompt_9.md) handoff at
`b7ec2e8e35f50af5ba331e073cb5b722f4f0e6cf` is the sole prerequisite.
The [logical review](mixed-mode-evidence.md), clause map, coverage and
five full-codec gap rows matched that revision at entry. Later register
changes concerned consumer checks. No alternative or template applies.

Rechecked the private IEEE 1451.4-2004 base edition (printed date
14 December 2004) with PyMuPDF 1.27.2.2 under the owner's internal
review permission. Updated the [input ledger](../prompts/PROGRESS.md#external-inputs).
The [publisher entry](https://standards.ieee.org/ieee/1451.4/2168/)
and search for amendments and errata did not establish applicable
corrections. Keep [Q001](../open-questions.md) open. No redistribution.

- 5.1.1, Tables 2–3, pp. 10–12 and 7.1.4, p. 23. Use the field labels
  and widths for the two inconsistent serial ranges. Model 32767,
  version 63 and serial 16777215 are ordinary values (D067).
- 6.3.1, Table 4 and 6.5, pp. 18–20. Classify just 14 bits. Only
  17–16381 continue. Beta is malformed. Other nonordinary starts
  remain unsupported at field zero, including 16382 (D025, D027, D077).
  Preserve the caller's node. No alternate body was qualified.
- 7.4.5.2.5, Table 9, pp. 34–35 and Annex J, pp. 381–382. All 32
  characters map. Table 2 governs requested letters despite J.2's space.
  Read warnings preserve the raw code (D030, D068). Assignment needs a
  reviewed list revision. Authenticity requires separate owner evidence.

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
licences at the table pins, plus the two later driver contracts at
`9c7181de` and `5152e445` and the original Basic header at `78737c84`.
Compared with local upstream refs. AT21CS11 `5ba8ab7c` and TMP1x2
`9cd8afe8` matched. All four TMP11x paths differed at `7dc47471` and
all three OneWireEEPROM documents and both later contracts differed at
`c4678cdd`. No peer implementation or driver imported.

### Delivery and focused checks

[BasicTEDS.h](../../include/TEDS/BasicTEDS.h) exposes selector inspection,
ordinary decode and encode and single-character conversions.
[BasicIdentity.cpp](../../src/BasicIdentity.cpp) owns the policy and
alphabet. [BasicTEDS.cpp](../../src/BasicTEDS.cpp) preflights widths before
packing and shares the [start reader and extents](../../src/BasicLayout.h)
with [Prefix.cpp](../../src/Prefix.cpp). The raw projection, inspector
and firmware examples remain raw. The [reader guide](../reader-api.md#ordinary-basic-identity)
shows the separate call.

Windows, Python 3.12.10, MinGW GCC 15.1.0. Focused binaries were built
in `identity10-b-122206` with C++17, `-O2 -DNDEBUG -Wall -Wextra
-Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude`.

- Before implementation and after integration, `python tests/check_basic_vectors.py`
  passed. The [MIT worksheet v1](../../tests/fixtures/basic-identity-v1.json)
  has SHA-256 `9fe2b03332c12295ed1d99f5a66586352b4a113542a0f599c762970eb2b32f44`.
  Reproduced the independent [field placement](../prompts/EVIDENCE.md#basic-identity-worksheet)
  with bit strings and octet arithmetic. This input covers stage 10 only.
- Directly linked [test_identity.cpp](../../tests/test_identity.cpp) with
  BitStream, BasicTEDS, Prefix and BasicIdentity. Passed all three literal
  cases and 32 letter cases in both directions, including six warnings,
  six refusals and raw reproduction. All 16384 starts, every 0–63 bit
  cut and write limit, 0–7 byte capacities, overflows, unsupported edition,
  guards and unchanged outputs passed. Registered `teds_identity` and
  `teds_basic_vectors` in [CTest](../../CMakeLists.txt).
- Built [selection.cpp](../../tests/selection.cpp) with the same raw sources
  alone and `EXPECTED_VERSION` set to the package string. It ran and
  `nm -C` showed prefix inspection with no Chr5 or BasicIdentity symbol.
  Repeated both client links against a four-object `ar rcs` archive.
  Both ran. The linker maps and symbols included BasicIdentity and
  Chr5 only for the identity test.
  Added the archive exclusion to [consumer checks](../../tests/consumers.cmake).
  A temporary caller compiled the guide snippet. At 65 bits it read H
  while the raw prefix truncated. At 64 a space warned, the raw projection
  stayed unknown and writing Z preserved byte nine.
- `doxygen tests/Doxyfile` passed (1.13.2). `validate_exports` matched both
  manifests to 52 package paths including the new source and private header.
  The shared [CMake list](../../cmake/TEDSSources.cmake) includes the source.
- `check_evidence` passed 92 claims with 65 gaps. Refreshed six raw
  dependencies, five clause-map gap digests and the native consumer check.
  [check_inventories](../../tests/test_repository.py) passed in a disposable
  copy, including fixture substitution, self-roundtrip rejection and the
  seven claims affected by the shared header. Refreshed the shared test
  digest in [4](prompt_4.md). The [prior audit](prompt_67.md) excluded 10
  and needs a new local review. Earlier checks retain their original scope.

## Review

### Phase b review

Reread [prompt 10](../prompts/10_basic-identity.md) against the integrated
diff. Two independent read-only reviewers worked in parallel over
`cfa8ce72`. The source reviewer confirmed the locators and recovered
all 35 worksheet tuples independently. The caller reviewer checked
status precedence, failure preservation, raw linkage and both manifests.
Both identified an unused constant in the test. Reproduced the failure
with `-Wunused-const-variable=1 -Werror`, removed it and repeated both
focused builds and runs with that warning enabled. No Clang result claimed.
`git diff --check` passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected 10.

### Phase c independent review and fixes

Two fresh read-only reviewers worked in parallel on `493ffba7..c8213176`,
including the worksheet preparation. Both reviews finished.

- The source reviewer confirmed the base edition, locators, 35 worksheet
  cases and fixture scope. The [standards map](../standards-map.md)
  still listed only raw prefix and image operations. Updated the IEEE
  row to include ordinary identity and Chr5. ISO parity remains open.
  The raw-only description in the unchanged [stage 9 review](mixed-mode-evidence.md)
  describes its `b7ec2e8e` snapshot. All five full-codec gaps still stand.
- The caller reviewer checked failure outputs, registration of both tests,
  manifests and raw links. The 65-bit read was missing from the permanent
  tests. Added a check that the identity succeeds with H while prefix
  inspection fails at bit 64, index 5. Both preserve the input. Also
  checked refusal of a 65-bit output extent over eight bytes and unchanged
  selector results for invalid extents, null input and an unsupported tag.
  A temporary decoder that truncated at 65 bits passed the previous test
  and failed the new one on the trailing bit. The production code passed.

Rechecked the cited clauses with PyMuPDF 1.27.2.2, including Table 2
maxima, all 32 Table 9 cells and J.2 on p. 382. The
[publisher entry](https://standards.ieee.org/ieee/1451.4/2168/)
lists 6 December 2004 and the copy prints 14 December. Corrections
remain unverified. Repeated the comparison reads above with
the same upstream differences. Verified the stage 9 review digest and
the unchanged v1 worksheet at their respective revisions.

Focused checks passed in `identity10-c-123704` with the phase b tools
and flags plus `-Wunused-const-variable=1`.

- `python -B tests/check_basic_vectors.py` passed. Independently recovered
  all 35 field tuples by successive division by each field's radix.
- Compiled the nine sources in the shared list with `g++ -c`, assembled
  `review.a` with `ar rcs` and linked each caller with its own GNU map.
  Ran the identity, selection, projection, embedded and firmware example
  binaries. Ran `tests/test_inspector.py`, the [98-call recipe](mixed-mode-evidence.md#independent-offset-check)
  and `tests/test_port.py` against the inspector and port test as applicable.
  The maps and `nm -C --defined-only` showed prefix inspection in all
  seven links. Only the identity test pulled in BasicIdentity and the
  five new functions. This retests the raw host paths of 43, 54, 57 and
  60. Stage 57 target measurements remain tied to their original inputs.
- `python -B tests/test_distribution.py --host WORK/package` verified
  52 members and archive regressions. Rebuilt and ran the identity test
  against the unpacked headers and four required sources. Refreshed only
  the identity claim digest in the register. `check_evidence` passed
  92 claims with 65 gaps. `check_inventories` passed on the disposable
  copy. `doxygen tests/Doxyfile` passed.
- Reread [prompt 10](../prompts/10_basic-identity.md) against the full
  diff. Git whitespace checks passed. `python scripts/check_promptset.py --next`
  validated 77 stages and selected 10.

### Phase d review

Two fresh read-only reviewers worked in parallel on `493ffba7..6a449979`.
The source reviewer independently packed and unpacked the worksheet
and checked field ranges, special starts, Chr5 and evidence scope.
The caller reviewer verified error paths, preservation, the trailing
bit test, CTest registration, packaging and raw isolation against the acceptance
logs. Neither found an outstanding defect. Reread [prompt 10](../prompts/10_basic-identity.md)
against the integrated changes. No source repair was needed.

## Next action

Retest any future semantic integration separately from
the raw consumer paths. Stage 74 can reuse Chr5 after
its own independent inputs arrive. Stages 75–76 own record framing.
After closure, `python scripts/check_promptset.py --next` selected
[67](prompt_67.md) for a local review including this delivery.
The owner defers remote CI to promptset end. For
Clang, sanitizers, 32-bit and SDK jobs use the [workflow](../../.github/workflows/ci.yml)
on the synchronized candidate at that checkpoint. No new target,
hardware, editor, conformance or release result follows from these checks.
