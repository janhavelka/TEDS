# Prompt 5 — Harden the bit stream and partial reader

| Field | Value |
| --- | --- |
| Stage | 5 |
| Status | PARTIAL |
| Revision | 25ca2965dfa3f51904a8373f33c40da3162a3d65 |
| Outputs | `primitive-boundaries` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

Phase b, 2026-12-21. PASS covers the focused reader checks on the working
diff over the base above. The wrapper verified main against origin/main.
Only the three closure records changed since [stage 4](prompt_4.md)
acceptance at `ca422639`. Rechecked the three subject report hashes and
three check artifacts of `audit-foundations`. The stage 1 API and stage 2
runner inputs still match. Stage 4 updated the stage 3 register, validator
and regressions. No alternatives, external inputs or template handoffs apply.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_reader.cpp", "sha256": "d8dee871da6ee7fa6990b1285b2d84266feddb16eb739329fad93743b7f66f22"}
}
~~~

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
licenses at the pinned commits with read-only Git. Local origin/main
differences match the [snapshot table](prompt_1.md#peer-snapshots).
Only TMP11x's sequence and checker and OneWireEEPROM's three design
documents differ. No peer code imported.

The [reader tests](../../tests/test_reader.cpp) extend R003, R018 and
R020 using [synthetic bytes](../../tests/README.md#read-only-integration-cases)
and the [existing 2004 layout](../format-baseline.md#basic-identity-bit-map)
(5.1.1, Tables 2–3 and 6.3.1, Table 4). For all 16,384 patterns,
`testManufacturerPatterns` checks guarded encoding, both raw decoders,
numeric classification and both inspectors. At 13 bits field 0 is
incomplete. At 14 bits 19 values stop and 16,365 need field 1 at bit 14.
At 64 bits ordinary identities ignore the following selector.
`testPrefix` checks empty input, a checksum-valid zero page and all three
nonzero selectors. Every early success clears the old ID and range flag.
The existing sweep checks both inspectors over 256 IDs against Table A.1.

MinGW GCC 15.1.0, working reader test linked to the wrapper's existing
Release archive. From the repository root with BUILD set to the wrapper
build directory and OUT a temporary subdirectory, the following passed.

~~~powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -c tests/test_reader.cpp -o "$OUT/reader.o"
g++ "$OUT/reader.o" "$BUILD/local-verification/host/libteds.a" -o "$OUT/baseline.exe"
& "$OUT/baseline.exe"
~~~

The reader returned 0. Four separate temporary source mutations linked
before the archive each returned 1. They excluded ID 8193, set the flag
at BasicOnly or SpecialManufacturer, or cleared the old model on a
13-bit failure. Python 3.12.10 `review_digests` identified four changed
[pins](../../data/evidence.json) among 84 claims. Rechecked the existing
region, replacement, whole-pages and first-id vectors in the same suite.
Their original inputs and producer revision remain unchanged.
After refreshing the pins, `check_evidence` passed. The first prompt
check flagged a missing verified portion. Added the tested reader digest
and reran `python scripts/check_promptset.py --next`.

## Review

Reread [stage 5](../prompts/5_primitive-boundaries.md) against the diff,
BitStream, BasicTEDS, Prefix and all three native suites. The old loop
skipped ordinary values. No codec defect surfaced in this slice. Public
API, coverage status, CTest registration and D055 inventory are unchanged.
Independent review awaits the integrated phase c candidate. All 65 product
gaps remain open, including rights, corrections and independent fixtures.

## Next action

Check the wrapper's commit, push and native receipt. Continue phase b in
[packedBits and prefixes](../../tests/test_boundaries.cpp). Exercise
widths, overflow, invalid writes and independent bit and byte limits.
Check the common extent rules and distinct field diagnostics in Basic
and Prefix. Add bounded fuzzing and retained seeds outside the core.
Recheck affected pins. Sanitizers NOT RUN here. MinGW did not locate
libasan or libubsan. Verify the [native sanitizer job](../../.github/workflows/ci.yml)
on the integrated commit before acceptance. No target, editor or bench claim.
