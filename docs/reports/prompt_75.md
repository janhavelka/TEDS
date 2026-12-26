# Prompt 75 — Bind IEEE 1451.4-2004 selectors and termination

| Field | Value |
| --- | --- |
| Stage | 75 |
| Status | PARTIAL |
| Revision | 1a618ab8f5cfddcb450599ac1c4eff86e8fbd41e |
| Outputs | `selector-binding` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase c checkpoint, 2026-12-26

The wrapper synchronized the revision above on main. Its title and 26
paths match request `20261226-160705`. Native receipt
`20261226-162453-native-114084` passed 8/8 on the working changes over
`757e8708`. Release CTest passed 18/18 including `teds_selector_binding`
and `teds_consumers`. The receipt predates the phase c edits. The verified
portion below includes the phase c regression checks.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_selector_binding.cpp", "sha256": "5fd81f08025592ca6a879f57fd25e8891bbe207850678a7af05174ed2346d1e6"}
}
~~~

### Phase b, 2026-12-26

Focused checks cover the working changes over
`757e8708ab73d82697d7239fc0940d16a7adf156`. The
wrapper verified main equal to origin/main at that base. Its title and
three files match worksheet request `20261226-155205`. Native receipt
`20261226-155905-native-120692` passed 8/8 with 17 CTests on the
worksheet changes over `3ed00106`. It predates the binding.

Rechecked the four prerequisites at their accepted revisions. No
alternative or template handoff applies. The following inputs match HEAD.

- [12](prompt_12.md) at `5ff91d9e` supplies [section traversal](../../src/Sections.cpp),
  its [contract](../../src/Sections.h) and [boundary tests](../../tests/test_sections.cpp).
- [9](prompt_9.md) at `b7ec2e8e` supplies the [logical rules](mixed-mode-evidence.md).
  The clause register has since gained separate Basic and scalar results.
  All five edition-wide obligations remain open.
- [10](prompt_10.md) at `6a449979` supplies [identity](../../src/BasicIdentity.cpp),
  the [shared layout](../../src/BasicLayout.h), [raw fields](../../src/BasicTEDS.cpp)
  and [tests](../../tests/test_identity.cpp).
- [74](prompt_74.md) at `9b074204` supplies [fixed ASCII](../../src/ScalarBinding.cpp),
  [span checks](../../src/Scalar.cpp) and [tests](../../tests/test_scalar_binding.cpp).

Read the four [comparison snapshots](../prompts/SOURCE_MAP.md) at
`7c940041`, `0d5b1ab`, `922cc94` and `033b45d` using read-only Git.
Local heads differ. No sibling code or physical capability is used.

### Source and interpretation

