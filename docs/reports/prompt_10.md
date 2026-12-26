# Prompt 10 — Validate Basic TEDS identity and Chr5

| Field | Value |
| --- | --- |
| Stage | 10 |
| Status | PARTIAL |
| Revision | cfa8ce727c1a36d0b3c5f83e2edc6992cfc19067 |
| Outputs | `basic-identity` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-26

The revision above is the inspected base and worksheet revision. The
focused host results cover working changes over that base. No clean
acceptance receipt yet. The [stage 9](prompt_9.md) handoff at
`b7ec2e8e35f50af5ba331e073cb5b722f4f0e6cf` is the sole prerequisite.
The [logical review](mixed-mode-evidence.md), clause map, coverage and
five full-codec gap rows matched that revision at entry. Later register
changes concerned consumer checks. No alternative or template applies.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_identity.cpp", "sha256": "b96e8a6d83bf9d756f24a654ec6fedc3c18d1976e93cde207fbd0a58ac71bc84"}
}
~~~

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

Reread [prompt 10](../prompts/10_basic-identity.md) against the integrated
diff. Two independent read-only reviewers worked in parallel over the
base above. The source reviewer confirmed the locators and recovered
all 35 worksheet tuples independently. The caller reviewer checked
status precedence, failure preservation, raw linkage and both manifests.
Both identified an unused constant in the test. Reproduced the failure
with `-Wunused-const-variable=1 -Werror`, removed it and repeated both
focused builds and runs with that warning enabled. No Clang result claimed.
`git diff --check` passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected 10.

## Next action

Verify the wrapper's checked commit, push and native receipt. Phase c
reviews the committed diff and focused evidence. Repeat the registered
consumer and package tests at clean acceptance before phase d closure.
Retest enabled raw consumers 43, 54, 57 and 60. Keep any future semantic
integration distinct from their raw claims. Stage 74 can reuse Chr5 after
its own independent inputs arrive. Stages 75–76 own record framing.
Refresh 67 locally. Owner defers remote CI to promptset end. No SDK,
hardware, editor, conformance or release result follows from these checks.
