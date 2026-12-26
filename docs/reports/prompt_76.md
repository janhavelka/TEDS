# Prompt 76 — Bind Basic and template traversal to IEEE 1451.4-2004

| Field | Value |
| --- | --- |
| Stage | 76 |
| Status | PARTIAL |
| Revision | b19da1a47f5f24fdbf66c6fd2e76b4cb30dba262 |
| Outputs | `runtime-binding` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

The working changes over the revision above bind [the stage 13 traversal](../../src/Descriptor.cpp)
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
were frozen at the base revision before implementation. Reproduced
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

## Next action

Verify the integrated changes on a clean revision and record acceptance.
The [mixed-mode audit](../prompts/14_audit-mixed-mode-core.md) needs its
own independent combined expectations. Refresh [stage 67](prompt_67.md)
for the expanded tested subset. Leave production definitions, remote CI,
editor, target, hardware and release evidence open.
