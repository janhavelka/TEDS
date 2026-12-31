# Prompt 78 — Build the campaign runner and read-only fixture firmware

| Field | Value |
| --- | --- |
| Stage | 78 |
| Status | BLOCKED |
| Revision | 618e7815a6b9f1d024efd5b513e1ac1c520161c3 |
| Outputs | `bench-runner` |
| Checks | FAIL |
| Classes | source-review, host-test |
| Driver | 3085b322077fffb498471c98f0ff61a98af99f34 |

## Evidence

### Fixed profiles under Clang

On 2026-12-30 [stage 67](prompt_67.md#record-edit-review-phase-b)
retested the local portion with a test change over `450e5f36`.
Clang 23.1.8 rejected the fixed DS24B33 builds for both 62 and 64.
The profile macro expanded to a comparison of the same enumerator
with itself. The test now compares the simulated and configured profiles
directly. It still checks rejection and zero activity on every mismatch.

Repeated all four fixed builds with warnings as errors. The [offline
selection](prompt_67.md#observer-retest-after-stage-33) passed 18/18 with GCC 15.1.0 Release and
Clang 23.1.8 Release with interprocedural optimization. Refreshed only
the local test digest below. The original delivery revision, driver,
firmware, host protocol and failed ESP results are unchanged. Require
a fresh rehearsal and freeze before any physical use.

### Attended selection of independent sensors

Phase b, 2026-12-29. Focused checks cover the working changes over
the revision above, synchronized at 04:22:10. Request `20261229-040539`
matches its title and nine paths. Wrapper receipt `20261229-042120-native-3772`
passed eight checks including 52 native tests on the preceding observer
edits over `66c644c` only. Wrapper checks and synchronization for this
change are pending. The [ESP provider failure](#fixed-observation-builds)
keeps overall checks at FAIL. [Missing driver and mapping work](#next-action)
blocks further delivery.

[hil.py](../../scripts/hil.py) selects one of the [two synthetic sensors](#independent-sensors)
per case from the complete binding. The prompt shows A or B and keeps
the ROM and association private. Each [host observer](../../tests/test_bench_observation.cpp)
uses the same simulated route for both sensors. It checks the Match ROM
bytes and two reads of the selected memory with no reads of the other
before publishing a single frame. The B selection uses `--sensor-b` only
on the test executable. No new request field, receipt format, firmware
switch or permission. Keep the original runner and binaries with prior
receipts. See the [request examples](../../examples/onewire-bench/README.md#rehearse-operator-holds).

Rechecked the [source comparisons](#source-checks), sole prerequisite
[39](prompt_39.md), [ordinary reader](prompt_40.md), and all three
[Template 33 decode handoffs](#offline-replay). The same 16 comparison
paths, four MIT notices, 65 provider files and stage 15 worksheet digest
checked out. No local tag at the pin. Reopened IEEE 1451.4-2004 internally
with PyMuPDF 1.27.2.2 at the [ledger](../prompts/PROGRESS.md#external-inputs)
locators, including 4.2.2, 5.1.1–2, 6.3.1 and 6.4 for identity and node
separation. Corrections remain unverified. Reused the independent worksheet.
The sensor pair is synthetic. No new independent fixture or hardware result.

Windows, same Release provider build B and [tools](#focused-checks).
Ran the [build and CTest commands](#saved-frame-import), the four
[helper commands](#bounded-helper-output) and both additional
[route and Basic commands](#observer-failures-and-bridge-references).

- PASS CTest 18/18 including five link inspections and the real ordinary
  adapter with the fake bus. CLI and helpers 12/12, replay 24/24,
  route 4/4, attended 49/49. No resource warnings. Both worksheets
  passed including all 32 Chr5 codes and 414 bridge combinations.
- [Route](../../tests/test_bench_route.py) and [attended](../../tests/test_bench_attended.py)
  tests share the [sensor inputs](../../tests/test_bench_replay.py).
  Checked both geometries, identical and different bytes with repeated
  Basic identities, corrupt pages, crossed selectors, references and frames,
  stale approval, changed request at the hold and changed sensor during
  verification with recomputed receipts. A complete image from the other
  sensor under the selected binding yields a physical mismatch when its
  bytes differ. Identical bytes cannot establish association.
- PASS 32 CLI simulations using `python -B scripts/hil.py attended --fake B REQUEST DIRECTORY`
  with all combinations of the two profiles and A/B choices per case,
  and both settings of `identical`. Checked ROM CRCs by polynomial
  division, page sums, payload, prompt scope and redaction. All 64 case
  files matched their receipts. Separate `python -B scripts/hil.py verify-run B REQUEST DIRECTORY RUN_SHA256`
  calls with standard input redirected from the null device reproduced
  all summaries without changing files.
  No target or package retest. Remote CI deferred to promptset end.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_bench_observation.cpp", "sha256": "22e8c72461191becb328d24ffe67152e7d89b5091b6e48f6f2cfefb2d83e363a"}
}
~~~

### Observer failures and bridge references

Phase b, 2026-12-29. Focused checks cover the working changes over
`66c644cf7daf0206ed5356674b57ed0d6e9addc9`, synchronized at 04:05:35.
Request `20261229-035205`
matches its title and ten paths. Wrapper receipt `20261229-040425-native-45332`
passed eight checks including 52 native tests on the preceding helper
edits over `ca9869c` only. See [attended selection](#attended-selection-of-independent-sensors)
for the subsequent receipt. The [ESP provider failure](#fixed-observation-builds)
keeps overall checks at FAIL.

The [fixed host observers](../../tests/test_bench_observation.cpp) now
exercise [eight failures](../../examples/onewire-bench/README.md#rehearse-owner-failures)
through the [attended tests](../../tests/test_bench_attended.py). Only
the harness injects a fault when launching the observer. Each observer
checks the exact cause, grant consumption, addressed transfers and
cleanup before returning a distinct failure code with empty pipes.
On failed final unlock, the driver reports all bytes transferred but
no valid prefix. The fake master retains the lease in quarantine.
The owner cannot confirm return. No automatic recovery or retry.

Reproduced a four-integer Basic reference reaching the approval prompt.
[hil.py](../../scripts/hil.py) now checks the five integers and the
width and alphabet of both Chr5 fields before a hold or decode. It also
checks successful decoder output. A complete differing identity remains
a mismatch. Case 64 remains raw. No change to firmware, receipt schemas
or live permissions. Keep the original runner and builds for older runs.

Rechecked [39](prompt_39.md), [40](prompt_40.md), all 16 [comparison
paths](#source-checks), four MIT notices and the 65-file provider export
at the driver pin. No local tag there. Rechecked the [Basic worksheet](prompt_10.md),
[Template 33 worksheet](prompt_15.md) and its three [decode handoffs](#offline-replay).
Reopened IEEE 1451.4-2004 internally with PyMuPDF 1.27.2.2 at the
[input ledger](../prompts/PROGRESS.md#external-inputs) locators including
5.1.1 and Tables 2, 3, 9 and A.10. Corrections remain unverified.
No new fixture, board, reader or electrical evidence.

Windows, same Release provider build B and [tools](#focused-checks).
Ran the [frame import build and CTest commands](#saved-frame-import)
and all four [helper test commands](#bounded-helper-output), plus

~~~sh
python -B -W error::ResourceWarning tests/test_bench_route.py B/teds_bench_observation.exe B B/teds_bench_62_Ds2431A2Plus.exe B/teds_bench_62_Ds24b33.exe B/teds_bench_64_Ds2431A2Plus.exe B/teds_bench_64_Ds24b33.exe
python -B -W error::ResourceWarning tests/check_basic_vectors.py
~~~

- PASS CTest 18/18, including fixed observers, five link inspections,
  route, provider, region and reader. CLI and helpers 11/11, route 3/3,
  replay 24/24, attended 43/43. No resource warnings.
- PASS both worksheet checks including all 32 Chr5 codes and 414 bridge
  combinations. [Replay tests](../../tests/test_bench_replay.py) cover
  the version sweep, warning flags, malformed inputs and decoder results.
- PASS all eight stops on both profiles for cases 62 and 64 directly
  and through the runner. No frame, failed case file or further action.
  Also ran 32 mixed-profile CLI simulations with a temporary process
  launch hook. Each separate `python -B scripts/hil.py verify-run B REQUEST DIRECTORY RUN_SHA256`
  verified the summary, returned exit 2 for the stopped run and left
  files unchanged. All 16 earlier case 62 receipts survived byte for byte.
  No target or package retest. Remote CI deferred to promptset end.

### Bounded helper output

Phase b, 2026-12-29. Focused checks cover the working changes over
`ca9869c813ff170056ab98ad00b3bc20c4279cf1`, synchronized at 03:39:09. Request
`20261229-032802` matches its title and ten paths. Wrapper receipt
`20261229-033740-native-15824` passed eight checks including 52 native
tests on the preceding fixed-build edits over `d740438f` only. See
[observer failures](#observer-failures-and-bridge-references) for the
subsequent receipt. The [ESP provider
failure](#fixed-observation-builds) still keeps overall checks at FAIL.

[D104](../decisions.md) applies one deadline per trusted helper in
[hil.py](../../scripts/hil.py). The pipe worker reads into 4097 bytes.
The last byte detects overflow even if the child never closes output.
The caller enforces the deadline through exit and reaps a failed child
before joining the worker. See [helper limits](../../examples/onewire-bench/README.md#helper-limits).
The decoder must return the expected keys and a full logical image on
success, even for a physical mismatch. No changes to the builds, inputs,
receipt schemas or authorization. Retain the original runner per receipt.

Rechecked the [source comparisons](#source-checks), sole prerequisite
[39](prompt_39.md), [40](prompt_40.md), [15](prompt_15.md) and its three
[decode handoffs](#offline-replay). The same 16 comparison paths, four
MIT notices, 65 provider files and worksheet digest checked out. No
local release tag at the pin. Reopened IEEE 1451.4-2004 internally
with PyMuPDF 1.27.2.2 at the [frame import locators](#saved-frame-import)
and 8.2.1. Corrections remain unverified. No new board, measurement,
reader, template or independent fixture evidence.

Windows, same Release provider build B and [tools](#focused-checks).
Ran the [frame import build and CTest commands](#saved-frame-import)
and the following tests.

~~~sh
python -B -W error::ResourceWarning tests/test_hil.py
python -B -W error::ResourceWarning tests/test_bench_replay.py B/teds_bench_decode.exe
python -B -W error::ResourceWarning tests/test_bench_attended.py B
python -B -W error::ResourceWarning tests/check_bridge_vectors.py
~~~

- PASS 18/18 CTest including the fixed observers, region and reader
  checks, route and optimized link tests. PASS 414 worksheet combinations,
  limits and invalid cases.
- PASS [CLI and helper tests](../../tests/test_hil.py) 11/11. Checked
  passive dispatch, split output, exact limit, overflow without EOF,
  timeout before and after EOF, interruption and child cleanup.
- PASS [replay](../../tests/test_bench_replay.py) 22/22 and
  [attended](../../tests/test_bench_attended.py) 39/39. Checked excess,
  short and malformed decoder results, nonzero exit, stopped second
  observation or decode, no retries, earlier receipt and summary verification.
  No resource warnings. No target or distribution retest for this
  checkout-only runner change. Remote CI deferred to promptset end.

### Fixed builds for attended simulations

Phase b, 2026-12-29. Focused checks passed on working changes over
`d740438f8b49c390d583cc45081bac0da7a4bdb9`, synchronized at 03:27:59. Wrapper receipt
`20261229-032647-native-44992` passed eight checks including 52 native
tests on the previous sensor edits over `8d7e2346` only. See
[bounded helper output](#bounded-helper-output) for the subsequent receipt.
The [ESP provider
failure](#fixed-observation-builds) keeps overall checks at FAIL.

[D103](../decisions.md) applies the fixed host selections to
[attended simulations](../../examples/onewire-bench/README.md#rehearse-operator-holds).
[CMake](../../CMakeLists.txt) writes a [build record](../../tests/bench_image.cmake)
beside each fixed observer and the decoder in the provider test build.
[hil.py](../../scripts/hil.py) checks the selected cases, profiles, driver
revision, roles and digests before prompting. Request version 2 pins
each selected observer. Summary version 3 retains those pins even when
the run stops early. Each capture names its own observer. Verification
checks the same selections and runs only the decoder. Keep earlier
evidence with its original runner and binaries. This assumes a trusted,
stable build directory and conveys no physical authorization.

Rechecked [39](prompt_39.md), [40](prompt_40.md), [15](prompt_15.md)
and the existing decode handoffs. Matched 65 provider files to the pin
and reopened the 16 comparison paths and four MIT notices from the
[source checks](#source-checks). No release tag at the pin locally.
Rechecked internal IEEE 1451.4-2004 access with PyMuPDF 1.27.2.2 at the
[frame import locators](#saved-frame-import) and 8.2.1. Corrections
remain unverified. No new board, reader or independent fixture evidence.

- PASS the [frame import commands](#saved-frame-import) on the existing
  Release provider build B, including 18/18 CTest, host link checks,
  20/20 replay and 414 worksheet combinations plus limits and negative
  cases. PASS `python -B tests/test_hil.py` 6/6 and
  [attended tests](../../tests/test_bench_attended.py) 38/38.
- PASS the [example recipe](../../examples/onewire-bench/README.md#rehearse-an-ordinary-read)
  in a fresh directory, 15/15. Ran its request generation, simulated
  holds and `verify-run` with verification input redirected to the null
  device. Both selected comparisons matched. Cases 65 and 63 remained
  blocked. All three evidence files stayed byte-identical.
- Exercised all four profile pairings, a skipped case with its observer
  absent, missing and crossed records, changed builds during a hold,
  observation and verification, and tampered summary rows. Rejected
  an earlier request with one observer digest before any hold.
- PASS `doxygen tests/Doxyfile` and the three [distribution commands](#saved-frame-import).
  Verified all 124 members and rejection checks per archive. The
  isolated PlatformIO native client ran. No target retry on the unchanged pin.

### Independent sensors

Phase b, 2026-12-29. Focused checks passed on working changes over
`8d7e23467d5b85a01e96643620fb0fbde36c4e40`, synchronized at 03:15:23. Receipt
`20261229-031357-native-6688` passed eight wrapper checks including
52 native tests on the previous verification edits over `ccd367f5` only.
See [fixed builds for attended simulations](#fixed-builds-for-attended-simulations)
for the subsequent receipt. The [ESP provider
failure](#fixed-observation-builds) keeps the overall checks at FAIL.

Rechecked [39](prompt_39.md), [40](prompt_40.md), the [15](prompt_15.md)
worksheet and decode handoffs and all 65 provider files against the
[pin](#source-checks). No local release tag at the pin. Reopened IEEE
1451.4-2004 internally with PyMuPDF 1.27.2.2 at the [frame import
locators](#saved-frame-import), 4.2.2, 5.1.1, 6.4 and Figures 5–6.
Corrections remain unverified. A repeated Basic identity cannot select
a sensor. The owner supplies a unique or isolated ROM and its binding.
No new fixture, board or independent reader evidence.

The [owner fixture](../../tests/test_bench_observation.cpp) alternates
A, B and A on one simulated route under three separate grants. Each
successful pass checks the exact Match ROM bytes, ordinary read header,
complete transfer and release. Separate fake memory counters confirm
four reads of A and two of B. The synthetic ROMs share 55 leading wire
bits per profile. Independent polynomial division gave CRC bytes
`57` and `db` for DS2431 A2+, `28` and `a4` for DS24B33.
Withheld permission on a known duplicate, changed selection and lost
uniqueness between passes all prevented frame publication. There is
no duplicate discovery or multi-node assembly claim.

Reused the Release provider build B, [flags](#focused-checks) and
[frame import commands](#saved-frame-import). Also ran
`python -B tests/test_hil.py` and the [route tests](../../tests/test_bench_route.py)
directly on Windows.

~~~sh
python -B tests/test_bench_route.py B/teds_bench_observation.exe B B/teds_bench_62_Ds2431A2Plus.exe B/teds_bench_62_Ds24b33.exe B/teds_bench_64_Ds2431A2Plus.exe B/teds_bench_64_Ds24b33.exe -v
~~~

- PASS 18/18 CTest including four fixed configurations and host link
  checks, 3/3 route, 6/6 CLI, 31/31 attended, 20/20 replay and 414
  worksheet combinations plus limits and negative cases.
- Verified separate offline receipts for identical images and different
  images with the same Basic bytes. Case 62 followed precision 0 or 2.
  Case 64 stayed raw. Crossed frames, selections, ROMs, chip and content
  revisions and reader associations produced no receipt. A valid but
  different image under the expected binding recorded a physical mismatch
  without a handoff. A bad checksum on B's last page left only A's first frame.
- PASS the three frame import distribution commands. All 124 members
  passed in each host, PlatformIO and ESP-IDF component archive, including
  rejection checks. The isolated PlatformIO native client ran. No target
  retry on the unchanged driver.

### Rehearsal verification

Phase b, 2026-12-29. Focused checks passed on the working changes over
`ccd367f531daf981ba9bff4fc6caa8d6832845c4`, synchronized at 03:05:05. Wrapper receipt
`20261229-030328-native-50544` passed eight checks including 52 native
tests on the previous frame import edits over `42c0275d` only. See
[independent sensors](#independent-sensors) for the next receipt. The [ESP provider
failure](#fixed-observation-builds) remains open.

[D102](../decisions.md) binds a version 2 simulation summary and its
case files to a fresh run ID. [verify-run](../../examples/onewire-bench/README.md#verify-a-rehearsal)
in [hil.py](../../scripts/hil.py) checks the original bounded request,
separate summary digest, runner, fake observer and decoder. It rebuilds
the expected context and compares every recorded frame with the selected
memory and reader reference. It checks case order, stop conditions, exact
file set, results and handoffs. Only the decoder runs during verification.
Earlier summaries require their original runner and individual receipts.
Consistent refusal, interruption or comparison failure retains its exit
code. Check the original console output for summary publication errors.
The verification cannot establish approval, physical observation or
reader independence.

Rechecked [39](prompt_39.md), the [40](prompt_40.md) ordinary read path
and [15](prompt_15.md) worksheet and decode handoffs below. No change
to these inputs. Verified all 65 provider export files against the pin,
its profiles, read interface and unchanged failing expression. No local
release tag at the pin. Reopened IEEE 1451.4-2004 internally with
PyMuPDF 1.27.2.2 at the [frame import locators](#saved-frame-import).
Corrections remain unverified. No new board or fixture input.

Reused the provider-enabled Release build B, [flags](#focused-checks)
and [frame import commands](#saved-frame-import) plus
`python -B tests/test_hil.py`.

- PASS 18/18 CTest including the provider, ordinary region, four fixed
  host configurations, route and link checks. PASS 6/6 CLI, 20/20 replay,
  31/31 [attended and verification tests](../../tests/test_bench_attended.py)
  and 414 independent worksheet combinations plus limits and invalid cases.
  Ran the documented two-case simulation and verified it with standard
  input redirected to the null device.
  Both comparisons matched, 65 and 63 stayed blocked and all three
  evidence files remained byte-identical.
- Rejected mixed runs even with the same request, forged verdicts with
  recomputed receipts, changed selections, references and simulated bytes,
  changed builds, invalid stop sequences, misplaced or missing files and
  changes during decoding. Invalid verification returned no case details.
  Confirmed skipped cases, negative comparisons and stopped runs separately.
- PASS the same three distribution commands as frame import. All 124
  members and rejection checks passed for the host, PlatformIO and
  ESP-IDF component archives. The isolated PlatformIO native client ran.
  No new target attempt on the unchanged driver.

### Saved frame import

Phase b, 2026-12-29. Focused checks passed on the working changes over
`42c0275d1c65950ea0918f661553076024f38793`, synchronized at 02:51:15. Receipt
`20261229-025019-native-3064` passed eight wrapper checks including
52 native tests on the previous changes over `c4ec789e` only. See
[rehearsal verification](#rehearsal-verification) for the next receipt. The [ESP provider
failure](#fixed-observation-builds) still keeps the overall checks at FAIL.

[D101](../decisions.md) adds [import-frame](../../examples/onewire-bench/README.md#import-a-saved-frame)
to [hil.py](../../scripts/hil.py). Supply the caller context and original
frame on standard input. The private case file retains both lines exactly.
Verification repeats the comparison with the same runner and native
decoder. The fake observer also supplies its original frame and checks
the selected fake memory. No generated pass status replaces the frame.
An invalid mapping cannot produce a successful frame. Diagnostic
replay can still report a bad page. Action, trace and acquisition image
references alone establish no permission, association or reader independence.

Rechecked [39](prompt_39.md), [40](prompt_40.md), the [15](prompt_15.md)
decode handoffs below, and the 16 comparison paths and licenses. No
change to the [source checks](#source-checks) or template worksheet.
All 65 provider export files matched the pinned blobs. Rechecked the
driver profile and read interfaces. No tag at the pin locally. The same
failing expression is present in the local upstream ref at `5441421f`.
No new target attempt. Reopened IEEE 1451.4-2004 with PyMuPDF 1.27.2.2
for 5.1.2, 6.2.2, 6.3.1, 8.1.2.1–2, 8.3–8.5, Figures 10 and 14,
Tables 17–20 and A.10. Corrections remain unverified.

Reused the provider-enabled Release build B and [flags](#focused-checks).

~~~sh
cmake --build B --parallel 5 --target teds_bench_checks teds_onewire_read teds_region_tests
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(hil|onewire_read|region|onewire_provider|bench_.*)$'
python -B tests/test_bench_replay.py B/teds_bench_decode.exe
python -B tests/test_bench_attended.py B
python -B tests/check_bridge_vectors.py
~~~

- PASS 18/18 CTest including passive planning, provider, reader, region,
  observation and host link checks. [Route tests](../../tests/test_bench_route.py)
  imported frames from all four fixed host builds. No board or target
  evidence. The documented synthetic import and verification preserved
  3772 bytes and matched the precision-1 reference.
- PASS [replay](../../tests/test_bench_replay.py) 20/20 and
  [attended](../../tests/test_bench_attended.py) 21/21. Checked 4096-byte
  frames and 32768-byte inputs, overflows, truncation, duplicate keys,
  changed bindings, wrong cases, missing confirmation, unequal reads,
  final checksum and logical data errors, reference differences, receipt
  tampering, changed builds and interrupted publication. The independent
  worksheet passed 414 combinations, limits and negative cases.
- PASS `python -B tests/test_distribution.py` with `--host H`, no
  arguments for managed PlatformIO and `--component D` in ESP-IDF 6.1.1
  Python. All three archives passed 124-member checks and rejection
  tests. The isolated PlatformIO native client passed. Initial attempts
  hit a read-only platform lock and missing clangd on activation. Used
  writable platform, package and cache directories and the matching
  clangd runtime on PATH. No target build claim.

### Fixed observation builds

Phase b, 2026-12-29. **Host tests passed. ESP builds failed in the
provider.** These results cover working changes over
`c4ec789e2faac4011ce5282bb871154180fe444f`.
The previous operator hold checkpoint synchronized at 02:35:34.
Wrapper receipt `20261229-023441-native-53476` passed eight checks
including 52 native tests on the previous changes over `6fc618de` only.
See [saved frame import](#saved-frame-import) for the subsequent receipt.

Rechecked the [39](prompt_39.md) contract, unchanged adapter and core,
the exact reader and owner interfaces, the provider export against the
pin and its read capabilities. No local tag at the pin. The same
failing expression is still present in local comparison `2ca18b4`.
No pin change. Confirmed internal IEEE 1451.4-2004 access with PyMuPDF
1.27.2.2 at 5.1.2, 6.2.2, 6.3.1, 8.1.2.1–2, 8.3–8.5, Figures 10
and 14 and Tables 17–20. Corrections remain unverified. No board
schematic, qualified switching or analog recorder binding was verified
from available project inputs or the Drive metadata search.

[D100](../decisions.md) fixes case 62 or 64 and the exact chip at
build time. The [IDF component](../../examples/onewire-bench/CMakeLists.txt)
selects the adapter and observer. No application register, maintenance
or multi-node fallback. The [capture protocol](../../examples/onewire-bench/README.md#capture-protocol)
uses a caller-owned 4096-byte frame. A stale length is cleared on entry.
The owner confirms analog coverage or safe return before formatting.
Mapping and the final binding, cancellation and time checks gate publication.
The output can contain private bytes even if the published length is zero.

Used the [read-only recipe](../../examples/onewire-bench/README.md#rehearse-an-ordinary-read)
with the same Release provider build, tools and flags as [replay](#offline-replay).

~~~sh
cmake --build B --parallel 5 --target teds_bench_checks teds_onewire_read teds_region_tests
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(hil|onewire_read|region|onewire_provider|bench_.*)$'
python -B tests/check_bridge_vectors.py
doxygen tests/Doxyfile
~~~

- PASS 18/18 CTest including 15/15 in the example selection.
  [Selection tests](../../tests/bench_selection.cmake) checked eight
  invalid choices. Four fixed host builds and the simulator passed
  [owner scenarios](../../tests/test_bench_observation.cpp) and optimized
  symbol checks. [Route tests](../../tests/test_bench_route.py) compared
  both reads, logical bytes and confirmation for all four configurations
  and rejected the other 12 combinations. No template changes. The
  worksheet passed 414 combinations, limits and negative cases.
- PASS Doxygen. PASS [distribution tests](../../tests/test_distribution.py)
  with proposed files included in the disposable snapshot inventory.
  Reproduce with `--host H`, no arguments for managed PlatformIO and
  `--component D` in IDF Python. All three archives passed path, byte and
  rejection checks for 124 members. The isolated PlatformIO native
  client passed. Component manager 3.1.3 packed the IDF component.
- FAIL [passive probe](../../tests/bench_idf/main/probe.cpp) using the
  [documented command](../../examples/onewire-bench/README.md#passive-esp-idf-probe)
  with ESP-IDF 6.1.1, GCC 15.2.0 and the matching clangd runtime on PATH.
  Tested cases 62 and 64 on ESP32-S3 with DS2431 A2+ and ESP32-P4 with
  original DS24B33, from the checkout and again from the unpacked IDF
  component. All eight builds compiled Observation.cpp and probe.cpp.
  Checked objects and compile databases for exact selectors and absence
  of the host decoder and fake bus. Each failed at
  [Transport.cpp:566](https://github.com/janhavelka/OneWireEEPROM/blob/3085b322077fffb498471c98f0ff61a98af99f34/src/Transport.cpp#L566)
  because `std::max` cannot deduce a single type for unsigned int and
  uint32_t here. No target ELF, link inspection or board result.

### Operator holds

Phase b, 2026-12-29. These checks cover working changes over
`6fc618debd4546b79b579e7a16825550fa274644`. The previous replay checkpoint reached main
at 02:23:12. Wrapper receipt `20261229-022202-native-69608` passed eight
checks including 52 native tests on the replay changes over `c5cd7de9`
only.

[D099](../decisions.md) connects [the CLI](../../scripts/hil.py) to the
test observer and replay under [attended --fake](../../examples/onewire-bench/README.md#rehearse-operator-holds).
Each selected case gets one fresh challenge for one observation. The
120-second limit is a rehearsal choice checked before dispatch. Standard
input can be scripted. No response authenticates a person or authorizes
device access. A single run creates individual private case files and
a redacted `run.json`. Verify its digest separately and replay the
case receipts. No retries or reuse of the output directory.

Rechecked [39](prompt_39.md), the ordinary Reader binding, targeted
transfer checks, observation owner and selected profiles in the pinned
driver source. No adapter or core changes since replay. No local tag
points at that pin. Reopened IEEE 1451.4-2004 internally with PyMuPDF
1.27.2.2 for 5.1.2, 6.2.2, 6.3.1, 8.1.2.1–2, 8.3–8.5, Figures 10 and 14
and Tables 17–20. Retain the distinct Class 1 switching and Class 2
analog holds. Corrections remain unverified. No new board, measurement,
independent reader, release tag or template evidence.

Reused the provider-enabled Release build and flags from [replay](#offline-replay).

~~~sh
cmake --build B --parallel 5 --target teds_bench_decode teds_bench_observation teds_onewire_read teds_region_tests
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(hil|onewire_read|region|bench_observation|onewire_provider|bench_link|bench_replay|bench_route|bench_attended)$'
python -B tests/test_bench_attended.py B -v
python -B tests/test_bench_replay.py B/teds_bench_decode.exe
python -B tests/check_bridge_vectors.py
~~~

- PASS 9/9 CTest including 6/6 in the updated example selection, replay
  13/13 and the worksheet's 414 combinations, limits and negative cases.
- PASS [attended tests](../../tests/test_bench_attended.py) 20/20.
  Covered changed fixture, build mismatch, absent instruments, swapped
  association, stale and expired approval, cancellation, corrupt data,
  failed comparison, interrupted publication and missing or altered files.
  The documented example produced two verified receipts and a matching
  summary digest. It exercised 62 on simulated DS2431 A2+ and 64 on
  simulated original DS24B33. Cases 65 and 63 remained blocked.

### Offline replay

Phase b, 2026-12-29. Focused results cover working changes over
`c5cd7de9a50022ebd9e2575159bee8c0a9220036`, synchronized on main
at 02:07:54. Wrapper receipt
`20261229-020654-native-67900` passed eight checks including 51 native
tests on the previous changes over `2f3709d2` only.

[D098](../decisions.md) adds [compare and verify](../../examples/onewire-bench/README.md#compare-a-replay)
to the offline CLI. Both require the fixture, two complete released reads,
the final binding and confirmation, and a separately attributed reference.
The [native helper](../../examples/onewire-bench/Decode.cpp) calls the core
page mapper and, only for 62, the Template 33 decoder. Compare the entire
ordinary image including trailing bytes, all logical bytes and every
selected bridge field. Class 1 keeps the content opaque. Preserve negative
comparisons and original private bytes in a create-once file. Verify
against a separate digest and repeat the computation with the same build.
Reader independence, attribution, image provenance and physical association
cannot be established by this import. No result admits a live action.

Rechecked the pinned driver profiles and read support, the ordinary
adapter and the stage 40 target failure. Reopened IEEE 1451.4-2004
internally with PyMuPDF 1.27.2.2 for 5.1.1–2, 6.2.2, 6.3.1, 6.5, 7.4.5
and 8.1.2.1–2. Checked Table A.10 (pp. 153–154) and A.5 (pp. 215–223)
for the bridge fields and scales. Corrections remain unverified. Compared
the codec, worksheet and checker with [15](prompt_15.md) at the producer
revision below. The files and worksheet digest match. Only these decode
branches are exercised. No new independent fixture or reader evidence.

~~~template-handoffs
[
  {"template":33,"branch":"precision-0","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-1","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template":33,"branch":"precision-2","direction":"decode","producer":15,"revision":"f019370f63e6f15aa50d5c725ae58e992cfd3c76","fixture":"tests/fixtures/bridge-33-v1.json","sha256":"974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"}
]
~~~

Configured a fresh B using the [recipe](../../examples/onewire-bench/README.md#rehearse-an-ordinary-read),
the same verified provider export, tools and additional C++ flags under
[focused checks](#focused-checks).

~~~sh
cmake --build B --parallel 5 --target teds_bench_decode teds_bench_observation teds_onewire_read teds_region_tests
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(hil|onewire_read|region|bench_observation|onewire_provider|bench_link|bench_replay|bench_route)$'
python -B tests/check_bridge_vectors.py
python -B tests/test_bench_replay.py B/teds_bench_decode.exe -v
~~~

- PASS 8/8 CTest including the five example checks and optimized link
  inspection. The [route test](../../tests/test_bench_route.py) feeds a
  synthetic image through the pinned driver and fake bus into comparison
  and checks the receipt for cases 62 and 64 on both supported profiles.
  Short, oversized and corrupt inputs yield no successful driver frame.
- PASS 414 worksheet combinations plus boundary and invalid cases.
  [Replay tests](../../tests/test_bench_replay.py) passed 13/13, including
  18 bridge layouts, 46 measurand selections, repeated and swapped
  identities, cancellation, stale bindings, page and field differences,
  redaction, tampering, duplicate publication and interrupted writes.
- PASS synthetic CLI compare and verify using byte streams. Both package
  manifests passed `validate_exports` with 122 proposed paths each.

### Source checks

Initial phase b checkpoint, 2026-12-29. These source and focused checks
cover the offline plan, declarations and ordinary capture rehearsal over
`2f3709d2945439cb6f2db5bb93d3ebf191a3b775`.

[39](prompt_39.md) at `d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972`
is the sole prerequisite. Compared Region.cpp, Region.h, RegionOwner.h
and test_region.cpp. Only namespace documentation changed in those
files. The region test digest still matches. No alternative or template
selection required. The [ordinary reader](prompt_40.md) and its test
match `ea347de`. The stage 40 regression still uses the [stage 15](prompt_15.md)
precision-1 Template 33 decode at `f019370f63e6f15aa50d5c725ae58e992cfd3c76`.
The worksheet and generator match. `python -B tests/check_bridge_vectors.py`
passed all 414 combinations, limits and negative cases. The initial
rehearsal produced no bench decode handoff.

Reopened IEEE 1451.4-2004 internally with PyMuPDF 1.27.2.2. Checked
5.1.2, 6.2.2 and 6.3.1 for whole ordinary memory and register separation.
Checked 8.1.2.1–2, 8.2–8.5, Figures 10–14 and Tables 17–20.
Class 1 requires sequential operation and owner-controlled polarity
switching. Class 2 keeps the analog path available during separate-line
traffic. Both need their own electrical measurements. The
[IEEE listing](https://standards.ieee.org/ieee/1451.4/2168/) identifies
the base edition. Applicable corrections remain unverified. No redistribution.

Reopened all 16 [comparison paths](../prompts/SOURCE_MAP.md) and four
MIT notices by read-only Git. AT21CS11 and TMP1x2 comparison paths match
local upstream refs `2cdf531c` and `9cd8afe8`. All four TMP11x paths
differ at `892a93e6`, as do all three OneWireEEPROM documents at
`5441421f`. Excluded these revisions from driver selection.

Matched 65 exported files to Git blobs at the [driver pin](https://github.com/janhavelka/OneWireEEPROM/tree/3085b322077fffb498471c98f0ff61a98af99f34).
The MIT license permits reuse with notices. No driver files shipped.
Checked Profile.h, Memory.h, Driver.h, src/Profile.cpp, Memory.cpp,
Transport.cpp, the fake bus and both chip read suites. Only DS2431 A2+
and original DS24B33 enter this rehearsal. Read Memory on the latter
can invalidate scratchpad staging. No matching release tag verified.
The [ESP failure](prompt_40.md#target-builds) remains at Transport.cpp:566.
No target retest on this unchanged pin.

### Focused checks

Used Python 3.12.10, CMake 4.0.1, Ninja and MinGW GCC 15.1.0.
Reproduce with the [example recipe](../../examples/onewire-bench/README.md)
and an absolute provider export P. The original recipe passed 3/3 in a fresh
directory. Its JSON example passed preflight without admission. For
the broader check add the following flags to the configure command.

~~~sh
-DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
~~~

~~~sh
cmake --build B --parallel 5 --target teds_bench_observation teds_onewire_read teds_region_tests
ctest --test-dir B --output-on-failure --no-tests=error -R '^teds_(hil|onewire_read|region|bench_observation|onewire_provider|bench_link)$'
python -B tests/test_hil.py
~~~

- PASS 6/6 CTest, plus 8/8 on rerunning the [provider checks](prompt_67.md#driver-read-input)
  from the existing verified export build. The integrated rehearsal used
  a fresh build of the actual driver through `TEDS::onewire`.
- R011, R013–15. [CLI tests](../../tests/test_hil.py) passed 6/6.
  [hil.py](../../scripts/hil.py) lists the four cases and separates
  prerequisites from reports. An audit hook guards plan and blocked
  dispatch against opens, enumeration, process creation and networking.
  Checked startup by inspection. Cases 62 and 64 validate bounded
  declarations, selectors, references, ROM consistency and extent.
  Invalid or truncated inputs, grant fields and unsupported variants fail.
  Summaries omit private identifiers. No synthetic result grants access.
- R004, R007, R011, R013, R022. [Observation](../../examples/onewire-bench/Observation.cpp)
  implements D097. [Fake owners](../../tests/test_bench_observation.cpp)
  run both setups at 128 and 512 bytes with synthetic windows and clocks.
  Each exercises 17 invalid requests and 16 scenarios. Checked one-use
  permission, stale owner, cancellation, disconnect with another responder,
  same-ROM replacement, unequal reads, bad last page, setup interruption,
  release, return confirmation and final generation checks. Two independent
  reads retain complete corrupt bytes for diagnosis and withhold payload.
  Literal page sums include nonzero trailing data. Bus traces admitted
  search, selection and read traffic only.
- [Link inspection](../../tests/check_bench_link.py) found the observation
  entry and no named mutation functions in the optimized host text.
  The same check rejected the existing stage 40
  reader test with Driver::write. A first direct `-flto` build failed
  because the archiver lacked the LTO plugin. CMake interprocedural
  optimization selected the matching archive tools. This check excludes
  zero-valued absolute names and cannot qualify another link or a board.
- PASS `validate_exports` on tracked and proposed files, 121 paths per
  manifest. `git diff --check` and `python scripts/check_promptset.py --next`
  passed. The checker selected 78 again.

## Review

Reread [78](../prompts/78_bench-runner.md) against the integrated changes.
Two independent read-only reviews covered the CLI and capture path in
parallel. Confirmed missing case 63 edit, snapshot and pre-mutation
restoration holds. Added the report dependencies and checked immediate
prerequisites against the sequence. Reproduced premature live grant
checking on unpowered Class 1 and mode entry with insufficient read
budget. Moved passive planning and both stream reservations before
permission. Check live authority after owner entry and retain its cause.

Fresh parallel reviews confirmed the repairs and identified a remaining
fake initialization deadline gap. Reproduced traffic with one microsecond
left. Guarded initialization by the search estimate and retested zero
traffic, mandatory cleanup and withheld results. A fresh independent
inspection confirmed the guard. All focused results above include the
repairs. Full phase c review remains pending.

Two parallel read-only reviews of the replay and decoder found lost
integer-form negative zero, a match on two incomplete field sets and
loss of the receipt when temporary cleanup failed after publication.
Reproduced all three. Preserve signed zero, require both field sets in
full and return the receipt with exit 5 on that cleanup failure. Added
regressions. Two fresh parallel reviews checked the repairs and the
fake-bus route with no outstanding findings in this slice.

Two independent parallel reviews of operator holds and evidence over
`6fc618de` found missing receipt checks on refusal and lost receipts on
interrupted publication. Reproduced both and a changed request during
decode. Recheck inputs before publication and earlier files on every
orderly exit. Fresh parallel checks found interruption during that final
inspection and a false receipt on identical conflicting bytes. Reproduced
both. Check file identity before temporary cleanup on interrupted link,
withhold unconfirmed handoffs and retain prior digests on a failed final
check. Added regressions and reran all nine focused checks. Two further
fresh parallel reviews confirmed the repairs and documented example.
Full stage review and acceptance remain open.

Reread [78](../prompts/78_bench-runner.md) against the fixed builds over
`c4ec789e`. Two independent parallel reviews checked frame publication
and owner failures, and target selection, packaging and link boundaries.
No blocking host findings. Confirmed that the failed provider build
precludes target link evidence. No prior board evidence to invalidate.

Reread [78](../prompts/78_bench-runner.md) against the import changes
over `42c0275d`. Parallel independent reviews checked frame validation
and evidence publication. Reproduced an uncaught interrupt after linking
a case. Return the confirmed receipt on exit 2 and withhold it before
linking or on an identical conflicting file. Two fresh parallel reviews
confirmed the fix and found missing cleanup status after an interrupted
link and loss of the confirmed summary digest. Reproduced both and
retained the cleanup flag and summary receipt. Added regressions and
reran the checks above. A fresh independent review confirmed the repairs.
Reproduced and documented that an additional cleanup failure before
publication can leave private temporary bytes without a flag or receipt.
Full phase c review and phase d acceptance are outstanding.

Reread [78](../prompts/78_bench-runner.md) against the changes over
`ccd367f5`. Parallel independent reviews covered request and frame
provenance, consumer behavior and run history. Reproduced rejection of
interrupts between marking a refusal or expiry and leaving the loop.
Also reproduced acceptance of a reported input failure before any hold
or observation. The verifier now accepts those interruptions, requires
a preceding attempt for other failures and withholds case results on
impossible outcomes. Traced both interruptions again and retested the invalid
history. Isolated the changed request tests to one case. A fresh reviewer
confirmed the repairs with either case selected first. No earlier physical
or interoperability evidence affected. Full c review and d acceptance remain open.

Two independent parallel reviews of the changes over `8d7e2346` checked
ROM selection, grants, release, frame import and saved records. Confirmed
the missing stream error check in the refactored writer and assertions
that passed on absent summary keys. Restored the check after flushing.
Require both flags to be exactly false in each saved record. Added closed
pipe and individual identifier swaps to the regressions. All four Windows
builds failed as expected on a closed output pipe. The distinct buffered
stream error was identified by inspection. A fresh reviewer confirmed
the repairs and tested removal of each flag. POSIX pipe behavior was
reviewed only. No previous physical or reader results affected.
Full c review and d acceptance remain open.

Two independent parallel reviews over `d740438f` covered CMake selection,
build records, package boundaries, holds and receipt verification.
Both ran the 38 attended tests. Reproduced all 20 substitutions among
the five fixed build outputs with matching records and recalculated
request digests. Each failed before any hold, process or output. Confirmed
that removing a build record alone does not force a Ninja relink.
Documented recovery and repeated all three package checks. No outstanding
review findings for this change. Windows execution only. No earlier
physical evidence affected. Full c review and d acceptance remain open.

Two independent parallel reviews over `ca9869c` checked process control
and evidence. Reproduced an interrupt during timeout cleanup that left
the worker waiting for the child, and a short logical image published
as a mismatch. Finish interrupted termination before joining the worker.
Validate response shape and extent before a negative verdict. Added
regressions and reran the [focused checks](#bounded-helper-output).
Two fresh parallel reviewers confirmed the repairs. Also interrupted
the first kill or cleanup wait during a 1 MiB write, a stall at 4096
bytes and a stall after EOF. In all six Windows probes one child was
reaped, both pipes closed and the worker retired. Overflow consumed
4097 bytes. POSIX reviewed by inspection only. No physical results
affected. Full phase c review and d acceptance remain open.

Two parallel independent reviews over `66c644c` checked the first seven
stops, rejected invocations and attended receipt handling, including
skipped case 62. No findings. After adding failed unlock, a fresh review
checked all eight stops across four fixed builds and three payloads,
invalid lengths, crossed selections and success controls. A separate
fresh review checked the incomplete identity repair against the worksheets
and IEEE locators, replay and pre-hold rejection. All 96 initials probes
across the three precisions passed, as did raw checks on both memory
sizes. No outstanding findings. No prior physical results affected.
Windows execution only.
Full c review and d acceptance remain open.

Two parallel independent reviews over `618e7815` checked native targeting,
grants, cleanup and evidence. No findings. The native review exercised
96 single and alternating observations, 40 corrupt pages and 140 fault,
option and length cases. The runner review checked 16 combinations and
192 rejected mixed bindings. Separately reproduced a reader label equal
to the owner or board passing preflight on both cases. Moved the existing
replay restriction into shared fixture validation. Added [CLI](../../tests/test_hil.py)
and pre-hold regressions. A fresh reviewer verified 16 alias cases across
the input paths, passive preflight and four documented request variants.
Reran the [focused suite](#attended-selection-of-independent-sensors).
No earlier physical evidence affected. Full c review and d acceptance remain open.

## Next action

Resume b offline when the missing inputs change. The failing
`Transport.cpp:566` expression remains at the reviewed pin. OneWireEEPROM
`e7cdbd79` specifies the type explicitly but remains unqualified.
After [40](prompt_40.md) verifies a compatible revision, rebuild the
fixed configurations from source and packages, check target links for
mutation paths and integrate the reviewed board and line owners. No
qualified firmware, production authorization or live access.

For case 65, [37](prompt_37.md) supplies the offline mapper and
[independent worksheet](inputs/node-list-v1.md). The [stage 67 audit](prompt_67.md#node-and-port-review-phase-b)
corrected the plan and preflight diagnostic. Case 65 still needs 68
and driver-multi at the same reviewed driver revision.
Then implement ordered region capture and generation checks through
the adapter. Rehearse missing, reordered and replaced nodes without
falling back to a shorter record. Independent sensors cannot supply
this evidence. Registers require 36, 72 and driver-register.
Keep 63 disabled through 79. Require the tagged driver, actual board
inputs, named reader, measurements, freeze and subset review separately.
The wrapper owns Git writes, synchronization and acceptance. Remote CI is
deferred to promptset end. Stage 67 and release gates remain open.
