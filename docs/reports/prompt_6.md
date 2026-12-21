# Prompt 6 — Test source lifetime and replacement throughout capture

| Field | Value |
| --- | --- |
| Stage | 6 |
| Status | PARTIAL |
| Revision | d34e62e53e1cf82dab308f9f0d84c30ae11ffe57 |
| Outputs | `snapshot-safety` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, callback boundaries, 2026-12-21

PASS covers the focused checks on the working diff over the revision
above. The wrapper verified main against origin/main. The three stage 5
closure records agree. All six jobs in [push run 50718995824](https://github.com/janhavelka/TEDS/actions/runs/50718995824)
passed on the base. The working changes still need wrapper verification.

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

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_reader.cpp", "sha256": "2c58d4c102d86a0454bc739452a681d40f530b59d651c0cc0336cf4fbca47bdc"}
}
~~~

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

MinGW GCC 15.1.0, Windows. The reader returned 0. Set `OUT` to a fresh
folder under the assigned build directory and `LIB` to the existing
`local-verification/host/libteds.a` under that build directory.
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
Independent review is pending.

## Next action

Continue phase b with two independent contexts, different limits and
capacities, and stale observation rejection at use after either generation
changes. Check the wrapper receipt, rerun the reader and refresh affected
digests before phase c. No hardware, interoperability or conformance claim.
