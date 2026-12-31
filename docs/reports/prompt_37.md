# Prompt 37 — Implement bounded node lists and selected region mapping

| Field | Value |
| --- | --- |
| Stage | 37 |
| Status | COMPLETE |
| Revision | 93ae5cf0ac11bce7e865bfc6c2697accb409e518 |
| Outputs | `multi-node-mapping` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance, 2026-12-31

Accepted offline assembly of ordinary IEEE 1451.4-2004 nodes and the
separate `Non1451_4` page selection at the revision above, synchronized
with origin/main. The five paths from request `20261231-070704` matched
the commit. Native receipt `20261231-071209-native-3296` covers the edits
over `039c7a66`. **Clean acceptance** receipt
`20261231-071341-acceptance-74616` covers `93ae5cf0`, including the
two generation regressions. It predates this documentation checkpoint.

All nine wrapper checks passed. CMake 4.0.1, Ninja 1.12.1 and MinGW
GCC 15.1.0 built Release in B. All 67 tests passed, including
`teds_node_image` and `teds_consumers`. The offline example reported
84 free bytes for 40 logical bytes. Python 3.12.10 passed eligibility,
repository validation, 822 prompt checks and repository regressions.

~~~sh
git diff --check HEAD
cmake -S . -B B -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++ -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake --build B --config Release --parallel 4
ctest --test-dir B -C Release -j 4 --output-on-failure --no-tests=error
B/teds_basic_example.exe
python -B scripts/check_promptset.py --next
python -B scripts/check_repository.py
python -B scripts/test_check_promptset.py
python -B tests/test_repository.py
~~~

Separately, `python -B tests/test_host_runner.py` and Doxygen 1.13.2
with `doxygen tests/Doxyfile` passed. Rechecked the base edition,
imprint and [source locators](inputs/node-list-v1.md#source-and-interpretation)
with PyMuPDF 1.27.2.2. Corrections remain unverified. Checked both
digests and independently recomputed the eight URN remainders, page
sums and exact spans from the original worksheet in Python. Both lists
with original and zeroed tails yielded the same 1198 bits ending in
`0xb67d`. Separate pages 0 and 2 yielded 496 bits.

### Offline mapping, phase b, 2026-12-31

The phase b checks covered edits over the synchronized base
`7f1cc97adcfa2e6d79c83fb7de185a982c7247a0`. Request `20261231-062205` delivered
the [worksheet](../../tests/fixtures/node-list-v1.json), provenance
and input row over `1e4f0368`. At the base, `python scripts/check_repository.py`
and `python scripts/check_promptset.py --next` passed and selected 37.
No alternative or template prerequisites apply.

~~~verified-portions
{
  "node-list": {"result": "PASS", "path": "tests/test_node_image.cpp", "sha256": "34b6eb7c2c4ce129f2ddeabaf1810d4afe9c18913e407210043c62a8873bf450"}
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
the superseded audit blocks retained at the linked revisions.

### Phase c independent review, 2026-12-31

Reviewed `1e4f0368..039c7a66` on synchronized main. Request
`20261231-063706` matched all 28 paths in the second commit. Native
receipt `20261231-065335-native-56216` passed inventory, whitespace,
configure, build, 67 tests including `teds_node_image` and
`teds_consumers`, prompt and repository checks on **edits over
7f1cc97a**. It does not establish clean acceptance. Rechecked the
three producer revisions and the 16 comparison paths above. The
page checks and first-selector meanings still match the reviewed
baseline. The comparison revisions and differences were unchanged.

Two independent read-only reviews ran in parallel on the committed diff.

- The source reviewer checked the base edition and the locators above,
  including raster Figures 2, 5 and 6. Figure 5 confirms two alignment
  bits, an eight-bit count and 64-bit entries. D035 still governs count
  interpretation and the list tail. Independent polynomial division,
  page sums and low-first slicing agreed with both list layouts, fresh
  tails, fields, spans and the separate selection. I repeated the source
  checks with PyMuPDF 1.27.2.2 and the worksheet calculation with Python
  3.12.10. Both layouts end with `0xb67d` at 1198 bits. Corrections
  remain unverified.
- The caller reviewer matched the literal captures and mapped bytes,
  checked alias rejection, full-set verification, bounds, publication,
  package entries and consumer isolation. I traced the same paths
  through `arguments`, `verify` and `walk`. Under D114 the immutable
  request supplies the associations for nodes with no output span.
  Replacing both evidence sets together violates that contract.

Both reviewers identified the same test gap. The previous tests changed
the list node's epoch, the skipped node's route and a contributing
node's generation. The [updated test](../../tests/test_node_image.cpp)
over `039c7a66` changes only the observed generation of S and L in turn
after planning.
Each stale capture fails planning and assembly with `InvalidArgument`.
Assembly with the saved spans identifies observation 5 or 6 respectively
and leaves the guarded buffer unchanged. No production change was needed.

Repeated the three [focused builds](#focused-checks) with the same flags
and versions on the updated test. All passed. Rebuilt and ran the GCC
255-link probe with assertions enabled. It passed. Two disposable GCC
variants that ignored generation drift for source 31 or 36 separately
each failed the new regression. Refreshed only the offline mapper claim
digest and the verified test digest. All 417 claims passed
`check_evidence`. Git whitespace checks passed and
`python scripts/check_promptset.py --next` selected 37.
Reread [prompt 37](../prompts/37_multi-node-mapping.md)
against the integrated diff. Confirmed 44, 60 and 67 remain reopened.

For acceptance, reread the full prompt and compared the committed
changes with the reviewed implementation and page primitive. The only
executable change since independent review was the added regression
coverage for S and L. The mapper, API, fixtures and packaging were unchanged.

## Next action

Verify the wrapper closure commit and sync. The new path requires
[storage review](prompt_44.md), [port snapshot integration](prompt_60.md)
and a [local subset review](prompt_67.md). Prior results remain historical.
Stage 68 needs a qualified stage 40 driver and same-pin multi-node
capture tests. Register-bearing members also need 72. No live discovery,
device writes, independent reader, target or hardware result. Remote CI
is deferred to promptset end under the owner instruction. Keep the
[release checks](../prompts/VERIFICATION.md#release-scope) open.
