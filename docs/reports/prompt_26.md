# Prompt 26 — Implement displacement and strain templates 34 and 35

| Field | Value |
| --- | --- |
| Stage | 26 |
| Status | PARTIAL |
| Revision | 3c6daf85bb4645ca2e80360388c49d59577bf38a |
| Outputs | `displacement-strain-34-35` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-28

Focused tests covered the working changes over `9c75d3f9`. The
wrapper verified main and origin/main at that input commit at 04:15:59.
Receipt `20261228-041502-native-38888` passed eight checks with 43 native
tests on the preceding input edits over `9a59e3f1`. It does not cover
these codecs. The repository and prompt checkers passed at the synchronized
base and selected 26.

Rechecked the [stage 14 prompt](../prompts/14_audit-mixed-mode-core.md),
[verdict](prompt_14.md#schema-and-runtime-verdict), [common caller](../../tests/test_mixed_audit.cpp)
and [binding](../../src/RuntimeBinding.h) from `f019370f`. Changes since
review to [Descriptor](../../src/Descriptor.cpp) concern array limits,
array preflight and isolated user keys. These definitions have no arrays
or user keys. Framing and scalar code are unchanged. Stage 14 is the sole
prerequisite. No alternative or template selection is required. All 16
[comparison paths](../prompts/SOURCE_MAP.md) were readable at their four
pins. No sibling code or dependency was imported.

### Edition and independent records

PyMuPDF 1.27.2.2 verified the authorized IEEE Std 1451.4-2004 base
edition, cover, 14 December imprint and printed page headers for internal
review. Checked 5.1.1, 6.3.1, 6.5, 7.1.4, 7.2–7.4, Table A.1, A.2,
Tables A.11–12 pp. 155–158, A.5 pp. 223–227 and B.3.2 pp. 256–262.
The [input record](inputs/displacement-strain-v1.md) gives field scales,
roles and disputed cases. No applicable issued correction was verified.
Recheck any issued correction before extending this edition claim.
No ISO dispatch or redistribution of the publication.

Before coding, CPython 3.12.10 reproduced the LF digest and both
placements in the [independent worksheet](../../tests/fixtures/displacement-strain-v1.json).
The [checker](../../tests/check_displacement_strain_vectors.py) compares
raw digit placement, inverse values, absolute field starts, individual
bits, octets and every short limit. The synthetic MIT inputs cover 78
ordinary records, 18 for retention only, six undefined selections and
three chains. No measurements or external editor results.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_displacement_strain.cpp", "sha256": "accf6580feb4dde9c8a2785f804ffb0980c598c6c4d559ea11e7c37747128252"}
}
~~~

### Body definitions and directions

Each archive member supplies one owner-zero Descriptor v1, revision 1,
with an eight-bit ID. The [single-record binding](../../src/SensorRecord.h)
projects DecodedResult v1. The framing loop owns the selector at 64,
ID at 66, next selector and closure. Both bodies start at 74. SHA-256
covers [SensorFields.h](../../src/SensorFields.h), [MotionFields.h](../../src/MotionFields.h)
and the respective internal header in order with LF endings.

| Definition | Digest |
| --- | --- |
| [34](../../src/Transformer34.h) | `565861a77608450955bb44eb050ec85d08fbe0074c45f99ab51c0d90df07d6c1` |
| [35](../../src/Strain35.h) | `a482e23ecc1b3b2a2475dc0fde96796a3497c86e26d651494cf17a8db3b3c7bc` |

| Local decode and fresh encode | Selections | Body bits | Through closure |
| --- | --- | ---: | ---: |
| [34 compact](../../include/TEDS/Transformer34.h) | m, mm, in, rad, deg | 209 | 286 |
| [34 Single](../../src/Transformer34.cpp) | m, mm, in, rad, deg | 251 | 328 |
| [35](../../include/TEDS/Strain35.h) | Each gauge 0–16 with quarter, half and full | 229 | 306 |

ID properties and assignments are read-only. Stored CAL and USR
fields carry writable metadata only. Under [D093](../decisions.md)
the transformer uses 1 Hz steps and the listed angular scale. Area
uses seven ID bits. Use the zero-based bridge order from 7.4.5.4 and
A.5 p. 227. Table B.8 conflicts on full. Preserve code 3 as unknown.
Keep gauge selection independent of the installed circuit. Apply no
compensation. Both [manifest](../../data/templates-1451-4-2004.json)
entries stay partial and [member claims](../../data/evidence.json)
remain gaps pending acceptance.

### Focused checks

- Ran `python -B tests/check_displacement_strain_vectors.py BUILD/motion.inc`.
  Compiled [the caller](../../tests/test_displacement_strain.cpp) with
  `-std=c++17 -O2 -DNDEBUG -Iinclude -Isrc -IBUILD` and the
  [workflow](../../.github/workflows/ci.yml) warning flags, exceptions
  and RTTI disabled. Linked Transformer34, Strain35, BasicTEDS,
  BasicIdentity, BitStream, Scalar, ScalarBinding, Sections,
  SelectorBinding and Descriptor from src. All five Windows runs
  passed with MinGW GCC 15.1.0 default and `-mfpmath=387`, LLVM-MinGW
  23.1.8 x86-64, i686 and x86-64 at `-O1` with workflow ASan and UBSan.
