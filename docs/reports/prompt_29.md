# Prompt 29 — Implement microphone templates 27 through 29

| Field | Value |
| --- | --- |
| Stage | 29 |
| Status | PARTIAL |
| Revision | 39ee23294dbafc291229f7131c86226c5ae8d292 |
| Outputs | `acoustic-27-29` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Phase b body checks, 2026-12-29

Focused checks cover the working changes over synchronized `6e17c1e8`.
The title and three paths match input request `20261229-075207`.
The wrapper's 56-test native receipt `20261229-080204-native-33140`
covers the worksheet changes over `3a8d0cb3`. It predates the bodies.
Group acceptance has not run.

The [stage 14 verdict](prompt_14.md#schema-and-runtime-verdict)
is the only prerequisite. [RuntimeBinding](../../src/RuntimeBinding.h)
and [its caller](../../tests/test_runtime_binding.cpp) still match
`f019370f`. Descriptor v1 now has array limits, isolated user keys
and the D105 terminal case stop. These definitions use only the last
of those changes. The framing loop owns the selector and eight-bit ID.
The same body walk handles sizing, decoding, inspection and encoding.
Read all 16 comparison paths at the four [pins](../prompts/SOURCE_MAP.md).
No peer dependency or alternative handoff.

### Source and interpretations

PyMuPDF 1.27.2.2 verified authorized internal access to IEEE Std
1451.4-2004, base edition with the 14 December 2004 imprint. Rechecked
Table A.1, Tables A.4–6 pp. 136–146, A.5 pp. 181–191, 7.3.3, 7.4.4–5,
7.4.7–10, B.3.1.5, B.4.2, B.5.3 and B.6.1–2. The
[input note](inputs/acoustic-27-29-v1.md) records the source search,
open correction project, rights and independent expectations. No
applicable published correction verified. Keep the publication private.
The [original MIT worksheet](../../tests/fixtures/acoustic-27-29-v1.json)
predates these bodies. No startup kit definitions or extra 15 bits.

[Acoustic fields](../../src/AcousticFields.h) use ID controls, CAL
measurements and USR location. The [interpretation](../decisions.md)
in D107 follows the listing under D026. On p. 190 the declaration and
Table A.1 give 29 despite a comment naming 30. Use the listed farad
label without dimensional conversion. Represent linear capacitance
in fF, volume in mm³ and gain or test loss in mdB. Stray capacitance
uses a geometric scale in F. Preserve full widths for excluded values.
Retain polarization 3 on read and reject it on fresh write.

| Body and arrangement | Body bits | Next selector | Record bits | Focused checks |
| --- | --- | --- | --- | --- |
| [27](../../src/Microphone27.cpp) fixed, neither option | 96 | 170 | 173 | Decode and encode |
| 27 with transfer | 156 | 230 | 233 | Decode and encode |
| 27 with test | 106 | 180 | 183 | Decode and encode |
| 27 with test and transfer | 166 | 240 | 243 | Decode and encode |
| [28](../../src/Preamplifier28.cpp) fixed preamplifier alone | 108 | 182 | 185 | Decode and encode |
| [29](../../src/Capacitive29.cpp) capacitive | 114 | 188 | 191 | Decode and encode |

On 27 keep test loss positive below the applied voltage, separate
the two resonances and preserve the response choice. On 28 use signed
gain and the listed low lift scale. Both assign voltage, linear mapping
and AC without consuming bits. On 29 omit the assignments, sign and
measurement location. Keep sensitivity magnitude in V/Pa on 27 and 29.

[D067](prompt_74.md#d067-field-review) excludes 25 layouts. Stop before
passive at 77 on 27, 112 on 28 cases 0 and 2, and 79 on case 1.
For embedded data with fixed settings stop before model at 137, 108
or 136 in case order. Preserve the section from bit 64. Selection 3
is malformed at 74. No calculated extent permits skipping a dispute.

### Reproduction

- Run `python -B tests/check_acoustic_vectors.py BUILD/acoustic.inc`.
  The digest and reversed bit strings matched all 118 records, five
  chains and the undefined case. Separately repeated the
  [placement calculation](inputs/acoustic-27-29-v1.md#independent-reproduction-and-failure-expectations)
  using 72-digit recurrence, rational inversion, calendar lengths,
  weighted bits and 35,259 shorter limits. Both calculations distinguish
  the two calibration groups exchanged in row 52.
- Built [the caller](../../tests/test_acoustic.cpp) with MinGW GCC
  15.1.0, C++17, -O2 -DNDEBUG, the workflow warnings including
  -Wconversion -Werror, exceptions and RTTI disabled and include paths
  include, src and BUILD. Link the three bodies above with BasicTEDS,
  BasicIdentity, BitStream, Scalar, ScalarBinding, Sections, SelectorBinding
  and Descriptor from src. Default arithmetic and -mfpmath=387 passed.
  Checked 18 fresh writes, 20 retained writes, 98 disputed records,
  35,259 shorter reads and 3,632 short fresh destinations. Checked units,
  roles, constants, exceptional codes, swapped field requests, range
  errors, wrong edition and unchanged outputs.
- Three chains passed both directions. Omitted definitions stop at 74
  or at second body 250, 192 or 198. The two longer chains remain
  opaque from the first disputed section. Isolated String5 checks
  cover 0–31 characters for both gain choices. Rows 114 and 11 give
  bodies of 342 and 347 bits, templates of 350 and 355 bits and
  next selectors at 416 and 421. Limits of 356 and 361 truncate
  the final character. Neither path advances the record.
- Built a static archive with `ar rcs`. Linked separate runtime
  measurement clients for rows 3, 8 and 30. All passed and
  `nm -C --defined-only` found only the selected definition in each.
  Updated CMake, both package lists and consumer exclusions. Both
  140-path inventories passed `validate_exports`. Refreshed the
  three template gaps, five clause map digests and consumer digest.
  All 405 evidence claims validated. In a disposable source copy
  with additions, `python -B scripts/check_repository.py` passed.

### Typed records

The wrapper verified main equal to origin/main at `39ee2329` on
2026-12-29. The title and 24 paths match request `20261229-080705`.
Native receipt `20261229-082350-native-67780` passed 8/8 with 57 Release
tests on the body edits over `6e17c1e8`. The following focused checks
cover working changes over `39ee2329`. The stage 14 binding and test
still match `f019370f`. Rechecked the base edition and source locators
above. Corrections remain unverified.

[Acoustic.h](../../include/TEDS/Acoustic.h) exposes measure, encode
and decode calls for the six fixed arrangements. Each uses the
existing descriptor, [single-record writer](../../src/SensorRecord.h)
and [decoder](../../src/DynamicRecord.h). Decode publishes only after
the full record passes. The borrowed original includes user bits.
D108 keeps test presence distinct from excluded loss and separates
the two capacitance units in the names. The preamplifier has no
initials. The capacitive microphone has no measurement location.

Two further D026 conflicts apply. For 28, A.5 pp. 185 and 188 gives
the gate role ID despite CAL in Table A.5 pp. 139 and 142. For 29,
A.5 p. 191 places the date before initials despite the opposite order
in Table A.6 p. 146. The body and typed tests follow the listings.

- Repeated both worksheet calculations with CPython 3.12.10. All 118
  records, five chains, the undefined case and 35,259 shorter limits
  matched. Ran the expanded caller with both GCC builds described
  above. Typed decoding covered 20 admitted or retained cases and
  98 disputed cases. All 18 fresh requests matched the literal bytes.
  Tested all 3,632 shorter limits in both directions for these requests.
  Rejected crossed units, invalid choices, nonfinite values, invalid
  initials, wrong editions, aliases and multiple bodies. Checked
  unchanged destinations, high bits and trailing user data.
- The [generator](../../tests/check_acoustic_vectors.py) compares
  binary64 distances as fractions. For all 6,034 adjacent linear
  code pairs it checks the rounded midpoint and its two neighbours.
  The two volume, pressure and temperature positions bring the total
  to 19,140 code comparisons per build. Default and x87 passed.
- Checked both 144-path package lists with the four additions. Packed
  the host list from a disposable source copy with the distribution
  sentinels. Ran the [archive verifier and regressions](../../tests/test_distribution.py),
  unpacked and installed a Release build with Ninja. Ran the three
  [installed selections](../../tests/consumers.cmake) and checked their
  maps and symbols. The first map probe omitted the executable suffix.
  Quoted the CMake argument and repeated all probes successfully.
  [27](../../examples/host/microphone27.cpp) used 243 bits,
  [28](../../examples/host/preamplifier28.cpp) used 185 and
  [29](../../examples/host/capacitive29.cpp) used 191. Each linked
  only its selected definition. Doxygen passed using tests/Doxyfile
  with output under the build directory.
- Ran `check_inventories` from [the repository regressions](../../tests/test_repository.py)
  on a disposable copy. The three added example mutations invalidated
  the host claim. Refreshed the [stage 4 test digest](prompt_4.md).
  The expanded native vector expects 26 clients plus three with the
  provider. Its prior revision covers only the earlier matrix. The
  wrapper owns the full native suite on these changes.

~~~verified-portions
{
  "mixed-vectors": {
    "result": "PASS",
    "path": "tests/test_acoustic.cpp",
    "sha256": "1458c33416dee5c9e32d110d7eba3a68fcf441befeaf3aa963fb965cdcf96112"
  }
}
~~~

## Review

The first focused runs caught a duplicate catalogue entry in a test
chain with two occurrences of 28 and a wrong pressure offset on 29.
Use one definition per key and start pressure at 131. Repeated the
caller successfully. The first prompt check identified the missing
verified portion. Added the focused caller and its digest above.

Two read-only reviews ran in parallel on the body edits over `6e17c1e8`.
The source review independently checked all 118 lengths, closures
and disputed offsets. Row 8 gives −1.25 dB at 110 and row 30 gives
52.4 pF at 96. It found that pressure on 28 and 29 used the Pa scale
but pointed to PSI in the [unit list](../../src/SensorFields.h).
The original test shared the erroneous symbolic index. A new check
against literal unit names failed on row 8 with the old archive.
Changed the index from 13 to 12, refreshed all three descriptor
digests and checked Pa, °C and Hz through the decoded unit IDs.
The rebuilt archive, three isolated clients and x87 caller passed.

The implementation review traced traversal, stops, error preservation,
registration and inventories. It confirmed the three definition digests,
118 records, string placements, five chains and cut totals. No blocking
finding. Added a check for a disputed second body on 27 and 28 after
that review. In both cases inspection preserves the complete first
section. Repeated the archive caller and x87 build successfully.
A fresh independent check confirmed °C, Pa and Hz at 1, 12 and 26,
the literal label regression, all three revised digests and stops
at 288 and 201 with opaque tails starting at 240 and 188.

Two fresh read-only reviews ran in parallel on the typed changes
over `39ee2329`. The source review matched the 20 supported or
retained examples and all 98 disputed offsets. Confirmed both D026
differences above against the tables and listings. Row 8 has 620 fF
at 82 and −1.25 dB at 110. Row 30 has 52400 fF at 96, date at 145
and initials at 161. The consumer review checked bounds, failure
publication, package selection and all 15,348 gain and test loss
boundary cases. It found no implementation defect.

Reread the prompt against the integrated changes. Reopened
[67](prompt_67.md) for this portion. Phase c review remains pending. No
verified member, hardware, editor, target or conformance claim.
The wrapper owns indexed checks, the full Release suite and sync.
Remote CI deferred to promptset end. Run the workflow on the final
synchronized revision for Clang, sanitizer, 32-bit and platform builds.
Release gates remain open.

## Next action

Check the wrapper receipt, commit and sync, then review the whole
stage from `6e17c1e8` independently in phase c. Keep 29's
member handoff pending until integration, review and acceptance. For
27 and 28 obtain authoritative passive and embedded model, version
and serial rules as applicable, then independent semantic fixtures
for each disputed branch. Recheck consumers in stages 22, 30, 32,
33 and 59 as eligible and refresh the [local audit](prompt_67.md).
