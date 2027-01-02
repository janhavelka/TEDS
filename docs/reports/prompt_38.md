# Prompt 38 — Review and implement ISO/IEC/IEEE 21451-4:2010

| Field | Value |
| --- | --- |
| Stage | 38 |
| Status | COMPLETE |
| Revision | 73436593e347293f7a69089d24ca4978a5d24567 |
| Outputs | `iso-mixed-mode` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance, 2027-01-02

Accepted **raw Basic reads and writes, prefix inspection and ordinary
page encoding and decoding** under both explicit tags. Stage 8 is the
only parity input. No template handoff or full codec verdict applies.

The 12 paths in request `20270101-174556` matched the phase c commit.
Receipt `20270101-175254-native-39044` covered working changes over
`e39af926`. Clean receipt `20270102-103704-acceptance-46200` passed
9/9 checks on synchronized `73436593`, before this report update.
The [Release commands](prompt_37.md#phase-d-acceptance-2026-12-31)
and versions matched stage 37. CTest passed 67/67 including consumers.
The offline example reported model 9029, serial 11259375, Chr5 code 18
and 84 free bytes. Git whitespace, eligibility, repository validation
(6,266 links), 822 prompt checks and repository regressions passed.

Repeated the [raw builds](#focused-checks) with projection and no
template sources. The corrected [client](reader-walkthrough.md#replay)
returned 0 for the original, 2 for both wrong lengths and 3 for a
corrupt last page. All four [replay cases](raw-reader-replay.md#replay)
passed with the raw sources and again with the Release archive.
The same archive passed the 60 ISO refusal checks and selector probe.
`python -B tests/test_host_runner.py` and Doxygen 1.13.2 with
`tests/Doxyfile` and a separate build output directory passed.

### Phase b, raw parity, 2027-01-01

Focused checks passed on the working changes over synchronized `46dede15`.
[Stage 8](prompt_8.md) supplies `audit-raw-foundation` at `25cdde35`.
No alternative, template handoff or full codec verdict is used. At the base
the report digest was `fbec9f6d8f78f23baa3a1df4748da54e3dcd2af87864fc1ce5c6a550b1afa5b0`.
Verified the three subject reports, two test sources and replay. Since
that review the shared Basic start and semantic identity were separated.
Rechecked the raw routes and refreshed the shared file references in
4–8 in producer order. The current pin includes the phase c retests.

~~~verified-portions
{"iso-mixed-vectors":{"result":"PASS","path":"tests/test_boundaries.cpp","sha256":"0ccd4f0177d67a49f9ce09ecf7a9a5acdf18910c524298d6c70775519d7d8218"}}
~~~

~~~parity-inputs
{"8":{"revision":"25cdde3577223568bddbb1369bcfe7d421814306","sha256":"7ebd9df27e45b10ba021d940fb503e3053fc570d22cfba8fe056180130b4357b"}}
~~~

### Sources and limits

Checked the [publication tags](../../data/standards.json) and both
authorized internal base copies using PyMuPDF 1.27.2.2. Verified the
IEEE 1451.4-2004 imprint of 14 December 2004 and the ISO first edition
of 2010-05-15. Rechecked the foreword and the relevant page bodies against
[TEDS-S060](../audit-2026-12-16-standards.md). Fast-track adoption retains
the printed locators and raw layouts below. Clause 2 dates ISO/IEC 10646-1
to 2000 in place of 2002. Informative Annex N adds participants. Neither
affects these numeric operations. Corrections remain unverified after
local and publisher checks. See the [open Cor 1 question](inputs/tdl-user-v1.md#source-and-limits).
No redistribution of publications or extracts.

Both [independent inputs](inputs/iso-mixed-v1.md) are original MIT
synthetic examples. Verified the [worksheet](../../tests/fixtures/iso-mixed-v1.json)
SHA-256 `df85d61dec79474ec25bc90fbabb46f4caa9f0d63ebf84165598b46ca34b4b94`.
Python 3.12.10 repeated shifted addition and low-bit-first concatenation
for both origins, unpacked all seven fields, reproduced the six cuts
and checked 256 single-bit changes per page. Sums 1137 and 1075 require
8F and CD respectively. Balanced changes can pass. Neither origin is a
device or editor capture.

### Dispatch and responsibilities

The [reader guide](../reader-api.md#iso-mixed-mode-raw-operations) lists
the paired surface. [Boundary tests](../../tests/test_boundaries.cpp)
run each origin under both exact tags. No edition is rewritten or inferred.
The caller retains the original, label and extent alongside untagged results.

| Both base editions | Public operation and guarded path | Paired check |
| --- | --- | --- |
| 5.1.1 Tables 2–3, pp. 10–12 | `decodeBasicRaw(LogicalImage)` bounds bytes and delegates to the bit overload. `checkInput` checks `supportsRawBasic` before the span. `encodeBasicRaw` checks the same pair and capacity before `writeBasic`. | `pairedPrefix` checks all five raw fields, eight written bytes, tail, short spans and serial overflow at 40/4. |
| 6.3.1 Table 4, 6.5 Figure 7 and 6.5.1–2, 7.2.1–2, A.1 Table A.1, pp. 19, 21–24, 126 | `inspectPrefix` bounds bytes for `inspectPrefixBits`. `readBasicStart` uses `checkInput` and private `ordinaryId`. Only ordinary starts reach `decodeBasicRaw`. | `pairedPrefix` tests 16/17 and 16381/16382, stops at 14/64/66/74, IDs 30, 31 and 255, byte and bit truncations and impossible backing lengths. |
| 5.1.2 and 6.2.2, pp. 11–12, 16 | `encodePage` and `decodePage` delegate to `encodePagedImage` and `decodePagedImage`. Both check `supportsOrdinaryPages` before processing data with private sum helpers. | `pairedPages` checks bytes, views and lengths in both page orders, incomplete and short writes, and checksum failure at 0/0 or 256/1 before any publication. |

Every failure returns its own diagnostic and preserves all result fields,
views and destination bytes. No template sections are committed on this path (D063).
The [reader tests](../../tests/test_reader.cpp) keep the public
`isOrdinaryManufacturerId`, `checksum8`, `checksum8Valid`,
`planPagedStorage` and both register transforms closed under ISO.
`inspectBasicSelector` guards identity decoding before the shared start.
Identity writing and Chr5 retain independent checks. Projection inspection,
host file interpretation, CLI, node and register assembly, port and adapter
selection keep their own restrictions. Descriptor lookup retains the edition
in the key. An unbound synthetic key can carry ISO. A definition with a
wire ID width must still carry the IEEE tag. A plausible value cannot
prove a label or justify retry.

Table A.1 identifies IDs 25–43. Every ISO body in that range, later
registrations, private definitions and user content remain opaque.
No ISO semantic identity, scalar or selector binding, record traversal,
TDL, extension, sizing, editing or special mapping is qualified.
Keep all bits beyond the prefix. Electrical interface, access, programming,
registration and calibration admission belong to other roles. No physical,
interoperability or conformance claim.

### Focused checks

- Before enabling ISO, the new cases failed for each origin only with ISO
  selected. After dispatch changes the same cases passed. MinGW GCC 15.1.0
  built and ran `test_boundaries` and `test_reader` directly without
  identity or template sources. Repeat for each suite as below from the
  checkout, with a writable build directory in `$work`.

~~~powershell
$raw = 'src/BitStream.cpp','src/BasicTEDS.cpp','src/Prefix.cpp','src/StorageImage.cpp','src/ReadSource.cpp'
$flags = '-std=c++17','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti','-O2','-Iinclude'
foreach ($suite in 'boundaries','reader') {
    g++ @flags "tests/test_$suite.cpp" @raw -o "$work/$suite.exe"
    if ($LASTEXITCODE) { throw "compile $suite" }
    & "$work/$suite.exe"
    if ($LASTEXITCODE) { throw "run $suite" }
}
~~~

- Same flags and raw sources passed the four-case [stage 8 replay](raw-reader-replay.md#replay)
  in place of the archive, projection and application-register tests.
  Foundation and identity added `src/BasicIdentity.cpp`. Node tests also
  added `src/NodeImage.cpp`. Raw file tests passed with `-Iexamples/host`
  and `examples/host/RawFile.cpp` after correcting the include path.
  Symlinks unavailable here. Repeat the file suite on POSIX.
- A temporary consumer compiled against all core sources with the same
  flags called measure, encode and decode for each of the 19 public template
  IDs plus the three calibration workspace queries. With the ISO tag and
  value-initialized remaining arguments all 60 returned
  `UnsupportedEdition`. A temporary copy of `test_selector_binding.cpp`
  using ISO as `wrong` also passed with the generated selector worksheet.
  These rejection checks provide no template parity.
- [Coverage](../../data/coverage.json) separates the three raw operations
  from the full codec gap. [Register checks](../../scripts/check_evidence.py)
  bind direction, both sources, implementation, literal fixture, worksheet
  and test. `tests/test_repository.py` function `check_inventories` passed
  in a disposable checkout, including wrong tag, direction, branch,
  provenance and changed file cases. Doxygen 1.13.2 passed
  `doxygen tests/Doxyfile`. No new package files or test targets.
- Verified all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four
  MIT notices at their immutable pins. No peer code or dependency adopted.
  The prompt checker selected 38 after adding the fixture portion and
  correcting the report title encoding. The repository checker passed
  with 420 claims. The 39 updated digests include three new ISO rows and
  a documentation change to the historical embedded build reference.
  No new embedded build is claimed.
  Wrapper receipt `20270101-174349-native-53844` passed inventory, whitespace,
  native build, 67 tests, prompt and repository checks on working changes
  over `46dede15`. Clean acceptance followed in phase d. Remote CI deferred by owner
  to promptset end, including Linux sanitizer, Clang and 32-bit checks.

## Review

Reread [stage 38](../prompts/38_iso-mixed-mode.md) against the integrated
diff. Two parallel read-only reviews over `46dede15` checked the source
and worksheet independently and traced the C++ changes through consumers.
Both found missing byte-overload failures. Added seven-byte Basic and
nine-byte prefix checks at 40/4 and 66/6 with unchanged outputs.
Reset the page before changing just the manufacturer. The implementation
review also identified missing successful two-page order checks and
ambiguous selection guidance. Added both orders with exact 64/62-byte
extents and clarified the public header. The revised boundary suite passed.
Reopened [44](prompt_44.md) and [67](prompt_67.md) for the new subject.

### Phase c independent review, 2027-01-01

Two fresh parallel read-only reviews covered `46dede15..e39af926`.
The source reviewer confirmed both base editions, printed locators,
worksheet values, six cuts per origin, 512 single-bit failures and the
stage 8 references. The consumer reviewer traced the public calls and
their callers through identity, projection, definitions, storage and
host consumers. Both page orders and byte and bit diagnostics agreed.
Neither reviewer found unintended ISO access.

Rechecked both editions with PyMuPDF and reproduced the worksheet with
Python 3.12.10. Verified the 16 comparison paths and four licenses at
the original pins. Compared with local tracking refs. Three AT21CS11
paths, all four TMP11x paths and all three OneWireEEPROM paths differ.
No sibling code adopted. The stage 8 prompt, replay, bit I/O and read
source still match `25cdde35`. Rechecked the changed Basic, prefix,
storage and test sources against their callers.

Confirmed two consumer review findings. The projection comment now
states that projection checks the edition itself. The reader test uses
distinct nonzero page and logical output markers. Two temporary builds
that cleared one output each before refusing ISO both failed that test.
The lead also reproduced exit 3 in the [stage 1 client](reader-walkthrough.md#replay).
It expected ISO refusal. The stage 8 replay borrows the port without
calling that check. Changed the client to reject IEEE 1451.0-2024.
The original, short, long and corrupt files returned 0, 2, 2 and 3.
No library behavior changed in phase c.

On the working changes over `e39af926`, the raw-only commands above
passed for boundaries, reader, projection and all four replay cases.
Repeated the 60 typed refusals with all core sources. To repeat the
selector probe, generate `selector_vectors.inc` with
`python -B tests/selector_vectors.py "$work/selector_vectors.inc"`.
In a build-directory copy of [the selector suite](../../tests/test_selector_binding.cpp)
set only `wrong` to `Edition::Iso21451_4_2010`. Use the raw flags and
sources above with `-Isrc`, the build include directory and the
SelectorBinding, Sections, ScalarBinding, Scalar and BasicIdentity
sources. The probe passed. These extra probes run separately from CTest.
Doxygen 1.13.2 passed. Refreshed seven register digests for the reader
test and projection comment. Recomputed the stage 4 and 8 subject and
check digests, the parity pin and the unchanged worksheet digest.

### Phase d independent review, 2027-01-02

Two fresh parallel reviews covered `46dede15..73436593`. The source
reviewer compared the ten cited pages of both base editions and
reconstructed both worksheet cases. The consumer reviewer traced the
shared calls and separate edition checks through the public and host
callers, including the phase c corrections. Neither found a blocker.

Reread stage 38 against the full diff. Rechecked both editions with
PyMuPDF 1.27.2.2, both independent calculations, all seven fields,
six cuts per origin and 512 single-bit checksum failures. Verified the
worksheet digest `df85d61d`, the stage 8 pin `7ebd9df2`, the stage 4
and 8 subject and check digests and the boundary test pin. Verified
the 16 comparison paths and four licenses from pinned Git objects.
Tracking differences matched phase c. No sibling working files used.

## Next action

Include this raw scope in the reopened [storage review](prompt_44.md)
and [local audit](prompt_67.md). Keep other ISO operations disabled
until independent pairs, producer pins and applicable handoffs exist
for each direction. Recheck published corrections when available.
Repeat the file symlink cases on POSIX. Remote CI is deferred by the
owner until promptset end. Hardware and release gates remain open.