- Fresh writes matched the independent records through closure and
  preserved high bits. Used binary64 geometric endpoints for maxima.
  Checked units, constants, roles, exclusions, signed zero, nonfinite
  payload retention, invalid controls and edition, alias refusal and
  rounding. All 920 shorter read limits gave the expected start bit.
  Short writes preserved the destination. Each definition ran alone,
  together and omitted. Unknown bodies stopped at 74 or at 293, 335
  and 313 in the three chains. The malformed second travel selection
  kept the preceding gauge through bit 302. Retained writes matched
  all structurally complete images.
- Built both objects with GCC and `ar rcs`. Linked and ran the
  [transformer](../../examples/host/transformer.cpp) and
  [strain](../../examples/host/strain.cpp) clients separately against
  that archive and the same common sources. GNU maps and
  `nm -C --defined-only` showed only the requested member. The examples
  reported 286 and 306 bits. Registered both [installed selections](../../tests/consumers.cmake)
  and the caller in CMake. Both manifests matched the 105 expected
  distribution files including all nine additions.
- The expanded `check_inventories` in [test_repository.py](../../tests/test_repository.py)
  passed on a disposable snapshot. It checks both host clients and
  invalidation of both synthetic claims on a shared caller or generator
  change. Refreshed the [stage 4 test digest](prompt_4.md) for this
  retest. Historical build receipts retain their original scope.
  Reopened [stage 67](prompt_67.md) for the new subject and changed
  stage 4 evidence. Its previous local audit predates both changes.
- Doxygen 1.13.2 passed with [tests/Doxyfile](../../tests/Doxyfile)
  and output redirected to the build directory.
- Both descriptor digests matched their embedded bytes. Refreshed
  ten register digests for the clause map, two gaps, host clients and
  verification notes. Ran `python -B scripts/check_repository.py` on
  a disposable source snapshot including new paths. All 4,467 local
  links passed. Both Git whitespace checks and
  `python -B scripts/check_promptset.py --next` passed. Stage 26
  remains the next candidate.

### Phase c verification, 2026-12-28

The wrapper verified main and origin/main at `3c6daf85` at 04:41:11.
The commit matches the requested title, all 34 paths and the saved
inventory index. Native receipt `20261228-044007-native-61308` passed
8/8 on working changes over `9c75d3f9`. Release CTest passed 46/46,
including the mixed audit, displacement and strain caller, both examples
and installed consumers. The repository check passed 4,467 local links.
This receipt predates the test change below and phase d acceptance.

Rechecked the [stage 13 schema](prompt_13.md) at `a289d809`, the stage
14 binding and tests at `f019370f`, and all 16 comparison paths at
their pins. The phase b scope still applies. Reopened the authorized
base edition with PyMuPDF 1.27.2.2 and checked the locators above.
Both descriptor digests matched. A separate CPython 3.12.10 check
packed the sample fields at increasing bit positions using binary32
words, inverse linear steps and logarithms for the geometric sample
codes. All 61 sample lengths and images matched. The seven scaled
linear domains had one out-of-range neighbour that rounded onto an
endpoint, the strain case guarded below. The binary64 gauge impedance
maximum was 10752.585860682504 Ω.

Repeated the phase b worksheet and all five caller builds on the
candidate and with the revised [caller](../../tests/test_displacement_strain.cpp)
identified by the digest above. Both passes covered 78 ordinary,
18 retention-only, six invalid and three chained records and 920 cuts.
Repeated the separate archive links, maps and symbol checks. Only the
selected definition linked in each client. The examples reported 286
and 306 bits. Doxygen 1.13.2 passed. No codec or fixture changes.

Refreshed seven evidence digests for the mixed-mode clause map and
the two open member claims. The register validator and the disposable
`check_inventories` regression passed. Git whitespace checks passed.
`python -B scripts/check_promptset.py --next` selected stage 26.

## Review

### Phase b

Reread the [full prompt](../prompts/26_displacement-strain-34-35.md)
and reviewed the working changes. An initial boundary probe found
that the next double above 0.4191 m/m could round down to the maximum
microstrain value during scaling. [Strain35](../../src/Strain35.cpp)
now keeps that request outside the valid range. The regression and
all five caller builds passed. Fixed missing public comments reported
by Doxygen and repeated the check.

### Phase c independent review

Two fresh read-only reviews ran in parallel at `3c6daf85`. Reviewed
both commits since `9a59e3f1` against the full prompt.

- The source reviewer checked the base edition, roles, units,
  assignments and field widths against the listings and Tables A.11–12.
  Independent reverse packing matched all 61 sample images, including
  401 Hz from code 400 and transverse sensitivity 0.0036 from code 268.
  The reviewer confirmed D093, including the conflict with Table B.8.
  No applicable issued correction was established.
- The caller reviewer checked projections, rounding, unknown codes,
  omitted definitions, chains, failure atomicity and packaging. Casting
  fixture codes to enums and back missed changes to the public names'
  order. Swapping `Delta60` and `Delta120` in a disposable header
  reproduced the gap. The original caller passed. The revised caller
  uses named travel units, precisions, gauges and bridges in worksheet
  order for both directions. It rejected the swap on decode and passed
  all five builds with the original headers. Unlisted codes still use
  their numeric values.

Both members remain partial. No published handoff depends on this
caller. Stage 67 remains open for stages 4 and 26.

## Next action

In phase d verify the wrapper commit, synchronization and a clean
[local acceptance](../prompts/VERIFICATION.md) receipt for that revision.
Reproduce the worksheet and refresh both members, paired directions
and evidence pins only on accepted source. Recheck any changed inputs.
Recheck consumers in stages 30, 32, 33 and 59 as applicable. Target,
editor and physical checks need their own builds, exchanges and fixtures.
Remote CI is deferred to promptset end by owner instruction. Release
gates remain open.
