# Prompt 1 — Compare codec APIs and consumer boundaries

| Field | Value |
| --- | --- |
| Stage | 1 |
| Status | PARTIAL |
| Revision | 2f59aa0f501c8244a3cdf49c1d7f68d3bd3deeb8 |
| Outputs | `ecosystem-core-audit` |
| Checks | PASS |
| Classes | source-review |

## Evidence

2026-12-20, phase b. The revision is the inspected base on main.
The uncommitted [API comparison](../peer-api.md) and
[synthetic replay](reader-walkthrough.md) are the deliverable, with this
report, [index](index.md) and [input ledger](../prompts/PROGRESS.md).
No predecessors, alternatives or template handoffs apply. PASS covers
the focused comparison and local walkthrough. Independent phase c review
and committed acceptance remain open.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "docs/reports/reader-walkthrough.md", "sha256": "407a0d025c1bb013b40e87f78a4378ec305eba1d336fcc6b33f1b56e939682a2"}
}
~~~

### Local comparison

Rechecked the [preparation findings](../prompts/AUDIT.md#architecture-review-20-december-2026)
against `include/TEDS`, `src`, [reader calls](../reader-api.md) and
[consumer ownership](../consumer-integration.md#build-and-ownership-audit).
Compared the original `78737c841313bb8233d3686aeb35b80a12e2fcc8` with
the foundation `00445b8364d636f5eb38e5ef9bd342769850f352` using
`git diff` and `git show`. The latter matches the inspected base in
`include`, `src`, `cmake`, `examples` and the three native test sources.
The callback contract survives. The original pointer/count calls and
prefix diagnostics need migration as described in the comparison.
No production, coverage or D055 inventory change follows from this review.

| Requirements | Evidence and result |
| --- | --- |
| R001, R011 | PASS. Compiled and ran the replay against just the five sources in `cmake/TEDSSources.cmake` and public headers. A bounded host file, RAM and a simulated region gave matching prefix results. No hardware dependencies. |
| R003, R007, R009 | PASS. All five synthetic fields matched. The inspector stopped at 64 or 74 bits and rejected 73 at bit 66, index 6. The ISO tag was refused without I/O. Register plus page reproduced the first 39 logical bytes. Its page alone failed the simple checksum. Reviewed special values, opaque IDs and failure preservation in `tests/test_foundation.cpp`, `tests/test_reader.cpp` and `tests/test_boundaries.cpp`. |
| R014, R016 | PASS for the ownership trace and simulated replacement. After ten reads the final check rejected byte-identical data from a changed generation. The old view survived but failed freshness. Reviewed `testRead` for preflight, short and excess counts, callback errors and cancellation. Product admission remains external. |

Ran the [PowerShell recipe](reader-walkthrough.md#replay) in the assigned
build directory under `reader-1-b` with MinGW GCC 15.1.0, Python 3.12.10
and Git 2.52.0.windows.1. One client passed (exit 0). Three negative
inputs behaved as expected. Truncate the dump to 127 bytes or append
a zero byte for exit 2. Toggle bit zero of byte 127 in the original for
exit 3. The file and register layouts use hand-calculated checksums.
This is synthetic diagnostic evidence only. No normative access,
independent editor image, complete bridge or deployed consumer is claimed.

`python scripts/check_promptset.py --next` passed for 77 stages and
selected 1. `git diff --check` and `git diff --cached --check` passed
with an empty index diff. A separate Python check of the five files
verified UTF-8, whitespace, the replay digest and 151 local Markdown
links including anchors outside fenced examples.

### Peer snapshots

PASS for the four [source map](../prompts/SOURCE_MAP.md) comparisons.
For each repository checked the origin, resolved `PIN^{commit}`, inspected
`LICENSE` and the listed paths with `git --no-optional-locks -C ../NAME show PIN:path`
and compared published HEAD with `git diff --stat PIN HEAD_SHA -- paths`.
The GitHub connector resolved HEAD after sandboxed `git ls-remote` was
unavailable. The published revisions matched the local upstream refs.
Excluded sibling working files and unpublished commits. Each pinned MIT
license permits use and redistribution of the project's original software
and associated documentation with copyright and permission notices.
The same licenses apply at the compared heads. No third-party publication,
fixture or firmware rights are inferred. No peer source was copied.

| Repository and immutable pin | Paths inspected and upstream result |
| --- | --- |
| AT21CS11 `7c940041a16d85d68128a1c33f4e931a13fc22d5` | `include/AT21CS/{AT21CS,Bus,Transport,Status}.h`, `examples/common/{CommandContract,BringupCli}.h`. HEAD matches. Borrowed bus, separate binding epoch and generation, phase and byte diagnostics, bounded command ranges and destructive command checks. |
| TMP1x2 `0d5b1ab0858db48cb7ce5210097498e2b95461ca` | `include/TMP1x2/Status.h`, `examples/common/BoardConfig.h`, `scripts/pio.cmd`. HEAD matches. Typed errors, board-local model and pin checks, managed PlatformIO launcher outside the library. |
| TMP11x `922cc94d9bb517f137aa8f408d4b7b57686f5c08` | `include/TMP11x/Version.h`, `docs/prompts/COMMON.md`, `docs/prompts/SEQUENCE.json`, `scripts/check_promptset.py`. At `ec59ccc35d2863eff03224c533dc17bbb15ba37f` the version header and common contract match. The sequence and checker changed retirement and deferral handling. TEDS retains its own version and checker rules. |
| OneWireEEPROM `033b45dd6d2607fa70d157b352c6d26ad50d9b41` | `docs/device-profile-contract.md`, `docs/architecture.md`, `docs/consumer-integration.md`. At `5152e44530f27b4f33881e7add8fb4d3fb021b13` the design details exact profiles, shared leases, coherent reads and durable recovery. `include` and `src` are unchanged, with only ROM and CRC helpers. No driver capability granted. |

## Review

Reread [prompt 1](../prompts/1_ecosystem-core-audit.md) against the full
diff. Two independent read-only reviews ran in parallel on the phase b
draft over the base above.

- Source review confirmed all 16 peer paths, license scope, upstream
  differences and migration. Verified the suggested encoder rename in
  both revisions of `StorageImage.h` and documented it with the decoder.
- Caller review confirmed the field arithmetic and final transfer check.
  Corrected ambiguous wording about bits 66–73 and the simulated port
  borrowing the file buffer. The ISO check changed entry points as well
  as tags. Kept the same 74-bit call for both tags and repeated the
  client and all three negative cases with the results above.

The packaged example stops at ID 37. The replay uses the synthetic
ID 33 pattern from the reader test. Profile changes and template selection
are design comparisons only. No change to public types or product policy.

## Next action

Review the complete candidate independently in phase c. Leave Git writes
and synchronization to the wrapper. Committed acceptance is NOT RUN.
In phase d verify the exact candidate's wrapper receipt for repository and
prompt checks, native tests and offline example. No remote checkpoint is
required for these documentation changes. The next consumers after
acceptance are stages 2 and 3, with foundation review in 4.

For a real binding require a reviewed chip-access revision and capability
tests in 39–40. For enabled bridge traversal require authorized 2004
definitions, independent branch vectors and the reviewed binding through
15. Retest the same caller with and without 33. Product builds, editor
exchange and physical checks require their own pins, fixtures and grants.
