# Prompt 8 — Review offline robustness and fault coverage

| Field | Value |
| --- | --- |
| Stage | 8 |
| Status | COMPLETE |
| Revision | 25cdde3577223568bddbb1369bcfe7d421814306 |
| Outputs | `audit-raw-foundation` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) rechecked all three subjects,
both changed suites and the unchanged [replay](raw-reader-replay.md)
on the working diff over `46dede15`. The two independent reviews confirmed
that the retained capture still tests refusal without another read.
`workedRoutes` now uses IEEE 1451.0-2024 for refusal and checks the
paired ISO raw result separately. Refreshed the test and report digests.
The 2026 ISO refusal observations below describe their original revisions.
Phase c reran both suites and all four replay cases after strengthening
the register refusal test and correcting the stage 1 walkthrough.

On 2026-12-25 [stage 39](prompt_39.md) refreshed the three report and two
test digests after the reader and boundary suites passed with explicit
allocations and the shared fake. The raw operations, original vectors and
replay are unchanged. Historical acceptance applies to its recorded SHA.

### Phase d, acceptance, 2026-12-22

The offline audit passed on `25cdde35`, synchronized with origin/main.
All three subjects contributed raw operations and host tests. No subject
was excluded and none supplies a template handoff. The prior local result
for `workedRoutes` is included in `bit-boundaries` below.

~~~audit-scope
{
  "subjects": {
    "5": {
      "revision": "9bbbb8b5a89c194839db5f7c5e790b5371d7e74f",
      "sha256": "868b923c7dd6e75550e432ddea601d6f9d3a338b24da3875ab3bbe479fb9e4d5"
    },
    "6": {
      "revision": "ce504f3c2614547c4c56709e74949be760b5f055",
      "sha256": "7c5d31749b21c6dc255c0a98761c9ae8548ccfbd178e04fe6e3cc3d62a27b632"
    },
    "7": {
      "revision": "1aaf6465743465ef625c8bed8f3bd88098bad867",
      "sha256": "15a6efa166698fdb23bbb3a38d35c6778acbcaf966780b0e7e07aeda28297917"
    }
  },
  "checks": {
    "bit-boundaries": {
      "result": "PASS",
      "path": "tests/test_boundaries.cpp",
      "sha256": "0ccd4f0177d67a49f9ce09ecf7a9a5acdf18910c524298d6c70775519d7d8218"
    },
    "snapshot-faults": {
      "result": "PASS",
      "path": "tests/test_reader.cpp",
      "sha256": "8c533d418213dd27e668e00861e616d027b868cdeb12dc1388ec4eb7cdf85776"
    },
    "raw-images": {
      "result": "PASS",
      "path": "docs/reports/raw-reader-replay.md",
      "sha256": "bb9b11089e85c3bf8903c9d07a6b12887fb932d941b4930d51293caec1c500ba"
    }
  },
  "exclusions": [],
  "gaps": [
    "Balanced changes within one page can pass its checksum. Source freshness depends on the owner.",
    "A prefix supplies no body, record validation or identity authentication. All 65 product gaps remain open.",
    "Independent editor exchange, physical qualification and conformance need separate evidence."
  ]
}
~~~

Wrapper receipt `20261222-100836-acceptance-25484` passed 9/9 on clean
committed source. CMake 4.0.1 and Ninja 1.12.1 built Release with MinGW
GCC 15.1.0. CTest passed foundation, reader, boundaries and consumers
(4/4). The offline example reported model 9029, serial 11259375, Chr5
code 18 and 84 free bytes. Git whitespace, prompt selection, repository
validation (1,971 links), 795 prompt checks and repository regressions
passed. Separately, `python -B tests/test_host_runner.py` passed with
Python 3.12.10.

