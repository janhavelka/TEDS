# Prompt 55 — Audit edition isolation and evidence for the available codecs

| Field | Value |
| --- | --- |
| Stage | 55 |
| Status | COMPLETE |
| Revision | 06515c7982a19e913a119ab12218edc0d99bffb8 |
| Outputs | `audit-editions` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d, local acceptance, 2026-12-26

The audit passed for [stage 54](prompt_54.md) alone. The wrapper verified
clean `06515c79` on main equal to origin/main. The title and four paths
match request `20261225-225253`. Receipt `20261226-000824-docs-103312`
passed 7/7 on the documentation changes over `2e7fbc63`.

- PASS 9/9 on the committed revision in `20261226-002458-acceptance-41496`.
  The [native Release checks](../prompts/VERIFICATION.md#native-code-and-consumers)
  used CMake 4.0.1, Ninja 1.12.1 and MinGW GCC 15.1.0 on Windows.
  CTest passed 10/10 including projection, inspector and consumers.
  The offline example reported 84 free bytes. Whitespace, prompt selection,
  repository validation (2,320 links), 795 prompt checks and repository
  regressions passed.
- PASS in `audit55-d-002458` with Python 3.12.10 and the same compiler.
  Rebuilt the phase c caller with assertions enabled for all 11 rebindings.
  Ran `python -B tests/test_host_runner.py`. Recomputed the three digests
  below and checked the literal, 15 publication references, 11 tags, both
  refusal lists, full codec statuses and all 20 topic rows.
- PASS 44 additional calls to the acceptance build of `teds_inspect`.
  Use the 11-byte `sample` from `test_projection.cpp` as logical input
  and the full `mapped` page as paged input. Run `inspect --source FILE
  --layout LAYOUT --edition TAG --bits N` for every publication tag at
  73 and 77 bits. All 40 unsupported cases stopped at mapping with exit 4,
  `UnsupportedEdition` and no raw fields. On both layouts the 2004 tag
  gave exit 3 at 73 bits (truncated ID at bit 66, index 6). At 77 bits
  it gave exit 4 with prefix status `Ok`, ID 255 and three uninspected
  bits. Every input remained byte-identical.

### Phase c, 2026-12-25

The wrapper verified main equal to origin/main at `5dc1200f`. The title
and four paths match request `20261225-220708`. Documentation receipt
`20261225-221345-docs-100836` passed 7/7 on changes over `37bc5a84`.
Stage 55 acceptance was pending at that checkpoint.

PASS on `5dc1200f` with the [focused commands](#focused-checks) and versions
below in `audit55-c-225253`. Repeated projection, both inspector layouts,
host runner and all 11 rebindings. Rebuilt the temporary caller with
`g++ @flags -UNDEBUG "$prev/alternate.cpp" @raw -o "$work/alternate.exe"`,
where `$prev` is the phase b directory. Python verified the three LF
digests, synthetic field arithmetic, publication sources, codec statuses,
tag sets in both tests and all 20 topic keys. Stage 54 remains the only
subject with evidence. No implementation or test changed since its
accepted revision.

### Phase b, 2026-12-25

The raw subset passed both minimum checks. [Stage 54](prompt_54.md)
is the only delivered subject. Its `record-projection` revision is
`b39628a6870fa996b576ea50ea86b68f84476ad3`. Its report at the audited
HEAD has LF SHA-256
`d578d35ae43dd474a25859fa17018cc0583c417c703604050647999d8368eec0`.
No alternative, template handoff or external input is needed for this subset.

The wrapper verified main equal to origin/main at `37bc5a84`. Only the
three closure documents changed from the producer revision, matching
request `20261225-214429`. Documentation receipt `20261225-215304-docs-55700`
passed 7/7 over `b39628a6`. Acceptance `20261225-214430-acceptance-95708`
covers that producer commit only. The [stage 8](prompt_8.md) Image,
Prefix, Basic, BitStream and StorageImage files checked below match
`25cdde35`. Only the inspector changed among [stage 43](prompt_43.md)
host files and command tests since `7603b20d`. It now uses the projection.

### Verified operations

The caller can copy the complete original from the live view, including
padding, checksums and unknown content. No encoder accepts the reduced
view. Each binding retains the tag, source, record, revision and any
supplied bit extent.

| Edition | Profile | Direction | Feature and result |
| --- | --- | --- | --- |
| IEEE 1451.4-2004 | Paged original | Bind | PASS. Keep the checked payload and its bit limit separate from the page. |
| IEEE 1451.4-2004 | Paged original | Export | PASS. Copy all 32 bytes even after prefix truncation. |
| IEEE 1451.4-2004 | Logical prefix | Inspect | PASS. Publish the inspected range and raw Basic when complete. Stop at a special value or the first selector or ID. |
| IEEE 1451.4-2004 | Paged input | Inspect | PASS. Map the checked page separately and retain its physical original. |
| IEEE 1451.4-2004 | Host logical file | Inspect | PASS. Report the exact bit limit and partial prefix or failure. |
| IEEE 1451.4-2004 | Host paged file | Inspect | PASS. Keep integrity and physical capacity separate from interpretation. |

For the remaining selections, `opaque` binds the 11-byte original with
77 mapped bits and checks exact export after prefix refusal. The host
test requests 74 bits and stops earlier, during file mapping. Each
“Refused” cell passed with `UnsupportedEdition`. The host also returned
exit 4 without decoded fields. `Unspecified` is a projection case only.

| Selection | Bind original | Export original | Inspect prefix | Map logical file | Map paged file |
| --- | --- | --- | --- | --- | --- |
| `Ieee1451_0_2007` | PASS | PASS | Refused | Refused | Refused |
| `Ieee1451_0_2024` | PASS | PASS | Refused | Refused | Refused |
| `Iso21450_2010` | PASS | PASS | Refused | Refused | Refused |
| `Ieee1451_2_1997` | PASS | PASS | Refused | Refused | Refused |
| `Iso21451_2_2010` | PASS | PASS | Refused | Refused | Refused |
| `Ieee1451_3_2003` | PASS | PASS | Refused | Refused | Refused |
| `Iso21451_4_2010` | PASS | PASS | Refused | Refused | Refused |
| `Ieee1451_5_2007` | PASS | PASS | Refused | Refused | Refused |
| `Ieee1451_7_2010` | PASS | PASS | Refused | Refused | Refused |
| `Iso21451_7_2011` | PASS | PASS | Refused | Refused | Refused |
| `Unspecified` | PASS | PASS | Refused | — | — |

[Projection.h](../../include/TEDS/Projection.h) checks the live slot before
returning a view. Owners must serialize checks and use, invalidate before
reuse and never reuse a live triple. Silent mutation is undetectable.
A missing mapping gives `UnsupportedFormat`. With the 2004 tag a null
empty mapping gives `InvalidArgument` and readable storage limited to
zero bits gives `Truncated`. Identity starts missing and becomes unknown
on successful raw inspection. Label, quantity, units, direction, transform,
precision and calibration remain missing. No admission follows.

### Focused checks

Windows, MinGW GCC 15.1.0, Python 3.12.10. Set `$work` to an empty build
directory (this run used `audit55-b-220708`). Compile from the repository root.

~~~powershell
$flags = '-std=c++17','-O2','-DNDEBUG','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti','-Iinclude'
$raw = 'src/BasicTEDS.cpp','src/Prefix.cpp','src/BitStream.cpp','src/StorageImage.cpp'
g++ @flags tests/test_projection.cpp @raw -o "$work/projection.exe"
& "$work/projection.exe"
g++ @flags -Iexamples/host -municode examples/host/inspect.cpp examples/host/RawFile.cpp @raw -o "$work/teds_inspect.exe"
$test = (Resolve-Path tests/test_inspector.py).Path
Push-Location $work
python -B $test ./teds_inspect.exe
Pop-Location
python -B tests/test_host_runner.py
~~~

- PASS `projection` in [test_projection.cpp](../../tests/test_projection.cpp),
  SHA-256 `4725501d0f90df9a421e7a98258e9e4cca7c12924557daefac0ccc69870eae62`.
  `opaque`, `mapped` and `replacement` checked export, missing fields, expiry
  before release, copied handles, same-address reuse, independent key changes,
  failed binds through SIZE_MAX and unchanged outputs on truncation.
- PASS `unsupported-editions` in [test_inspector.py](../../tests/test_inspector.py),
  SHA-256 `b37c6c95a7ca0c827a961139fd08c20a1c701c3a702fef1fc55a398a056acea2`.
  All ten other publication tags returned exit 4 and `UnsupportedEdition`
  at mapping on both logical and paged input at 74 bits. No decoded fields.
  The mapped projection itself rejected those ten plus `Unspecified`
  in `opaque`. [Prefix.cpp](../../src/Prefix.cpp) checks the edition before
  reading fields. Host runner checks passed. Both builds omit the adapter,
  descriptor runtime and any tuple implementation.
- PASS independent arithmetic on the MIT synthetic literal in the
  [register](../../data/evidence.json), first committed at `9334de55`.
  Only the empty mapping case was added to the test by `b39628a6`.
  Using the [recorded interpretation](../format-baseline.md) of IEEE
  1451.4-2004 Tables 2–4 and A.1, 6.2.2, 6.3.1 and 6.5, the payload
  sums to 614 and adding 0x9A gives 768. Little-endian shifts and masks
  give manufacturer 17, selector 0 at bit 64, ID 255 at 66 and three
  opaque bits valued 7 after 74 at extent 77. Extent 73 cuts the ID
  at field index 6 with start offset 66.
- PASS 11 additional rebindings in a temporary caller (`alternate.cpp`).
  Use the projection flags without `-DNDEBUG` and omit StorageImage.
  For each unsupported selection, first inspect the same 77 bits under
  the 2004 tag, copy the handle, advance the revision and rebind. Both
  handles expired before rebinding. Refusal preserved the new tag, original, extent
  and sentinel ID 44 with no prior identity or inspected range.

~~~audit-scope
{
  "subjects": {
    "54": {"revision": "b39628a6870fa996b576ea50ea86b68f84476ad3", "sha256": "d578d35ae43dd474a25859fa17018cc0583c417c703604050647999d8368eec0"}
  },
  "checks": {
    "projection": {"result": "PASS", "path": "tests/test_projection.cpp", "sha256": "4725501d0f90df9a421e7a98258e9e4cca7c12924557daefac0ccc69870eae62"},
    "unsupported-editions": {"result": "PASS", "path": "tests/test_inspector.py", "sha256": "b37c6c95a7ca0c827a961139fd08c20a1c701c3a702fef1fc55a398a056acea2"}
  },
  "exclusions": [45, 77, 46, 47, 48, 49, 50, 51, 52, 53],
  "gaps": [
    "Exact source permissions, referenced editions, corrections and independent captures remain unverified.",
    "No class codecs, draft or semantic projection bindings, ISO parity or independent interoperability were tested.",
    "Cross-family builds, valid overlaps, edition-specific violations and calibration time comparisons await the codecs."
  ]
}
~~~

### Edition and profile exclusions

Python compared all 15 [publication](../../data/standards.json)
source IDs with the [source records](../references/sources.json),
all 11 tags with [Image.h](../../include/TEDS/Image.h) and both refusal
lists, and each full codec with [coverage](../../data/coverage.json).
All full codecs are planned. IEEE 1451.1-1999, 21451-1:2010,
1451.1.6-2025 and 21451-001-2017 have no codec or tag. No refusal
test applies to those four publications.

Stages 45, 77, 46, 47, 48, 49, 50, 51, 52 and 53 have no reported
portions. The following exclusions apply to both decode and encode.
For the [external inputs](../prompts/PROGRESS.md#external-inputs) below,
exact access, permitted use, redistribution rights and independent fixture
availability remain unknown. The
[owner's comparisons](../audit-2026-12-16-standards.md)
supply historical locators only. No restricted text or images were used.

| Publication | Excluded profile and test to resume | Owner and missing inputs |
| --- | --- | --- |
| IEEE 1451.4-2004 | Full grammar, semantic Basic and all 19 template definitions | 9–10, 14 and exact decode producers need `1451-4-2004`, `mixed-vectors` and branch fixtures. |
| ISO/IEC/IEEE 21451-4:2010 | Paired mixed-mode operations, including the changed 10646-1 reference | 38 needs both editions and `iso-mixed-vectors`. |
| IEEE 1451.0-2007 | Four-octet ID, module, text endings, compression, time and calibration | 45 needs both IEEE .0 editions and `envelope-vectors`. 48 also needs `2007-vectors`. |
| IEEE 1451.0-2024 | Five-octet ID and class inventory below | 45 as above, then 77 and 46–47 with `2024-vectors`. Exclude Annex Q as a positive fixture. |
| ISO/IEC/IEEE 21450:2010 | Reprint parity, including the ISO 19136 reference change | 49 after 48 with 2007, `21450-2010` and `21450-vectors`. Annex O cannot supply ISO parity. |
| IEEE 1451.2-1997 | Digital block boundaries, channels and identification lengths | 50 can start with `1451-2-1997` page images and captures. |
| ISO/IEC/IEEE 21451-2:2010 | Compare each block table and test separate ISO captures | 50 also needs `21451-2-2010` and paired cases. |
| IEEE 1451.3-2003 | Withdrawn multidrop layout, endpoint reuse of a channel and excessive counts | 51 needs `1451-3-2003` and endpoint captures. |
| IEEE 1451.5-2007 | 802.11, Bluetooth, ZigBee and 6LoWPAN each lack profile and association tests | 52 needs `1451-5-2007`, profile captures and 45's 2007 framing. |
| IEEE 1451.7-2010 | Packed RFID sensor and actuator regions, bit order and read restrictions | 53 needs `1451-7-2010` and tag dumps. |
| ISO/IEC/IEEE 21451-7:2011 | Redraft with separate references, bit order, permissions and overlapping regions | 53 can start separately with `21451-7-2011` and its own dumps. |

The [historical draft](../prompts/73_legacy-draft.md) binding in 54 is
also unavailable. Stage 73 needs `1451-4-2004` and `draft-records` with
an exact revision and independent known answers. Retest overlapping
images using the separate draft selector. A draft has no published
`Edition` tag. Mixed-mode extensions require stage 31's reviewed definition.

### 2024 topic reconciliation

All 20 [keys](../../data/records-1451-0-2024.json) reference
`IEEE1451-0`. Only `framing` has a source review. The other 19 are
unverified. None has a working class codec. The following are pending
checks from the original prompts and [format notes](../ieee1451-0.md).

| Owner | Keys | Missing evidence |
| --- | --- | --- |
| 45 | `framing` | Query size convention, length overflow, identifier width, tuple bounds and checksum |
| 77 | `meta`, `channel` | UUID, conflicting field widths, groups, timing and replacement across two inputs and one output |
| 77, 47 | `name`, `text` | Raw versus tagged name, language offsets, SubSum variants, per-block integrity, compression and final null |
| 46 | `calibration`, `frequency`, `transfer`, `commands` | Time units, direction, references, non-finite coefficients, phase and inert command text |
| 47 | `meta-id`, `channel-id`, `calibration-id`, `location-title` | Multilingual identity and provenance, including code 11 distinct from 14 |
| 47 | `location`, `security`, `time` | Codes 14, 16 and 17 need explicit text attributes and binary output checks. Refuse loss of the coordinate system. |
| 47 | `units`, `application`, `manufacturer` | Keep code 15 opaque pending framing evidence. Report missing application data. Require reviewed 6.12 text exception before vendor interpretation. |
| 47, 52 | `phy` | Preserve a four-octet 2007 PHY mismatch as opaque under 2024. Test separately under the wireless tag. |

## Review

### Phase d

Two fresh read-only reviewers worked in parallel on `37bc5a84..06515c79`
against prompts 45–55 and 77. The source reviewer checked the exclusions,
parity conditions, time units, fixture arithmetic and digests. The consumer
reviewer traced lifetime, bounds, missing fields, refusal, CMake registration
and package lists. Both found the raw subset ready. Reread [55](../prompts/55_audit-editions.md)
and checked their findings against the integrated diff and acceptance logs.
Only documentation changed since `b39628a6`. The Basic layout header also
matches stage 8, checked directly given the [digest coverage gap](../audit-2026-12-25-structure.md#1-evidence-checks-miss-two-changes).
No source repair or consumer retest beyond the checks above was needed.

Read all 16 [pinned paths](../prompts/SOURCE_MAP.md) and four MIT notices
again. AT21CS11 and TMP1x2 match their local upstream refs. All four
TMP11x paths differ at upstream `7ca35e4d` (local HEAD `2e9861a9`).
All three OneWireEEPROM documents differ at `cd2e0489` (HEAD and upstream).
These comparisons supply no driver or format evidence.

### Phase c

Two fresh read-only reviewers independently checked the full
`37bc5a84..5dc1200f` diff in parallel against prompts 45–55 and 77.
Both found that the guide left the parity threshold implicit. Verified
D039 and D059 against stages 38, 49 and 50 and made identical results,
including failure outputs, a condition for sharing each direction.

The source reviewer checked rights, inventory, digests and raw arithmetic
and flagged the missing draft exclusion. Confirmed it against
[conditional paths](../prompts/HANDOFFS.md#conditional-paths) and 54.
The consumer reviewer checked projection lifetime, refusal paths, CMake
and both package lists. Reproduced the overbroad refusal claim against
the enum and both test loops. The tables now separate mapped inspection
from host refusal and exclude untagged publications. No behavior changed
or consumer evidence expired.

Concurrent commit `7f429fc5` added a separate structure audit. Checked
its ISO finding against the [template lengths](../audit-2026-12-16-standards.md)
and [catalogue](../teds-standards-catalog.md). The [memory guide](../teds-memory-budget.md)
now limits equivalence to the reported template body lengths. The
changed reference and added annex rule out whole-publication identity.
On the documentation changes over `7f429fc5`, Python matched all
refusal rows to the test loops and host tag names. Local links and
anchors passed. `scripts.check_budgets.check_budgets` passed against
the template manifest. The sizing tables are unchanged. Reread prompt
55 against the integrated changes.

Rechecked the 16 pinned paths and four MIT notices below. The same
paths differ from the pins. OneWireEEPROM local HEAD and upstream now
both point to `812b680e`. No driver evidence claimed.

### Phase b

Two independent read-only reviewers worked in parallel at `37bc5a84`
against prompts 45–55 and 77. The source reviewer checked rights, topic
coverage, fixture arithmetic and digests. The consumer reviewer traced
mapping, prefix refusal, borrowed lifetime, CMake registration and both
package lists. Neither found an implementation defect. Reproduced the
expectations above and checked the consumer path in
[RawFile.cpp](../../examples/host/RawFile.cpp) and
[inspect.cpp](../../examples/host/inspect.cpp).

The lead found two present-tense sharing statements in the planned
relevance column of the [conformance guide](../standards-and-conformance.md).
Compared them with the refusal tests, D039 and D059. Clarified the
21451-4 and 21450 gates without changing dispatch. Reread
[55](../prompts/55_audit-editions.md) against the integrated changes.

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
notices at the table pins with read-only Git. AT21CS11 and TMP1x2 match
local upstream. All four TMP11x paths differ at `2e9861a9` and all three
OneWireEEPROM documents at `3668f2bf` (local HEAD `85d49683`).
No sibling implementation or driver evidence used.

## Next action

Hand off the tested raw subset to [stage 56](../prompts/56_consumer-packaging.md)
for consumer builds. Repeat this audit on every edition or projection change.

- For each excluded operation verify the exact edition, inherited
  references, corrections and additional normative fields beyond the
  public keys. These remain unverified. Run the owning prompt's positive,
  cross-edition, truncated, excessive-length and unchanged-output cases
  with independent captures. Test each codec enabled and omitted. Once
  both families exist, link each client without the other's definitions.
- For reprints require [identical results](../standards-and-conformance.md#source-register)
  under both tags for each operation and direction, including failure outputs.
  Keep unpaired ISO operations disabled.
  Keep the selected provenance on valid overlap and reject a genuine
  violation under that selection. Never infer the tag from shared bytes.
- After 46 and 48 compare identical eight-octet calibration intervals
  under valid headers. Check 2007 seconds and signed nanoseconds against
  2024 signed ticks of 2⁻¹⁶ ns. Reject an eight-octet last-calibration date
  where 2024 needs ten. No such codec or independent pair exists here.
- Retest 54 with each verified family result and exact template handoff.
  Check equal dimensions with different quantities, reversed direction,
  renaming, missing calibration, ambiguity and loss. Repeat with 43 and
  future consumers 57 and 60. Run the inspector on POSIX for the file
  size limit case. SDK, hardware, editor, independent interoperability,
  conformance and release gates remain open. Remote CI is deferred by
  owner until promptset end.