PyMuPDF 1.27.2.2 reopened the owner-authorized IEEE 1451.4-2004 base
edition for internal review. Checked the 14 December 2004 imprint and
printed page headers. No redistribution. [Corrections](../ieee1451-4.md#referenced-editions-and-corrections)
remain unverified. Recheck against an authoritative correction set when
available. The [worksheet derivation](inputs/selector-binding-v1.md)
records the independent arithmetic and MIT fixture provenance.

- 5.1.1 Tables 2–3, 5.2, 6.3.1 Table 4 and 6.5 (pp. 10–12, 16–20).
  Dispatch special starts at 14 and begin ordinary framing at 64. D077
  rejects beta starts and an empty ordinary sequence.
- 6.5–6.5.2 Figure 7 and 7.2.1–4 (pp. 20–24), A.1–2 and A.5
  (pp. 126–127, 173–242). All 19 IEEE headers use eight ID bits.
  Resolve the owner first. Return to Basic on selector 1. Keep the ID
  outside the body. Permit a repeated definition only under its order
  rules. An invalid template leaves the earlier accepted prefix intact.
- A.2, Table A.4 (p. 138) and D061. One IEEE template of 104 bits
  including ID closes at 173. A proven opaque extent skips [74,170).
  Without that evidence the reader stops at 74.
- Figure 7, 7.4.5.2.6 (p. 35), 7.4.12.1 (p. 55), D027–29 and D064.
  Extended zero has conflicting interpretations and stays unsupported.
  Extended one assigns all remaining bits to user data. The separate
  property length does not apply. Trim only for display and retain any
  nonzero short group. Fresh writes zero-fill after requested ASCII.

### Delivery and focused checks

[SelectorBinding.h](../../src/SelectorBinding.h) and
[SelectorBinding.cpp](../../src/SelectorBinding.cpp) implement the
[internal contract](../architecture.md#ieee-14514-2004-framing) with
bounded mock body rules. D079 specifies caller scratch and terminal
work. The [prefix](../../src/Prefix.cpp) and public API are unchanged.
Both manifests and the portable source list include the binding.

- On Windows, Python 3.12.10 ran `python scripts/check_repository.py`,
  `python scripts/check_promptset.py --next` and the independent selector
  calculation before implementation. The baseline passed and selected 75.
  `python -B tests/check_basic_vectors.py` passed.
- Ran `python -B tests/selector_vectors.py DIR/selector_vectors.inc` with
  the assigned build subdirectory `selectors75-b-160705`. Compiled
  SelectorBinding, Sections, ScalarBinding, Scalar, Prefix, BasicTEDS,
  BasicIdentity and BitStream from `src` with MinGW GCC 15.1.0,
  `-std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -O2 -DNDEBUG -Iinclude -Isrc -IDIR`.
  Archived with `ar rcs`. Linked and ran the [test](../../tests/test_selector_binding.cpp)
  and [raw client](../../tests/selection.cpp) separately with the manifest
  version. The link map contained only BasicTEDS, BitStream and Prefix
  from that archive for the client. `nm -C --defined-only` confirmed
  no binding symbols there.
- The [registered test](../../tests/README.md#ieee-14514-2004-selector-binding)
  passed all 43 images, 2304 pre-terminal cuts, 175 terminal limits,
  256 first IDs, 19 special starts, nine one-bit shortages and six
  nonzero fragments. Also checked owner changes, order and body refusals,
  explicit limits, opaque and unresolved spans, wrong edition, guards,
  unchanged failed writes and complete framing decode.
- Validated all 94 [claims](../../data/evidence.json) with
  `check_evidence`. Refreshed the clause map pins and raw consumer
  exclusion check. Ran `tests/test_repository.py` function
  `check_inventories` on a disposable copy. The mutations passed.
  Updated the shared digest in [4](prompt_4.md) and reopened
  [67](prompt_67.md) for the expanded scope.

## Review

Reread [prompt 75](../prompts/75_selector-binding.md) against the
integrated changes. Preserved body field indices even at the first
body bit. The repeat regression checks field zero at 87 in both
directions.

Two independent read-only reviews ran in parallel on the working diff
over `757e8708`.

- The source reviewer checked the base publication and all 19 ID widths,
  reproduced the image and cut counts independently, and found that
  special starts used only the literal backing bytes. Extended both
  guard patterns to every cut on those 19 images.
- The caller reviewer demonstrated a decode destination overlapping the
  original input. Reproduced success and changed bytes with the 80-bit
  image inside the destination. Added range checks before callbacks,
  preserving edition precedence. The same caller then reported
  `InvalidArgument` and unchanged input. The regression checks the entire
  destination and zero body calls.
- A fresh read-only reviewer rebuilt the reproducer, verified both
  changes and passed the worksheet. Repeated the focused archive, raw
  client and selector checks locally. The repository checker and
  `check_inventories` passed again on a disposable source copy containing
  the new files. Git whitespace and prompt eligibility passed. These
  checks cover the working changes only.

### Phase c independent review, 2026-12-26

Two fresh read-only reviewers worked in parallel on `3ed00106..1a618ab8`,
including the worksheet commit. Both finished. Rechecked the four
producer revisions above. Their consumed code, tests and grammar still
match. The clause map now also includes the framing result. Reopened
all 16 files at the four [comparison pins](../prompts/SOURCE_MAP.md).
Local heads differ from those pins. OneWireEEPROM also differs from
its local origin/main. No driver claim depends on those checkouts.

- The source reviewer checked the base edition, all 19 ID widths and
  the independently calculated cuts, tails and capacities. No conflict
  found. Rechecked the imprint, printed locators above and A.5 headers
  with PyMuPDF 1.27.2.2. The [IEEE listing](https://standards.ieee.org/ieee/1451.4/2168/)
  and publisher search did not establish a correction set.
- The caller reviewer checked failures, overlap, limits, opaque spans,
  consumer isolation and packaging. The guide recommended `walk.last.next`
  before a walk existed. Reproduced with a 63-bit ordinary input and a
  14-bit special input. Both returned zero there, with `tail` at 40 and
  14 respectively. Clarified `first`, `tail` and `walk` in the
  [header](../../src/SelectorBinding.h) and [guide](../architecture.md#ieee-14514-2004-framing).
  Runtime behavior is unchanged.

### Phase c checks

Reread [prompt 75](../prompts/75_selector-binding.md) against the full
change. Python 3.12.10 reproduced the [worksheet](inputs/selector-binding-v1.md)
digest, 43 images, 2,304 cuts, 175 terminal limits, 256 substitutions and
nine short capacities. `python -B tests/check_basic_vectors.py` passed.
The stage 9
[98-call prefix check](mixed-mode-evidence.md#independent-offset-check)
passed with the wrapper's phase b inspector.

Regenerated the selector include under `selectors75-c-163706`. Compiled
the binding and its test with the phase b flags and the wrapper's native
archive for dependencies. Both the committed pair at `1a618ab8` and the
working changes passed. The added assertions check the incomplete Basic
field at every cut, ordinary dispatch at 64 and work exhaustion on the
17 fill bits in `zeros`. Reads and writes stop at 80, 87 and 94 with
seven, eight and nine units respectively. Ten units finish both.
Refreshed the selector test and claim digests. `check_evidence` passed
all 94 claims. Git whitespace and `python -B scripts/check_promptset.py --next`
passed with stage 75 still selected.

## Next action

Verify the phase c commit, synchronization and wrapper receipt. Require
clean local acceptance on that commit in phase d, including the selector
and consumer tests. Remote CI is deferred by owner to promptset
end. The [workflow](../../.github/workflows/ci.yml) retains sanitizer,
32-bit, Clang, documentation and SDK checks for restoration. No target,
editor, hardware or conformance claim. Stage 76 needs independent runtime
vectors. Stage 31 needs authorized definitions and matching images.
