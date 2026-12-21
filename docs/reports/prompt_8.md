# Prompt 8 — Review offline robustness and fault coverage

| Field | Value |
| --- | --- |
| Stage | 8 |
| Status | PARTIAL |
| Revision | cdb73a2b8f5ad3108beffbbaabaca26309854c26 |
| Outputs | `audit-raw-foundation` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-21

PASS covers the focused checks on the working diff over the revision
above. The first part of `audit-raw-foundation` compares the same prefix
across three inputs in [workedRoutes](../../tests/test_boundaries.cpp).
The [verification guide](../verification.md#offline-prefix-comparison)
and [coverage entry](../../data/coverage.json) describe that comparison.
No core, public API, package or test registration changed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_boundaries.cpp", "sha256": "13a5e22f7be8481f1cbc78aa616c926901dc12a5b04812f4f95d77bf8d15dc8d"}
}
~~~

### Subjects and provenance

Compared the producer prompts, reports and tests at their accepted
revisions with the base. All three subjects apply. No alternative,
template handoff or external input is required. The five implementations
and foundation test are unchanged since stage 5.

| Subject | Evidence retained at the base |
| --- | --- |
| [5](prompt_5.md) `9bbbb8b5a89c194839db5f7c5e790b5371d7e74f` | `primitive-boundaries`. The worked extent checks, fuzz cases, packed bits and reader identity tests survive later callback and mapping changes. |
| [6](prompt_6.md) `ce504f3c2614547c4c56709e74949be760b5f055` | `snapshot-safety`. The generation, bounds, callback and owner cases in [test_reader.cpp](../../tests/test_reader.cpp) are unchanged. Stage 7 added page windows, capacity and span checks and clarified the storage and reader contracts. |
| [7](prompt_7.md) `1aaf6465743465ef625c8bed8f3bd88098bad867` | `raw-image-safety`. All tests match. Receipt `20261221-054335-acceptance-22572` passed 9/9. The closure commit changed only progress, report 7 and its index. |

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
licenses at their pins using read-only Git. AT21CS11 and TMP1x2 match
their local upstream refs. TMP11x `ec59ccc3` differs in the sequence and
checker. OneWireEEPROM `5152e445` differs in all three listed documents.
Comparison only. No driver, licensed template or external image was used.

### Independent calculations and failure paths

Used Python 3.12.10 integer shifts at offsets 0, 14, 29, 34 and 40
from the [raw layout](../format-baseline.md#basic-identity-bit-map)
and [fixture notes](../../tests/README.md). The synthetic fields give
`34 52 D1 48 AA EF CD AB`, sum 1200. Payload 0–30 sums to 465, giving
checksums `2F` alone and `7F` with that register. Adding `84 BC` to
the eight bytes gives 1520 and checksum `10`. Adding `FC BF` and spare
`A5` instead gives 1808 and checksum `F0`.

The worked fields with selector 0 at bit 64, ID 25 at 66 and six ones
at 74 give `3D 80 11 20 08 02 02 00 64 FC`. The synthetic page adds
twenty zeros and `A5`. Its checksum is 1. The [MMF comparison](../ieee1451-4.md)
and register agree on the source digest. Only the local reconstruction
is used. The conflicting full images and redistribution rights remain open.

- **bit-boundaries**. Direct RAM, a 6+4 byte capture and the first ten
  extracted bytes yield identical Basic fields. Each prefix stops at
  64, fails at bit 66/index 6 for 73 bits, and reports ID 25 at 74.
  The ISO reprint tag fails on the retained capture before explicit
  2004 selection. Both readers preserve all failed outputs. Two reads
  suffice and the originals survive. Ten fixed and 4,096 generated fuzz
  cases use up to 12 bytes and 97 declared bits. Independent word
  extraction and padding inversion complement the fixed diagnostics.
- **snapshot-faults**. [readSnapshot](../../src/ReadSource.cpp) checks
  intervals before I/O, returns callback errors before testing counts
  and publishes only after the final owner check. At offset 4 and limit
  13 the final requests are 121/11 and 511/5 (offset/length). The owner
  test rejects even byte-identical scratch after replacement.
- **raw-images**. [StorageImage](../../src/StorageImage.cpp) checks all
  selected pages before copying. The 146 contiguous windows account for
  26,752 single-byte faults. A balanced change within one page can alter
  the selector. A 497-bit request needs three pages, exceeding two by
  one bit. [Prefix](../../src/Prefix.cpp) stops before the unknown body
  even for ID 255. No success here establishes record validity.

### Checks

The wrapper verified main against origin/main at the base. All six jobs
in [push 50731076422](https://github.com/janhavelka/TEDS/actions/runs/50731076422)
passed. Checked the full SHA in each log. [Native](https://github.com/janhavelka/TEDS/actions/runs/50731076422/job/156544866170)
used GCC 13.3.0, CMake 3.31.6 and Python 3.12.3. Release passed 4/4
including consumers, ASan/UBSan 3/3, prompt checks 781 and repository
regressions passed. These results precede the new test.

MinGW GCC 15.1.0 returned 0 for the focused suite. Use a temporary
`$OUT` under the assigned build directory `$BUILD` with the wrapper archive.

~~~powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude tests/test_boundaries.cpp "$BUILD/local-verification/host/libteds.a" -o "$OUT/baseline.exe"
& "$OUT/baseline.exe"
~~~

Three temporary client variants each returned 1 when substituting
the supported edition, rounding 73 to 80, or incrementing the read count.
Refreshed stage 5's shared file pin and four [review digests](../../data/evidence.json).
Capacity, two-page encoding and the worked prefix share the boundary
file. The embedded build row pins the verification guide. Its client
and compilation claim are unchanged. Python `check_evidence` passed
84 claims and rejected each of the four old digests reinserted separately.
All 65 product gaps remain open.

## Review

Two concurrent read-only reviews covered the base. The source reviewer
recomputed field placement, sums and callback bounds. The consumer
reviewer traced publication, edition refusal, fuzz limits and CMake
clients. Neither found a production defect. Both identified the missing
comparison. Confirmed that `prefixes` used direct input while the reader
windows and example used other IDs and extents. Reused the field and
diagnostic comparisons without removing prior sweeps. Reread prompt 8
against the diff. Independent review of the integrated changes remains open.

## Next action

Continue phase b with a separate client exercising stale final transfer,
corrupt page and opaque unknown length through the caller's admission
checks. Verify the wrapper receipt and the new push's metadata, consumers
and sanitizer results using the [workflow](../../.github/workflows/ci.yml).
Then obtain fresh concurrent reviews in phase c. Record the three audit
checks and subject digests at acceptance. No physical or interoperability
claim is made.
