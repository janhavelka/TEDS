# Prompt 29 — Implement microphone templates 27 through 29

| Field | Value |
| --- | --- |
| Stage | 29 |
| Status | PARTIAL |
| Revision | 4bdfaeddd380bec883afd05dea690ae3ce03106a |
| Outputs | `acoustic-27-29` |
| Checks | PASS |
| Classes | source-review, host-test |
| Blocked remainder | Templates 27 and 28 need authoritative passive flag rules and independent semantic fixtures for the disputed layouts. Template 28 also needs embedded identity rules (D067). |

## Evidence

### Phase d acceptance

**PASS covers Template 29 only.** The capacitive microphone has one
fixed layout. The [handoffs](#template-handoffs) cover both directions.
Templates 27 and 28 retain five locally tested fixed layouts. Four
programmable layouts on 27 and 21 programmable or embedded layouts on
28 remain opaque at the [D067 stops](prompt_74.md#d067-field-review).

The wrapper verified main equal to origin/main at 09:18:34 on
2026-12-29. The title and seven paths matched request `20261229-090329`.
Native receipt `20261229-091710-native-73664` passed 8/8 on edits over
`e27c18cc`. Clean acceptance `20261229-091838-acceptance-68972` passed
9/9 on `4bdfaedd` with `clean_source=true`, including the
[generator dependency repair](#phase-d-evidence-repair).

- Release passed 60/60 tests including the shared caller and three
  examples. The offline example reported 40 logical bytes and 84 free.
  Git whitespace, prompt selection, 5,239 local links, 822 prompt
  checks and repository regressions passed. Installed consumer trial
  `a797cb32` verified 144 archive members and passed 26/26 clients
  without a driver. The provider result remains scoped to `b800b2e7`.
- Rechecked the 16 pinned comparison paths and the unchanged stage 14
  binding and test. PyMuPDF 1.27.2.2 reconfirmed authorized internal
  access to the 2004 base edition and the Clause 7 and Annex A and B
  locators below. No applicable published correction verified.
- Both [worksheet calculations](#reproduction) matched all 118 images,
  five chains, the undefined case and 35,259 shorter limits. The
  generated include matched the acceptance and phase c copies byte for
  byte. All three definition digests matched. With unchanged sources
  the four [phase c binaries](#phase-c-verification-2026-12-29) passed
  again, including the 30 and 31 character String5 boundaries on 28.

### Phase d acceptance at e27c18cc

The wrapper verified main equal to origin/main at 09:03:25 on
2026-12-29. The title and nine paths matched request `20261229-085206`.
Native receipt `20261229-090216-native-72628` passed 8/8 on edits over
`b800b2e7`. Acceptance `20261229-090329-acceptance-70228` passed 9/9
on the full revision above with `clean_source=true`. These results
predate the [evidence repair](#phase-d-evidence-repair).

- Release passed 60/60 tests including the acoustic caller and all
  three examples. The offline example reported 40 logical bytes and
  84 free. Git whitespace, prompt eligibility, 5,230 local links,
  822 prompt checks and repository regressions passed. Installed
  [consumer trial](../../tests/consumers.cmake) `5ffe9fbc` checked
  144 archive members and passed 26/26 clients without a driver.
  The provider trial remains scoped to `b800b2e7`.
- Rechecked all 16 pinned comparison paths, the unchanged stage 14
  binding and test, and the three descriptor digests. PyMuPDF 1.27.2.2
  confirmed internal access to the 2004 base edition, imprint, Tables
  A.4–6, A.5 listings and Clause 7 and Annex B locators below.
  Corrections remain unverified.
- Repeated the [two worksheet calculations](#reproduction) with
  Python 3.12.10. All 118 images, five chains, the undefined case and
  35,259 shorter limits matched. The generated include matched the
  acceptance build and phase c byte for byte. With unchanged sources,
  repeated the four [phase c binaries](#phase-c-verification-2026-12-29)
  with their matching runtimes. All passed.

Template 29 has one 114-bit body. Rows 30, 33, 36, 39, 116 and 117
support decode and fresh encode. Row 41 retains polarization 3 at
bit 90 and rejects a fresh write. In row 30, code 158 at 96 gives
52,400 fF and code 43 at 131 gives 101,500 Pa. Day 9555 starts at
145 before the initials at 161. Closure starts at 188 and ends at 191.
At this checkpoint the generator dependency still needed acceptance.

### Phase b body checks, 2026-12-29

Focused checks cover the working changes over synchronized `6e17c1e8`.
The title and three paths match input request `20261229-075207`.
The wrapper's 56-test native receipt `20261229-080204-native-33140`
covers the worksheet changes over `3a8d0cb3`. It predates the bodies.
Group acceptance had not run at this checkpoint.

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

### Phase c verification, 2026-12-29

The wrapper verified main equal to origin/main at `b800b2e7` at
08:41:47. The title and all 30 paths matched request `20261229-082517`.
Native receipt `20261229-084035-native-55076` passed 8/8 on the edits
over `39ee2329`, including 60 Release tests, the acoustic caller and
all three examples. Clean acceptance was still pending in phase c.

- Rechecked [Descriptor v1](prompt_13.md) from `a289d809`, the unchanged
  stage 14 binding and test, the three definition digests and the
  caller digest. Compared the 16 pinned paths with local upstream refs.
  AT21CS11 and TMP1x2 match at `2cdf531c` and `9cd8afe8`. All four
  TMP11x paths differ at `892a93e6`, as do all three OneWireEEPROM
  documents at `7f6d12cc`. No peer code was adopted.
- At `b800b2e7`, PyMuPDF 1.27.2.2 confirmed the base edition, imprint
  and cited locators. The [Cor 1 notice](inputs/acoustic-27-29-v1.md#sources-and-scope)
  identifies a project. No published correction verified. Repeated the
  generator and separate placement calculation above with Python 3.12.10.
  All 118 records, five chains, undefined case and 35,259 shorter limits
  matched. The 25 disputed layouts retain raw expectations only.
- Rebuilt and ran the focused caller as above with GCC 15.1.0 x87
  and LLVM-MinGW 23.1.8 on i686 and x86-64. Repeated x86-64 with
  `-O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer`.
  The first x87 invocation selected LLVM's g++ alias, which rejected
  `-mfpmath=387`. Selected GCC explicitly and repeated it. All four
  builds passed, including 19,140 linear comparisons each.
- Verified 26 passing clients in wrapper trial `62629378`. Checked
  the 65 exported provider files against the Git blobs at
  [the stage 40 pin](prompt_40.md#source-review)
  `3085b322077fffb498471c98f0ff61a98af99f34`. On clean `b800b2e7`,
  ran `cmake -P tests/consumers.cmake` with the registered arguments,
  a separate work directory and that export and revision. Trial
  `497962d4` passed 29/29 and rejected missing, mismatched and modified
  providers. Both trials verified 144 archive members and checked
  isolated link maps and symbols with GCC 15.1.0, CMake 4.0.1 and
  Ninja 1.12.1.

### Template handoffs

The [MIT worksheet](../../tests/fixtures/acoustic-27-29-v1.json)
predates the codec. Its [independent derivation](inputs/acoustic-27-29-v1.md)
gives literal images and field values. The [caller](../../tests/test_acoustic.cpp)
checks rows 30, 33, 36, 39, 116 and 117 in both directions. Each
114-bit body starts at 74 and ends at 188. Fresh writes match all
191 meaningful bits at exact capacity and leave higher bits intact.
Omission stops at 74 and preserves the original. Row 41 checks
retention of polarization 3 and rejection on fresh write.

The chains 28 → 29 and 29 → 27 put the second body at 192 and 198.
Inspection with the second definition omitted keeps the first section.
These chain checks confer no handoff on 27 or 28. The prior
mixed-vectors portion used the same caller with SHA-256
`1458c33416dee5c9e32d110d7eba3a68fcf441befeaf3aa963fb965cdcf96112`.

~~~template-handoffs
[
  {"template":29,"branch":"capacitive","direction":"decode","producer":29,"revision":"4bdfaeddd380bec883afd05dea690ae3ce03106a","fixture":"tests/fixtures/acoustic-27-29-v1.json","sha256":"f62b72ece46a81aae0e73d87777936102b3a16514c51c18826a4cffc92bee328"},
  {"template":29,"branch":"capacitive","direction":"encode","producer":29,"revision":"4bdfaeddd380bec883afd05dea690ae3ce03106a","fixture":"tests/fixtures/acoustic-27-29-v1.json","sha256":"f62b72ece46a81aae0e73d87777936102b3a16514c51c18826a4cffc92bee328"}
]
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

### Phase c independent review

Two fresh read-only reviews ran in parallel on `6e17c1e8..b800b2e7`.
The source reviewer checked the worksheet digest, all extents and
closures, 98 disputed offsets, five chains and the undefined case.
Reproduced row 3 at bit 148 independently. Code 109 gives a lift
ratio of about 1.3861227746. The long String5 cases put the next
selector at 416 and 421. Rechecked three missing D026 notes against
the 2004 text. The implementation and worksheet follow the listings.

- Tables A.4 and A.5 pp. 137 and 142 give Hz for the lift ratio.
  Use the dimensionless ratio in A.5 pp. 183 and 187 and B.5.3.9
  p. 281. The low lift frequency itself remains in Hz.
- On pp. 137 and 145 the tables put mapping before signal type.
  Follow A.5 pp. 183 and 189 for signal type before mapping. Both
  assignments consume zero bits under 7.4.8.
- For 28 case 1, Table A.5 p. 142 gives no numeric response width
  and shows another low-pass frequency after the second quality
  factor. A.5 pp. 187–188 gives one response bit and ends the group
  at that quality factor. This determines raw placement only.

The caller reviewer traced publication, bounds, opaque stops, package
selection and omission. Independent arithmetic confirmed the cut totals
and 15,348 gain and loss comparisons. The expanded consumer vector still
cited `9a9e21c2`, which covered [23 plus three clients](prompt_28.md#phase-c-verification-2026-12-29).
Updated it to the reviewed revision after the two trials above.

Reread the full prompt against the integrated diff. Corrected the
README and scope notes that still treated all microphone work as
planned. Clarified exact export for unknown polarization. No codec or
fixture change. [Stage 67](prompt_67.md) remains reopened. Phase c
published no member, hardware, editor, embedded target or conformance claim.
Remote CI is deferred to promptset end. Run the workflow on the final
synchronized revision. Release gates remain open.

### Phase d evidence repair

Two fresh parallel read-only reviews covered `6e17c1e8..e27c18cc`.
The source reviewer independently reconstructed all seven Template 29
images using logarithmic inversion, linear scales and calendar arithmetic.
The caller reviewer unpacked those images and checked omission, bounds,
aliases, retained codes, package selection and the clean receipt. Rechecked
the field offsets above. The 98 disputed examples on 27 and 28 stop at
the expected property. No codec or fixture change.

Both reviews found that the [claim validator](../../scripts/check_evidence.py)
omitted the [generator](../../tests/check_acoustic_vectors.py) used to
build the caller. Reproduced on a disposable copy with the new
[`check_inventories` regression](../../tests/test_repository.py). Changing
only the generator left both synthetic Template 29 claims current.
Added the generator to `TEMPLATE_GENERATORS` and repeated the regression
successfully. Updated the [stage 4 test digest](prompt_4.md).

A fresh independent review of the repair over `e27c18cc` confirmed
that changing either the caller or generator invalidates exactly two
claims with 29 alone and six with all three selected. The synthetic
cases establish no member handoff. Reread the prompt against the diff.
The [subsequent receipt](#phase-d-acceptance) covers this repair.

### Phase d publication review

Two fresh read-only reviews ran in parallel on `4bdfaedd` and the
proposed handoffs. The source reviewer rebuilt all seven Template 29
images using decimal logarithms, linear inversion and calendar
arithmetic. All 118 extents and 98 disputed offsets matched. The
caller reviewer independently unpacked the seven images and checked
capacity, aliases, omission, package isolation, the generator dependency
and both handoffs against the clean receipt. Both confirmed the scope
and the row 30 offsets above. Clarified the historical phase c verdict.

Reread the prompt against the integrated changes. The register has
406 claims. The 402 unrelated claims and 318 earlier handoffs are
unchanged. In a disposable copy, changing the caller, generator, public
header, acoustic fields, dynamic decoder or capacitive definition alone
invalidated exactly the two new claims. Changing this report also
invalidated the two gaps on 27 and 28. Both validators rejected an
altered worksheet and passed again after restoration.

## Next action

Resume work on Templates 27 and 28 when authoritative guidance resolves the passive
flag under 7.4.5.2.2 and B.6.2.1. Embedded identities on 28 also
need model, numeric version and serial rules under B.6.1.1–2 and
Table 2. Verify permitted use and independent semantic fixtures for
each affected branch before enabling it. Repeat both directions,
omissions, chain and consumer tests. Recheck consumers in stages 22,
30, 32, 33 and 59 as eligible and refresh the [local audit](prompt_67.md).
Remote CI stays deferred to promptset end. Editor exchange, hardware,
conformance and release qualification remain open.
