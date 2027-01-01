# Prompt 6 — Test source lifetime and replacement throughout capture

| Field | Value |
| --- | --- |
| Stage | 6 |
| Status | COMPLETE |
| Revision | ce504f3c2614547c4c56709e74949be760b5f055 |
| Outputs | `snapshot-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

On 2027-01-01 [stage 38](prompt_38.md) refreshed the shared test digest.
Phase c repeated the suite with distinct register output sentinels.
The reader suite passed after separating ISO dispatch. Callback and owner tests are unchanged. Historical acceptance remains at the revision above.

On 2026-12-25 [stage 39](prompt_39.md) rechecked the shared test after
sharing its device fake and checking explicit allocations. The original
transfer and fault expectations remain.

### Phase d, acceptance, 2026-12-21

The wrapper verified main and origin/main at `ce504f3c`. Acceptance
receipt `20261221-044320-acceptance-81084` passed all nine checks on
that clean commit. The Release build used MinGW GCC 15.1.0, CMake 4.0.1
and Ninja 1.12.1. CTest passed foundation, reader, boundaries and
consumers (4/4). The offline example reported model 9029, serial
11259375, Chr5 code 18 and 84 free bytes.

Git whitespace, prompt selection, repository validation (1,904 links),
781 prompt checks and repository regressions passed. Separately,
`python -B tests/test_host_runner.py` passed the path, registration and
failure propagation checks with Python 3.12.10.

All six jobs in [push run 50723100003](https://github.com/janhavelka/TEDS/actions/runs/50723100003)
passed. Each job log identifies the accepted commit.

| Job | Result |
| --- | --- |
| [native](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669256) | GCC 13.3.0, CMake 3.31.6, Python 3.12.3. Release 4/4, ASan and UBSan 3/3 including the reader, host runner regressions and offline example passed. |
| [native-32](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669718) | GCC 13.3.0 with `-m32`, 4/4. |
| [clang](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669659) | Clang 18.1.3, 4/4. |
| [api-docs](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669550) | Doxygen 1.9.8 built the public API guide. |
| [platformio](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669597) | Core 6.1.19 passed the native consumer, isolated distribution and Arduino ESP32-S3 build checks. |
| [esp-idf](https://github.com/janhavelka/TEDS/actions/runs/50723100003/job/156519669652) | IDF 6.1.1 at `051e4c4e` passed the component check and built isolated ESP32-S2, S3, P4 and S31 consumers. |

### Phase c, 2026-12-21

The wrapper verified main and origin/main at `7a3a5172`. Native receipt
`20261221-043203-native-56984` passed all eight checks on the owner
changes over `267a96a3` before commit. Release CTest passed foundation,
reader, boundaries and consumers. Committed acceptance followed in phase d.

All six jobs passed on both [267a96a3](https://github.com/janhavelka/TEDS/actions/runs/50721302749)
and [7a3a5172](https://github.com/janhavelka/TEDS/actions/runs/50721867511).
The reviewed revision passed [native](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748411),
[native-32](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748010),
[Clang](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748367),
[API docs](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748301),
[PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748317)
and [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50721867511/job/156515748305).

### Phase b, owner lifetime, 2026-12-21

The wrapper verified main against origin/main at
`267a96a3cd5665f5f0d50e61469a35e70f1b3a2b`.
Native receipt `20261221-042714-native-69112` passed eight checks including
four Release tests on the preceding diff over `d34e62e5`. Those seven
files landed in `267a96a3`. PASS here covers focused tests of the new
working changes over that commit.

The [ESP-IDF job](https://github.com/janhavelka/TEDS/actions/runs/50721302749/job/156513957765)
was pending at this checkpoint. Phase c confirmed it passed.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_reader.cpp", "sha256": "8c533d418213dd27e668e00861e616d027b868cdeb12dc1388ec4eb7cdf85776"}
}
~~~

On 2026-12-21 [stage 7](prompt_7.md) refreshed the shared file digest
after adding page windows and rerunning the reader suite. The stage 6
transfer and owner cases are unchanged from `ce504f3c`.

`testReadOwners` follows the [owner rules](../consumer-integration.md)
and [walkthrough](reader-walkthrough.md). Two fake regions start with
the same generation numbers. The owner checks source identity and both
captured generations before returning bytes. The two runs interleave
complete calls to `readSnapshot` in order A, B, A, B, A. The second A
call fails. The earlier view still points at live storage, but the owner
rejects it even after a fresh binding. B retains its earlier observation
and reads again. A later change to B invalidates both B observations.

| Run | Change during A | Change after B returned |
| --- | --- | --- |
| Replacement | Connection changes after the last two bytes. Identical scratch fails the final check. | Configuration |
| Reconfiguration | Configuration changes after five bytes. No second read. | Connection |

With MinGW GCC 15.1.0 and the wrapper's Release archive, the full reader
executable returned 0. Set `OUT` to a fresh folder under the assigned
build directory and `LIB` to its `local-verification/host/libteds.a`.

~~~sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude tests/test_reader.cpp "$LIB" -o "$OUT/original.exe"
"$OUT/original.exe"
~~~

Six temporary variants of the test owner each returned 1. They dropped
source identity, ignored either generation during capture or at use, or
compared against the latest binding instead of the captured generations.
The portable API and library remain unchanged.

### Phase b, callback boundaries, 2026-12-21

The initial focused checks passed on the diff over
`d34e62e53e1cf82dab308f9f0d84c30ae11ffe57`. The three stage 5
closure records agree. All six jobs in [push run 50718995824](https://github.com/janhavelka/TEDS/actions/runs/50718995824)
passed on that base.

Consumed [audit-foundations](prompt_4.md) at
`ca4226398ea55d58f9e62c7fd49552a1b41b08a0`. Rechecked the three subject
and three check digests. The [walkthrough](reader-walkthrough.md),
[transfer contract](../../include/TEDS/ReadSource.h) and
[chunk loop](../../src/ReadSource.cpp) are unchanged. Stage 5 extended
prefix tests in the same file and left the capture cases intact.
No alternative, template or external fixture is required.

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
licenses at their pins using read-only Git. Local origin/main matches
AT21CS11 and TMP1x2. TMP11x `ec59ccc3` changed its sequence and checker.
OneWireEEPROM `5152e445` changed the three design documents. Its capture
notes distinguish the two owner generations. Comparison only, subject
to the MIT notices. No peer code, driver or private inputs used.

[Reader tests](../../tests/test_reader.cpp) and [fixture arithmetic](../../tests/README.md#read-only-integration-cases)
cover the offline transfer boundary of R007, R011, R016 and R022.
`testReadBounds` rejects nine inputs before either callback and captures
byte 515 exactly. `testReadCallbacks` checks four successful captures,
1,600 transfer failures and 156 owner failures. The 50 read positions
each get two invalid counts and seven errors with two counts, with and
without checks. The 52 owner positions each get three failures.
Each trace checks offsets, lengths, checks before each read and final
totals. Each failure leaves a distinct live view intact. Scratch expires
at the end of each attempt. The [guide](../reader-api.md#ownership-and-failure-contract)
explains why even completely filled scratch can be invalid.

MinGW GCC 15.1.0, Windows. The reader returned 0.
The archive supplies the other unchanged units.

~~~sh
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -c tests/test_reader.cpp -o "$OUT/reader.o"
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude "$OUT/reader.o" "$OUT/original.cpp" "$LIB" -o "$OUT/original.exe"
"$OUT/original.exe"
~~~

`original.cpp` was a temporary copy of `src/ReadSource.cpp`. Six separate
edits to temporary copies each returned 1. They skipped the final check,
let excess count override a callback error, checked after a short read,
published before the final check, cleared the view size on failure or
moved a check while preserving the total.

## Review

Reread [prompt 6](../prompts/6_snapshot-safety.md) against the integrated
diff. D018 and D023 already hold in the synchronous loop. No runtime,
API, test registration or D055 package changes. Python 3.12.10 confirmed
the 11 and 5 byte tails, first checksum 0x10, ID 33 and payload sizes
124 and 496. Refreshed only the four [review digests](../../data/evidence.json)
for region, replacement, whole-pages and first-id. The synthetic inputs
and producer revisions remain unchanged. Python `check_evidence` passed
all 84 claims. `python scripts/check_promptset.py --next` passed 77 stages
and selected stage 6. Working and cached Git whitespace checks passed.
Rechecked all six stage 4 digests and the 16 comparison paths for the
owner tests. During integration the prompt validator rejected the changed
reader file against the previous local digest. Refreshed the tested pin
after rerunning the reader and all six owner variants with distinct
initial views. Each mapping iteration now ends the old view's lifetime
before reusing scratch.

### Independent review of d34e62e5..7a3a5172

Two independent read-only reviews ran in parallel. The test review
confirmed the request order, error precedence and immediate stop at
each fault. Both owner changes block stale observations after rebinding
while the other context remains usable. The caller and evidence review
confirmed the scratch lifetime rules, fixture arithmetic and four
evidence entries. Both found no implementation defects. The phase b
record now names its base commit to keep the receipt unambiguous.

Reread prompt 6 against all seven changed files. Checked the loop and
test registration, reproduced the fault counts and page arithmetic and
traced the tenth-transfer replacement case to `27526a23`. Python
`check_evidence` passed all 84 claims. All six stage 4 digests still
match. Rechecked the 16 pinned comparison paths and four MIT licenses
with the same local upstream differences recorded above. The review
leaves all 65 product gaps open.

### Final review of d34e62e5..ce504f3c

Two fresh independent read-only reviews ran in parallel. The test
review verified callback traces, final owner checks and rejection of
stale observations after rebinding. The caller and evidence review
matched the scratch rules, four fixture entries and clean acceptance
receipt. The separate host runner check above covers the suite outside
the receipt. Neither review found a defect requiring a source change.

Reread prompt 6 against the integrated changes. Only this report and
its index changed after `7a3a5172`. Rechecked the reader digest, all
six stage 4 digests and the 16 comparison paths and four MIT notices.
The comparison results and evidence limits above still apply.

## Next action

The wrapper owns the closure commit and push. Verify that revision
separately. [Stage 7](../prompts/7_raw-image-safety.md) covers raw
image preservation and capacity arithmetic. Stage 8 reviews snapshot
safety alongside the other offline tests. No hardware, interoperability
or conformance claim.
