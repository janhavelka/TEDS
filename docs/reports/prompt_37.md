# Prompt 37 — Implement bounded node lists and selected region mapping

| Field | Value |
| --- | --- |
| Stage | 37 |
| Status | PARTIAL |
| Revision | 7f1cc97adcfa2e6d79c83fb7de185a982c7247a0 |
| Outputs | `multi-node-mapping` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Offline mapping, phase b, 2026-12-31

The revision above is the synchronized **base**. The checks below cover
the uncommitted changes over it. Request `20261231-062205` delivered
the [worksheet](../../tests/fixtures/node-list-v1.json), provenance
and input row over `1e4f0368`. At the base, `python scripts/check_repository.py`
and `python scripts/check_promptset.py --next` passed and selected 37.
No alternative or template prerequisites apply.

~~~verified-portions
{
  "node-list": {"result": "PASS", "path": "tests/test_node_image.cpp", "sha256": "5872f55cdaf5060f6c2f4f2f0e2840fe21f010abcd794a99526f93c550284a1b"}
}
~~~

### Sources and dependencies

- [Stage 8](prompt_8.md), `25cdde35`. Compared its reader and page
  tests with [current mapping](../../src/StorageImage.cpp). The overlap
  helper now takes two views and register handling was added. The
  simple page still verifies byte zero and all 31 payload bytes.
- [Stage 9](prompt_9.md), `b7ec2e8e`. The [role and first-value
  rules](mixed-mode-evidence.md#ordinary-identity-or-special-node)
  are unchanged. Reopened the owner-authorized IEEE Std 1451.4-2004
  base edition internally with PyMuPDF 1.27.2.2. Checked imprint,
  headers and [locators](inputs/node-list-v1.md#source-and-interpretation)
  for 4.1, 4.2.2, 5.1–2, 5.4 and 6.2–4, Table 4 and Figures 2, 5 and 6.
  Apply D035 to count other URNs and exclude the list tail. Apply D036
  to every page. Corrections remain unverified. No redistribution.
- [Stage 75](prompt_75.md), `9d315e81`. Compared selector tests and
  [current dispatch](../../src/SelectorBinding.cpp). Later user and
  retained Basic paths and a Basic writer change leave the shared
  [first selector](../../src/BasicIdentity.cpp) classification intact.
  Use it only at node starts. No template or closing-bit inference.
- Read the 16 paths at the four [comparison pins](../prompts/SOURCE_MAP.md)
  from the owner's sibling repositories. Compared to local origin/main
  without fetching. AT21CS11 `4f5e20ce` changed AT21CS, Bus and BringupCli,
  TMP1x2 `04c73cdd` matched, TMP11x `49b8fb55` changed all four paths
  and OneWireEEPROM `a3028803` changed all three documents.
  No sibling code, local edits or driver evidence used.

### Independent expectations and delivery

Before implementation Python 3.12.10 repeated the [two calculations](inputs/node-list-v1.md#construction-and-independent-reproduction)
without the library. Verified the LF digest, eight URN polynomial
remainders, Basic fields, page sums, ramp reconstruction, zeroed tails,
ordered spans and every output bit. Counts 4 and 5 use 280 and 344
list bits. Both give five spans of 248, 234, 234, 234 and 248 bits,
ending in `0xb67d` at bit 1198 exclusive. Separate pages 0 and 2 give
496 bits. These are original MIT synthetic expectations.

[NodeImage.h](../../include/TEDS/NodeImage.h) and
[NodeImage.cpp](../../src/NodeImage.cpp) implement the
[offline plan and checked copy](../reader-api.md#offline-node-assembly).
D114 retains independent expected and observed evidence, including
the list and skipped members. The mapper reuses `StorageProfile`,
`decodePagedImage`, `inspectBasicSelector` and bounded bit I/O.
Whole-memory checks cover excluded data. Non1451_4 selects increasing
page indices of one region without interpreting node starts.
The core has no adapter dependency. Updated CMake, both allowlists,
the umbrella header, consumer link exclusions and the clause register.

### Focused checks

Built and ran [the registered caller](../../tests/test_node_image.cpp)
directly with MinGW GCC 15.1.0, using the assigned build directory B.

~~~sh
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude tests/test_node_image.cpp src/NodeImage.cpp src/StorageImage.cpp src/BasicIdentity.cpp src/BasicTEDS.cpp src/BitStream.cpp -o B/node.exe
B/node.exe
~~~

Repeated with LLVM-MinGW 23.1.8 i686 Clang and x86-64 Clang. For the
latter replace `-O2 -DNDEBUG` with `-g -O1 -fsanitize=address,undefined
-fno-sanitize-recover=all -fno-omit-frame-pointer`. All three passed.

- Both original and fresh lists reproduced every bit. Verified final
  guard bytes `2d` and `ed`. X and Y mapped independently. The selected
  subset ignored the omitted page only under the separate profile.
- All 96 corruptions of the final, post-list and skipped pages failed
  with node and page locations. Missing, stale, crossed, repeated and
  overlapping captures failed. Also checked list truncation, loops,
  selector overlap, duplicate logical ranges, count and arithmetic
  limits, output aliases, short span arrays, 149 bytes and 1197 bits.
- A separate temporary GCC caller with assertions enabled passed the
  255-link boundary. Use URNs with octets E7, i, 2, 5, 7, 9, 11 and
  the independently divided CRC for i from 0 to 255. Node 0 lists
  255 down to 1 with three trailing zeros. Give each member payload
  A9 11 hex followed by 29 copies of i. Verified order, all repeated
  octets, 321 physical pages, 63,240 mapped bits and rejection at a
  limit of 254 links.
- Doxygen 1.13.2 passed `doxygen tests/Doxyfile`. The register checker
  verified 417 claims. Updated the remaining node gap, the five 2004
  clause map pins and the native consumer test pin. Ran
  `tests/test_repository.py`'s `check_inventories` on a disposable copy
  with the new files. It passed, including worksheet substitution,
  self-roundtrip rejection and changed implementation checks.
  Refreshed the [stage 4 test digest](prompt_4.md). The repository
  checker passed on a disposable source copy including the four new
  paths. Git whitespace and prompt eligibility checks passed.

## Review

Two independent read-only phase b checks covered the source and API
over `7f1cc97a`. The source reviewer reproduced both layouts and the
separate selection. Figure 5 raster labels were not independently read
in that pass. Count alignment follows the frozen worksheet. The API
reviewer identified a possible alias between a single expected binding
and the observation itself. Confirmed by tracing the comparison.
Rejected overlapping arrays and added a regression. The first capacity
test supplied an invalid span as well as asking for 1199 bits. Split
those probes to check insufficient input with a valid plan. Repeated
the focused builds after hardening the count bounds. Reread the full
prompt against the integrated changes, including manifest entries and
the superseded audit blocks retained at the linked revisions. Full
independent phase c review and clean acceptance remain open.

## Next action

Verify the wrapper commit, native receipt and main sync. Review the
entire change against [prompt 37](../prompts/37_multi-node-mapping.md)
and the [worksheet](inputs/node-list-v1.md) in phase c. Phase d needs
a passing acceptance receipt for committed code. The new path requires
[storage review](prompt_44.md), [port snapshot integration](prompt_60.md)
and a [local subset review](prompt_67.md). Prior results remain historical.
Stage 68 needs a qualified stage 40 driver and same-pin multi-node
capture tests. Register-bearing members also need 72. No live discovery,
device writes, independent reader, target or hardware result. Remote CI
is deferred to promptset end under the owner instruction. Keep the
[release checks](../prompts/VERIFICATION.md#release-scope) open.