Repeated the [replay](raw-reader-replay.md#replay) with
`$BUILD/raw8-d-100836` and the accepted Release archive. The published
and counted clients both returned 0. The final owner failure skipped
mapping and inspection. The last page checksum mismatch skipped inspection
and left the payload untouched. The control and unknown cases each called
both operations once. ID 255 left 918 opaque bits after bit 74.

The phase c request `20261221-063704` matches the two report paths in
`5b2a46de925431675c4a16d2093e034297558fd4`. Its documentation receipt
`20261221-065203-docs-22636` passed 7/7 over `7687132b`.
[Push 50738873801](https://github.com/janhavelka/TEDS/actions/runs/50738873801)
passed six jobs on `5b2a46de` only. The core, headers, native tests,
caller snippets and CMake configuration match the sanitizer-tested
`7687132b` below. Local MinGW lacks libasan and libubsan. No sanitizer
or remote result is claimed for `25cdde35`. The owner deferred new
remote checks until the promptset ends. Repeat the native sanitizer
step in [ci.yml](../../.github/workflows/ci.yml) on Ubuntu 24.04.

### Phase c, independent review, 2026-12-21

Reviewed all ten changed files from `cdb73a2b` through
`7687132b5a6ec4525c69d1a0f818976989af1239`. The latter commit matches
the three paths in request `20261221-061638`. Documentation receipt
`20261221-062416-docs-67456` passed 7/7 over `48bbf136`. The wrapper
verified main and origin/main at `7687132b`. Rechecked the three
producer acceptance receipts (9/9 each), current test digests and
the 16 comparison paths and four licenses listed below. No input changed
the scope of the review.

Repeated the [manual replay](raw-reader-replay.md#replay) at `7687132b`
with Python 3.12.10, MinGW GCC 15.1.0, `$BUILD/raw8-c-063704` and the
wrapper's Release archive at `$BUILD/local-verification/host/libteds.a`.
Both the published caller and a separate build counting calls returned
0. The counts matched the phase b table. Default statuses alone cannot
distinguish a skipped call from one rejected for invalid input.

| Minimum review | Result on the reviewed revision |
| --- | --- |
| `bit-boundaries` | PASS. Recomputed the ten bytes and checksum `01`. Checked all three routes at 64, 73 and 74 bits, refusal on the retained capture and independent fuzz expectations. |
| `snapshot-faults` | PASS. Traced callback errors and count checks through publication. Replacement during the final 11 bytes prevented both mapping and inspection. |
| `raw-images` | PASS. Recounted 26,752 faults across 146 windows. Page 3 corruption prevented inspection. ID 255 stopped at bit 74 with all 918 remaining bits preserved. |

Verified the full SHA in each log of [push 50735312191](https://github.com/janhavelka/TEDS/actions/runs/50735312191).
All six jobs passed. The manual replay ran separately.

| Job | Passing result |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176528) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, ASan/UBSan 3/3, 781 prompt checks, host runner and negative metadata regressions, offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176522) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176644) | GCC multilib and Clang 18.1.3 each passed 4/4 including consumers. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176496) | Doxygen 1.9.8 built the public headers. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176380) | Core 6.1.19, native consumer, isolated distribution and Arduino ESP32-S3 build. |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50735312191/job/156558176621) | IDF 6.1.1 at `051e4c4e`, component verification and isolated S2, S3, P4 and S31 builds. |

### Phase b, independent caller, 2026-12-21

The [fault replay](raw-reader-replay.md) completes the focused host
checks for `audit-raw-foundation`. It compiles the published
[reader example](../reader-api.md#selected-paged-example) with the
[simulated port](reader-walkthrough.md#client). This manual audit uses
the public header and the wrapper's Release archive. The registered
tests remain unchanged in this slice.

Ran the [replay commands](raw-reader-replay.md#replay) with Python
3.12.10 and MinGW GCC 15.1.0. Used `$BUILD/raw8-781cb551` for `$work`
and `$BUILD/local-verification/host/libteds.a` for `$archive`.
`replay.exe` returned 0 for all four cases together. The table gives
the observed results. Call counts come from a second build with counters
reset before each call to `inspectSelectedPages` and incremented just
before its `decodePagedImage` and `inspectPrefix` calls.

| Four-page input | Maps | Inspections | Observation |
| --- | ---: | ---: | --- |
| Control | 1 | 1 | ID 33 at bit 74, range flag clear |
| Replacement after bytes 117–127 | 0 | 0 | `SourceChanged` despite a byte-identical copy. The old generation also fails at use. |
| Last byte damaged | 1 | 0 | Read succeeds. `ChecksumMismatch` at bit 768, index 3. Payload untouched. |
| Unknown body length | 1 | 1 | ID 255 flagged at bit 74. All 918 remaining bits survive, including a pattern for ID 33. |

Both failed paths left the prefix uninspected. An ID in range also
supplies no decoded body. Python integer packing independently gave
the control and unknown page checksums `BA` and `3F`. Summing the
example consumer's Basic bytes with `94 B8` gives 1532 and checksum
`04`. Rechecked the comparison pins, producer test hashes and all 84
register claims. All 65 product gaps remain open.

For fault injection, compiled one temporary modified source at a time
before the archive in the replay link command. Omitting the final owner
check, skipping the final page checksum and replacing ID 255 with ID 33
at bit 84 caused exits 2, 3 and 4 respectively. Removing each early
return separately from the counted caller caused exits 2 and 3.

### Checks on the integrated revision

The nine paths in request `20261221-060704` match commit `48bbf136`.
Receipt `20261221-061613-native-34432` passed eight checks including
Release 4/4 on the working changes over `cdb73a2b`. The wrapper verified
main and origin/main at `48bbf136d44a4d0620e93356670a88323d118e39`.
Checked that revision in all six job logs of [push 50733969230](https://github.com/janhavelka/TEDS/actions/runs/50733969230).
Native, 32-bit and Clang run `workedRoutes` in `teds_boundaries`.
The phase b manual replay followed that push.

| Job | Passing result |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999013) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4 including consumers, ASan/UBSan 3/3, 781 prompt checks, host runner and negative metadata regressions, offline example. |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999569) and [Clang](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999411) | GCC multilib and Clang 18.1.3 each passed 4/4. |
| [API docs](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999399) | Doxygen 1.9.8 built the public headers. |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999547) | Core 6.1.19, native consumer, isolated distribution and Arduino ESP32-S3 build. |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50733969230/job/156553999332) | IDF 6.1.1 at `051e4c4e`, component verification and isolated S2, S3, P4 and S31 builds. |

