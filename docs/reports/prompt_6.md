# Prompt 6 — Test source lifetime and replacement throughout capture

| Field | Value |
| --- | --- |
| Stage | 6 |
| Status | PARTIAL |
| Revision | 267a96a3cd5665f5f0d50e61469a35e70f1b3a2b |
| Outputs | `snapshot-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, owner lifetime, 2026-12-21

The wrapper verified main against origin/main at the revision above.
Native receipt `20261221-042714-native-69112` passed eight checks including
four Release tests on the preceding diff over `d34e62e5`. Those seven
files landed in `267a96a3`. PASS here covers focused tests of the new
working changes over that commit.

At this checkpoint [push run 50721302749](https://github.com/janhavelka/TEDS/actions/runs/50721302749)
for `267a96a3` had passed native, native-32, Clang, API docs and PlatformIO.
Check the pending [ESP-IDF job](https://github.com/janhavelka/TEDS/actions/runs/50721302749/job/156513957765)
separately from the next push.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_reader.cpp", "sha256": "350cc9f95269128223c2322c3690d916b0fec637792c901bd9665d4b7a62db24"}
}
~~~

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
before reusing scratch. Independent review is pending.

## Next action

Check the wrapper receipt and pushed revision. In phase c independently
review the entire stage from `d34e62e5`, including callback order and
admission after rebinding. Committed acceptance remains pending.
No hardware, interoperability or conformance claim.
