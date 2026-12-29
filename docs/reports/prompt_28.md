# Prompt 28 — Implement acceleration and force templates 25, 26 and 43

| Field | Value |
| --- | --- |
| Stage | 28 |
| Status | PARTIAL |
| Revision | 619f749e54049251296c4913912ce8547f8a4682 |
| Outputs | `dynamic-force-25-26-43` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Phase b body checks, 2026-12-29

The body checks used working changes over the synchronized worksheet
commit `a9b85f14`. The wrapper's 52 native tests at
`2e315a21` predate these changes. Group acceptance remains open.

The only prerequisite is the [stage 14 binding](prompt_14.md#schema-and-runtime-verdict).
Compared [RuntimeBinding](../../src/RuntimeBinding.h) and
[its test](../../tests/test_runtime_binding.cpp) with `f019370f`.
They match. Prior changes to [Descriptor](../../src/Descriptor.cpp)
added array caps, array preflight and isolated user keys. These bodies
use none of those features. D105 adds one terminal operation to the
same Descriptor v1 traversal. DecodedResult v1 is unchanged. Read all
16 comparison paths at the four [pins](../prompts/SOURCE_MAP.md).
No peer implementation or alternative handoff is used.

PyMuPDF 1.27.2.2 reconfirmed authorized internal access to IEEE Std
1451.4-2004, base edition dated 14 December 2004. Rechecked Tables
A.2 pp. 128–131, A.3 pp. 132–135 and A.21 pp. 167–169, A.5 pp. 173–181
and 242–246, 7.4.5.2.2, Tables 15–16, B.3.1.5–6, B.5.3, B.6.1.1–2 and
B.6.2.1. The [input note](inputs/dynamic-force-v1.md) gives the edition,
correction project and permitted fixture provenance. No applicable
published correction verified. No redistribution of the publication.

### Reviewed arrangements

The [independent worksheet](../../tests/fixtures/dynamic-force-v1.json)
predates these bodies. The separate A.5 calculation in the
[reproduction notes](inputs/dynamic-force-v1.md#reproduction-and-failure-expectations)
confirmed all 48 literal records, three chains and 4,793 shorter limits
on rows 0–19. The [placement table](inputs/dynamic-force-v1.md#placement)
covers all 20 layouts. A raw length never authorizes skipping a body.

| Definition | Fixed case | Body bits | End from bit 74 | Record bits | Local directions |
| --- | --- | --- | --- | --- | --- |
| [25](../../src/Iepe25.h) | IEPE acceleration | 103 | 177 | 180 | Decode, encode |
| 25 | Acceleration with transfer | 141 | 215 | 218 | Decode, encode |
| 25 | IEPE force | 115 | 189 | 192 | Decode, encode |
| 25 | Force with transfer | 153 | 227 | 230 | Decode, encode |
| [26](../../src/Amplifier26.cpp) | Amplifier alone | 104 | 178 | 181 | Decode, encode |
| [43](../../src/Amplifier43.cpp) | Amplifier alone | 103 | 177 | 180 | Decode, encode |

- The record loop consumes selector and ID. [25](../../src/Iepe25.cpp)
  distinguishes V/(m/s²) from V/N. Force adds stiffness and mass below
  the gauge. Transfer adds low-pass frequency, resonance, quality,
  slope and temperature coefficient. Under D026 phase on 25 belongs
  only to programmable force. B.3.1.6 Table B.5 p. 254 gives direction
  3 an inapplicable meaning. Under 7.4.5.4 p. 38 the local enumerations
  on pp. 176, 180 and 245 define only indices 0–2. Follow the local
  list as in D093. Row 38 retains 3 as unknown at bit 100 and keeps
  later fields. Reject 3 on fresh writes.
- [Amplifier fields](../../src/ChargeAmplifier.h) use separate 13-bit
  and 12-bit V/C scales starting at 10⁷ and 5 × 10⁷. Both include
  low-pass frequency and six phase bits without an attached sensor.
  No axis or optional transfer selector in these cases. Keep the
  [V/C exponent conflict and mode 6](inputs/dynamic-force-v1.md#values-and-units)
  open. D105 uses labelled subunits without conversion to SI.
- [Shared properties](../../src/DynamicFields.h) use ID controls
  and zero-bit assignments for voltage, linear mapping and AC in
  listing order. The controls select CAL response properties. Location
  is USR. Initials share one tag. Excluded numbers and unused metadata
  retain their full widths.
- [D067](prompt_74.md#d067-field-review) still applies to every
  programmable and attached case. Before passive the body consumes
  four bits including default. Before attached model it consumes
  15 bits including manufacturer. The diagnostic is at bit 78 or 89
  even if the disputed value is zero. Inspection keeps the rejected
  section from its selector. Function constants have no storage and
  no operational binding here. The manifest keeps all three IDs
  partial and the register keeps their gaps. No member handoff.

### Focused checks

Ran `python -B tests/check_dynamic_force_vectors.py BUILD/dynamic_force.inc`.
Compiled [the caller](../../tests/test_dynamic_force.cpp) with MinGW
GCC 15.1.0, C++17, -O2 -DNDEBUG, the workflow warning flags including
-Wconversion -Werror, exceptions and RTTI disabled, include paths
include, src and BUILD. Linked Iepe25, Amplifier26, Amplifier43,
BasicTEDS, BasicIdentity, BitStream, Scalar, ScalarBinding, Sections,
SelectorBinding and Descriptor from src. Default and -mfpmath=387 passed.

- Checked 15 fresh and 16 retained encodings, field values, units,
  roles, exclusions, inactive branches, short destinations, high-bit
  preservation and unknown axis rejection. The other 32 rows stop
  before the first dispute on reads, sizing and attempted writes.
  All 11,140 shorter reads and 2,954 shorter fresh write limits passed.
  Rejected wrong edition, selector 2 in one bit, crossed response
  fields, invalid ranges, extra assignments and transfer on an
  amplifier alone. Failed writes preserved output.
- All three chains decoded and encoded. Omitted definitions stopped
  at 74 or at 225, 188 and 187 for the second member. Switching
  the second mode to programmable preserved the first section.
  Corrected a test assumption that a disputed body and a missing
  definition start their opaque tails at the same bit. Repeated
  both builds successfully.
- Regenerated selector and runtime vectors with the CMake translators.
  Compiled and ran test_selector_binding, test_runtime_binding and
  test_descriptor separately with the shared sources and Prefix.
  All passed. Archived the shared sources and three definitions
  with `ar rcs`. Three separate runtime measurement clients for rows
  1, 8 and 14 passed. `nm -C --defined-only` found only the selected
  definition in each. Updated both package inventories, CMake and
  the consumer exclusions. Both 130-path inventories passed
  `validate_exports` with the checkout additions included. Refreshed
  the three template gaps, five clause map references and four
  descriptor, binding and consumer digests. All 405 claims validated.
  In a disposable checkout copy with the additions included,
  `python -B scripts/check_repository.py` first found a second sizing
  row for 25. Linked the force row to its definition like the other
  examples. The repeat passed with 5,039 local links. The wrapper
  owns indexed checks and CTest.

### Typed records

On 2026-12-29 the wrapper confirmed main and origin/main at `619f749e`.
Its 53-test receipt covers body changes over `a9b85f14`. The following
focused checks cover working changes over `619f749e`. Rechecked the
base edition, the same A and B locators, 7.4.5.4 and Tables 15–16.
Reproduced the worksheet again with the separate placement calculation
(48 records, three chains and 4,793 shorter limits for the first 20).
The stage 14 binding and its test still match `f019370f`.

[DynamicForce.h](../../include/TEDS/DynamicForce.h) exposes measure,
encode and decode for the six fixed arrangements above. The
[shared decoder](../../src/DynamicRecord.h) reads the runtime result
directly because occurrence 2 holds a response without a physical
range selector (D106). [25](../../src/Iepe25.cpp) binds the sensitivity
unit to the sensor type. A present transfer group with excluded values
still takes 38 bits. The [amplifier calls](../../src/AmplifierRecord.h)
take the gain scale from the selected definition and publish its ID.
Use only listed V/C and slope labels. No conversion or D067 exception.

- Regenerated the caller inputs and repeated both GCC builds described
  above. The typed calls checked all 48 literal images, including 32
  unsupported bodies and one retained unknown axis. The other 15
  matched fresh writes and all 2,954 shorter read and write limits.
  Checked wrong edition, missing selections, aliases, high bits,
  trailing user data, nonfinite values and crossed units and ranges.
  A first phase test reused a gain above the maximum on 43. Kept that
  rejection and selected 5 × 10⁷ V/C for the shared phase test.
- Compared 840 inputs around the 280 adjacent-code midpoints for
  phase, slope, temperature coefficient and reference temperature.
  The [generator](../../tests/check_dynamic_force_vectors.py) compares
  binary64 distances as fractions. Both phase positions give 1,026
  code comparisons in total per build. Both builds passed.
- Ran the [three examples](../../examples/README.md#acceleration-and-force)
  against a focused static archive. Verified both 136-path inventories
  including the additions. Packed the host list, ran the distribution
  verifier and archive regressions, unpacked and installed a Release
  archive with CMake and Ninja. Compiled separate clients with only
  the installed headers and library. Force used 230 bits, 26 used 181
  and 43 used 180. The map and symbol assertions from
  [consumers.cmake](../../tests/consumers.cmake) passed for each.
  Doxygen passed. The native build vector lists the expanded matrix.
  Its prior revision covers the earlier matrix only. The wrapper still
  owns the full consumer run and native checks for this change.
- The [inventory regressions](../../tests/test_repository.py) passed
  on a disposable copy including all new files. Each new example
  invalidates the native consumer claim. Updated the
  [stage 4 test digest](prompt_4.md) after the checker flagged it.

~~~verified-portions
{
  "mixed-vectors": {
    "result": "PASS",
    "path": "tests/test_dynamic_force.cpp",
    "sha256": "47934ca97eeda81b0779c8baf6f8b7d504cfebf432b30b930b1e9f6d78327331"
  }
}
~~~

## Review

Two parallel read-only reviews covered the body edits over `a9b85f14`.
The source review independently calculated six lengths and reproduced
rows 0, 1, 4, 5, 8 and 14 from ID through closure. Rechecked its Table
B.5 finding against all three A.5 lists and clarified D105 above.
The runtime review checked prefix publication, staging and all 48
boundaries, including 18 passive and 14 model stops. It flagged
missing tests for the terminal instruction's work cost. The added
checks passed at both boundaries on both builds. Five work units
before passive or three before model give LimitExceeded. One more
reaches UnsupportedContent at the same bit.

Reread the prompt against the integrated body changes and the D067
limits. Reopened [67](prompt_67.md) for the new portion. Independent
phase c review and phase d acceptance are pending. Remote CI deferred
to promptset end. No editor, hardware, calibration, conformance or
release result.

Two further parallel read-only reviews covered the typed changes over
`619f749e`. The source reviewer independently checked rows 0, 1, 4,
5, 8 and 14, including row 5 slope and coefficient at 147 and 154,
phase at 105 and 104 and both D067 stops. No discrepancy. The API
reviewer traced publication, scaling, bounds and aliases and ran
the two focused binaries and three examples. Added the suggested
single-record rejection checks for all three chains. Both builds
passed again. The prefilled outputs were unchanged at the omitted
second body. Refreshed the test digest and report after review.

## Next action

In phase c verify the wrapper receipt, review the complete change
since `a9b85f14` independently and check the expanded consumer matrix
against the revision that actually ran it. Keep the
disputed fields opaque. To extend coverage obtain an authoritative
exception or clarification for passive and the attached model,
numeric version and serial. Verify permitted use and independently
derive semantic vectors for those cases before enabling either
direction. Retest the chains and consumers before publishing any ID.