### Phase b, three input paths, 2026-12-21

The first slice passed focused checks over base
`cdb73a2b8f5ad3108beffbbaabaca26309854c26`. It compares the same prefix
across three inputs in [workedRoutes](../../tests/test_boundaries.cpp).
The [verification guide](../verification.md#offline-prefix-comparison)
and [coverage entry](../../data/coverage.json) describe that comparison.
No core, public API, package or test registration changed.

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
  test rejects even byte-identical scratch after replacement. The 50
  transfer positions each get 16 faults with and without owner checks
  (1,600 cases). Three errors at each of 52 owner checks add 156 cases.
  A short success becomes `ShortRead`, an excess becomes `TransportError`
  and callback errors survive contradictory counts. Every failure ends
  the trace and preserves the previous view.
- **raw-images**. [StorageImage](../../src/StorageImage.cpp) checks all
  selected pages before copying. The 146 contiguous windows account for
  26,752 single-byte faults. A balanced change within one page can alter
  the selector. A 497-bit request needs three pages, exceeding two by
  one bit. [Prefix](../../src/Prefix.cpp) stops before the unknown body
  even for ID 255. No success here establishes record validity.

### Checks on the first slice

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

### Acceptance review, 2026-12-22

Two fresh read-only reviewers worked in parallel on `25cdde35`.
The source reviewer independently derived the literals, checksums and
fault counts. The consumer reviewer traced publication, failed outputs,
edition refusal, fuzz limits and package boundaries. Neither found a
defect. Reread prompt 8 against the ten-file audit diff and intervening
changes. Recomputed the fixture values and counts, checked the producer
receipts and digests, and confirmed the revised exit criteria in the
replay and `testPageWindow`. Balanced changes in one page changed the
selector while preserving the sum. No source repair was needed.

Rechecked all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four
MIT notices at their pins. The local upstream refs for AT21CS11 and TMP1x2
still match. TMP11x `f92ebf0c` differs in COMMON, SEQUENCE and the checker.
OneWireEEPROM `7b90b158` differs in all three documents. Comparison only.
No new publication rights, driver capability or external fixture is claimed.

### Earlier reviews, 2026-12-21

Two concurrent read-only reviews covered the base. The source reviewer
recomputed field placement, sums and callback bounds. The consumer
reviewer traced publication, edition refusal, fuzz limits and CMake
clients. Neither found a production defect. Both identified the missing
comparison. Confirmed that `prefixes` used direct input while the reader
windows and example used other IDs and extents. Reused the field and
diagnostic comparisons without removing prior sweeps.

Two fresh parallel reviewers checked `48bbf136` and the replay. The
source reviewer reproduced both literals, the final read extent and
the apparent second ID. The consumer reviewer checked the composed
caller, generation guard, checksum order and partial prefix contract.
Both noted that a default `InvalidArgument` could also mean a call with
an empty view. Confirmed the early returns in the guide and measured
the calls separately as recorded above. Neither found a production
defect. Reread prompt 8 against both slices.

Two fresh read-only reviewers worked in parallel on the full phase c
diff through `7687132b`. The source reviewer independently derived the
field encodings, checksums and fault counts. The consumer reviewer
traced failure outputs, edition selection and build coverage. Neither
found a defect or a weakened test. Confirmed the consumer reviewer's
CI wording concern against CMake registration and the workflow. The
phase b record now names the three jobs that run the boundary test.
Rechecked both reviewers' concern about skipped calls with the counted
replay above. No production or test change was needed.

## Next action

The wrapper owns the pending closure commit and push.
[Stage 11](../prompts/11_scalar-codecs.md) uses the reviewed bit operations
with synthetic parameters. Rerun the boundary and reader tests after
changes to these primitives. Release gates remain open.
