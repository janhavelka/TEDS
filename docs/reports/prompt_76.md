# Prompt 76 — Bind Basic and template traversal to IEEE 1451.4-2004

| Field | Value |
| --- | --- |
| Stage | 76 |
| Status | COMPLETE |
| Revision | b1a8532819a5831a1fc42e6d16a776550671e484 |
| Outputs | `runtime-binding` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_runtime_binding.cpp", "sha256": "efd4b607ee0c04b481e936bf42f1876dbdb5d3e4f1554c2f2d6612e87c26883e"}
}
~~~

On 2026-12-29 [stage 31](prompt_31.md) supplied the test definitions'
revision and digest pins to the existing bound caller. Its original
cases passed over `b55c4ab5`, but missing pins could mask several
negative tests in `validation()`. The [review](prompt_31.md#phase-c-independent-review)
over `6324f2b6` supplied matching pins and added successful controls.
The updated digest covers the passing retest. The acceptance revision
is unchanged.

### Enumeration retest on 2026-12-26

[Stage 67](prompt_67.md#runtime-audit) found a missing unknown state
when an explicit enumeration had zero meanings. Reproduced on
`f4382389` and refreshed the test digest above after the corrected
caller passed. Raw index 3 needs at least four entries. For zero
through three entries, keep the index as unknown, allow a retained
write and reject a new index 3 at bit 69. The original worksheet
and acceptance revision below remain historical. See the audit for
the tested correction and complete rerun.

### Local acceptance on 2026-12-26

Accepted the clean revision above on Windows with GCC 15.1.0, CMake
4.0.1, Ninja, CPython 3.12.10 and Doxygen 1.13.2. The closure commit
changes only this report, its index and the progress row.

- Configured `build-76` with Ninja, g++, Release, tests and examples
  enabled, C++17 without extensions and the native workflow flags
  `-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti`.
  Ran `cmake --build build-76 --parallel 5`,
  `ctest --test-dir build-76 --output-on-failure --no-tests=error` and
  `build-76/teds_basic_example.exe`. All 19 tests passed, including
  `teds_runtime_binding` and the archive, consumer and link checks in
  `teds_consumers`. The first working-tree archive check rejected the
  new header before it was staged. The indexed inventory and committed
  build passed with both package manifests.
- Ran `python -B scripts/check_repository.py`,
  `python -B scripts/check_promptset.py --next`,
  `python -B tests/test_host_runner.py`,
  `python -B scripts/test_check_promptset.py` (802 checks),
  `python -B tests/test_repository.py`, `doxygen tests/Doxyfile` and
  `git show --check --format=oneline HEAD`. All passed. The host runner
  verified registration and failure propagation.
- A separate host caller linked the accepted archive with a three-bit
  ConRelRes field starting at -2 with tolerance 0.5 and a two-bit enum
  with two entries. Code 1 decoded to -4. A new index 3 failed at 74
  without changing output. Retained index 3 decoded as UnknownEnum.
  The packed suffix was cd 74 for index 1 and cd 7c for index 3.
- MinGW reported symlink operations unavailable. Repeat the host file
  checks on Linux. Remote CI is deferred by owner to promptset end.
  Use the [workflow](../../.github/workflows/ci.yml) for Linux sanitizer,
  Clang, native-32 and target jobs. No fresh target or physical claim.

### Runtime scope

The changes over `b19da1a47f5f24fdbf66c6fd2e76b4cb30dba262` bind [the stage 13 traversal](../../src/Descriptor.cpp)
to [IEEE 1451.4-2004](../../src/RuntimeBinding.h). Use the caller's
reviewed catalogue. [Stage 10](prompt_10.md) supplies ordinary Basic,
[74](prompt_74.md) the scalar rules and [75](prompt_75.md) the record
framing. No public prefix, assembly or production template claim changes.

On 2026-12-26 PyMuPDF opened the authorized private base edition.
Rechecked [stage 9](mixed-mode-evidence.md) and the [worksheet](inputs/runtime-binding-v1.md)
against 7.2.3–4 (p. 24), 7.3.3–6 (pp. 28–30), 7.4.4–5 and Table 6
(pp. 32–37), 7.4.8 (p. 45) and 7.4.13 (p. 55). Assignments take no
bits. Array counts and active branches determine occurrences. Align
always advances, including eight bits at position 104 for an eight-bit
word. Publish at the end of each valid template. Group tags within
that occurrence. The separate ID, Cal, Usr and omitted property roles
resolve the Table 6 representation gap identified at stage 9. They grant
no permissions. The private source and extracts remain outside Git.
Publisher corrections and D067 field conflicts remain open.

The [worksheet images](../../tests/fixtures/runtime-binding-v1.json)
were frozen at `b19da1a` before implementation. Reproduced
11 images by digit placement and integer arithmetic, 1,075 bit cuts
and 19 special starts. The two original manufacturer layouts exercise
both selector widths and the return to Basic's owner. Table A.7 and A.5
(pp. 147–148 and 191–198) supply a separate IEEE 30 prefix check.
Code 46 is undefined and case 0 needs another field at 80. Without
that test definition the unknown body stops at its start. No complete
IEEE 30 template is supplied.

## Review

Rechecked [the full prompt](../prompts/76_runtime-binding.md) against
the working diff. The [native caller](../../tests/test_runtime_binding.cpp)
uses literal bytes in both directions. It checks every input limit,
high guard patterns, semantic and retained writes, short buffers,
ordered tags, assignments, maximum counts and both alignment cases.
The second malformed selection diagnoses field 0 at bit 97. Inspection
keeps only the first section ending at 90. Complete decode preserves
all slots even if the input changed after measurement.

Independent review identified a premature section-limit check on
write. Reproduced a missing closing diagnostic with the two-body
fixture. Framing now reports bit 118, index 11 and an earlier bad
mode wins at bit 71. A definition can also reject a disallowed
position on read and write. The first-only test rejects the second
ID at bit 92 and preserves the prior validated section. Focused
descriptor, selector and runtime tests passed after these changes.
The independent implementation reviewer rechecked the working changes
over `b19da1a`, including both fixes and shared section publication.
A separate sweep passed 360 slot combinations and 1,056 combinations
of section, framing and body budgets. No blocking findings remained.
Rechecked the supplied fixture tests and coverage regression updates
in the integrated revision. The prior [stage 67](prompt_67.md) scope
predates this delivery and the [stage 4](prompt_4.md) digest update.

## Next action

Run `python -B scripts/check_promptset.py --next` before resuming.
The [mixed-mode audit](../prompts/14_audit-mixed-mode-core.md) needs its
own independent combined expectations. Refresh [stage 67](prompt_67.md)
for the expanded tested subset. Leave production definitions, remote CI,
editor, target, hardware and release evidence open.
