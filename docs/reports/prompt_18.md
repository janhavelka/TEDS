# Prompt 18 — Audit the first three sensor codecs

| Field | Value |
| --- | --- |
| Stage | 18 |
| Status | COMPLETE |
| Revision | f019370f63e6f15aa50d5c725ae58e992cfd3c76 |
| Outputs | `audit-first-sensors` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Independent retest at f019370f, 2026-12-26

**PASS for all 50 handoffs.** Parallel reviews covered the base texts,
fixture provenance, descriptor paths, failure behavior and metadata.
Rechecked Tables A.7, A.8 and A.10 and the A.5 listings against the
2010 reprint. All 276 physical endpoint unit declarations agreed with
the three independent worksheets. Recalculated the lengths of 47
ordinary rows from their choices and joined rows 5, 2 and 23 without
the descriptor walker. The 683-bit image matched byte for byte.

All 2,162 ordinary cases and 12,958 shorter extents per direction
passed after the [shared scalar correction](prompt_14.md#evidence).
The [single caller](../../tests/test_sensor_audit.cpp) compares diagnostic
indices as well as status and bit offset. Cutting at 301 or 477 retains
one or two complete sensors with the opaque tail at 291 or 467.
At 680 and 682 inspection keeps all three, with the opaque tail starting
at the missing closing field. Complete decode preserves the entire output.
A separate sweep checked 2,547 cut and slot-capacity cases across
lengths 0 through 683 and all 16 ordered catalogue selections, including
the empty table. All 414 bridge traces and both symbol maps matched
the expected selections.

Repeated the [host and distribution checks](#distribution-and-build-checks)
on Windows with the toolchains below. GCC and LLVM-MinGW Release passed
30/30 each on x86-64, LLVM-MinGW i686 passed 30/30 and Clang ASan and
UBSan passed 26/26. Repeated the non-consumer tests after correcting
the [x87 current-loop expectation](prompt_16.md#evidence). All three
sensor suites also passed with GCC `-O2 -mfpmath=387` and the extended
wrapper from [14](prompt_14.md#evidence). The host, PlatformIO and
ESP-IDF archives each matched 71 members. The installed examples and
isolated native client ran. The first Arduino S3 build found an older
framework in a shared package directory. Using the managed PlatformIO
6.1.19 core with its own packages resolved Arduino
3.3.11 and platform 55.3.311. Arduino S3 and the unpacked IDF S2, S3,
P4 and S31 clients linked. All five raw links omitted the three sensor
definitions. RV32 simulation covered the raw caller, three examples
up to printing, 192 chains and 576 omissions. Xtensa S3
relocatable links were inspected. No physical or editor test ran.
Earlier results and sizes retain their original revisions.

### Retest at 56e40fd, 2026-12-26

[Stage 67](prompt_67.md) rechecked all 50 handoffs at the corrected
revision. The three producer suites, two-catalogue comparison and
chain test passed. The bridge suite includes code 3962 at bit 146
with the correct binary64 value on x87. The fixtures and branch
groups are unchanged.

### Original audit at e12aa030

**Local verdict, 2026-12-26.** Accept both directions for the 25 reviewed
IEEE 1451.4-2004 branch groups in [15](prompt_15.md), [16](prompt_16.md)
and [17](prompt_17.md). The common record path and the three single-sensor
APIs agreed with the independent inputs. No production fix was needed.
The audit corrected two verification gaps in the catalogue checks.
The library still has 16 planned IDs. Editor and physical evidence remain open.

Started on synchronized main at `3350114bb8384fc89bd1763a8d96d7d6409be9b6`.
All three reports then pinned `bf27959dcf7815589e050356e389cd89ff69f1a0`.
Compared that tree with the starting tree and checked the producer
paths, fixture hashes and [claims](../../data/evidence.json). Only
evidence changed between these two revisions. The original audit tested `e12aa030`.

### Independent reconstruction

Reviewed the authorized IEEE 1451.4-2004 base dated 14 December 2004,
6.5, 7.2–7.4, Table 6, 7.4.5, Tables A.7 (147–148), A.8 (149–150),
A.10 (153–154), A.22 (170) and A.5 (191–207 and 215–223).
Independent source review also compared these 33 pages with the
ISO/IEC/IEEE 21451-4:2010 reprint, allowing for running text, whitespace
and the ohm glyph. No difference affecting these branches was found.
Use only the IEEE tag here. No correction set was confirmed. Private
texts stay outside the checkout. The four worksheets are original MIT
test data calculated from the definitions. None is an editor export or
a device capture. The A.2 example and public tutorials supply no expected bytes.

[The independent packer](../../tests/check_sensor_audit.py) adds each
code multiplied by 2 raised to its starting bit offset. It reads no C++
definitions or generated tables. Independently checked the producer bytes
in the reverse direction, taking low bits first in each octet. For each
of 47 ordinary rows substitute all 46 physical choices at bits 74–79.
All three worksheets agree on the unit for each code. Both binary32 physical
endpoints at body offsets 6 and 38 use that choice, giving 276 matching
unit declarations across three listings. For code 28 the properties and A.22
give kg/m³ despite the caption. Codes 46–63 have no defined branch.

Let w denote the stored bits **per electrical endpoint**. Let p be 1
for external excitation, 0 otherwise. For one sensor the body starts at 74 after Basic,
selector 0 and the eight-bit ID. Its last bit is followed by selector 3
and extension 1. Add 8 to the body for the Annex A size, or 77 for a
single complete record. Assignments consume zero bits.

| ID | Ordinary combinations | Body bits | Bits through closure |
| --- | --- | --- | --- |
| 33 | 3 precisions × 3 bridge types × 46 = 414 | 179 + 2w | 278, 294, 320 |
| 31 | 2 spans × 3 supplies × 46 = 276 | 150 + 2w + 16p | 227, 243, 291, 307 |
| 30 | 4 spans × 2 couplings × 4 supplies × 46 = 1,472 | 146 + 2w + 35p | 223, 258, 245, 280, 287, 322 |

All precision controls start at body bit 70. After the endpoints let
b = 72 + 2w for 33 and 30, or 71 + 2w for 31. Offsets below are relative
to the body. See [D081–D083](../decisions.md) for the interpretations.

- [33](../../src/Bridge33.h) uses 11, 19 or 32 bits. In V/V the first
  two formulas are −1 + 0.001k and −0.00655 + 0.000000025k. The third is
  Single. The bridge type at b takes two bits. Quarter, half and full
  have ordinary encodings. Type 3 remains an unknown code on read.
  Element impedance at b+2 uses 18 bits from 1 Ω in steps of 0.1 Ω.
  Response starts at b+20 and three excitation magnitudes at b+26.
  The date starts at b+53.
- [31](../../src/CurrentLoop31.h) assigns 4 and 20 mA or stores two
  32-bit Singles in A. Response starts at b, power at b+6. Loop power
  uses two nine-bit compliance values. External power uses three
  magnitudes, one type bit and six bits of current in A. The date starts
  at b+25 or b+41. A.8 gives DC and bipolar DC. The extra AC label in
  A.5 has no third one-bit representation and stays excluded.
- [30](../../src/Voltage30.h) assigns 0 to 10 or −10 to 10 V, stores
  11-bit −20.48 + 0.02k V, or stores Single V. Code 2046 reaches
  20.44 V. The output coupling at b is independent of power. Impedance
  at b+1 takes 12 bits, response starts at b+13 and power at b+19.
  External power adds 27 magnitude bits, two type bits (DC, bipolar
  DC or AC RMS) and six bits for current in A. Keep type 3 as an
  unknown code on read. The date starts at b+20+35p.

Supply magnitudes are nominal, minimum and maximum, in tenths of a
volt starting at 0.1 V. Recalculating the geometric upper endpoints
from decimal coefficients gives 1.003412⁴⁰⁹⁴ ≈ 1,138,191.8 Ω,
10⁻⁶ × 1.292⁶² ≈ 7.91181 s and 10⁻⁶ × 1.258925411796⁶² ≈ 1.58489 A.
Keep the all-ones exclusions, raw codes and the binary64 policy in
[the baseline](../format-baseline.md). The common final 54 bits are
16 for date, 15 for initials, 12 for period in days and 11 for location.
ID fields and assignments are read-only. Stored CAL and USR metadata
do not authorize calibration or device writes.

### Retained cross-checks

[One compiled client](../../tests/test_sensor_audit.cpp) uses the same
RAM bytes, bit layout, edition, runtime and limits. Only [the supplied
catalogue](../../tests/sensor_selection.cpp) changes at link time.
For each accepted body compare the field offsets, widths, raw codes
and unit IDs with the worksheet. Measure and write that body again at
bit zero, compare every bit to its record slice and reproduce the full
wire image. The producer suites also test fresh values. The linked
clients give identical traces for the 414 bridge cases, including
access, role, tag and real values. The full link accepts all 2,162
ordinary cases. GNU and LLVM symbol lists and link maps contain only
Bridge33 of the three in the small executable, all three in the other.

The [combined fixture](../../tests/fixtures/first-sensors-v1.json)
has LF SHA-256 `77fda9b86ce9d6f33c468ab7135797f651391809a750463d347adb57903164eb`.
Use zero-based rows 5, 2 and 23 from the three ordinary worksheets.
Independently join the bits after removing repeated Basic and intermediate
closures. Compare the resulting 86 octets with direct integer placement.

| Section | Selector | Body | Next selector |
| --- | ---: | ---: | ---: |
| 33 fine, full bridge | 64 | 74 | 291 |
| 31 fixed, external bipolar DC | 291 | 301 | 467 |
| 30 stepped, AC output and AC supply | 467 | 477 | 680 |

The final extent is 683 bits. Single-sensor records end at residues
0, 2, 3, 5, 6 and 7 modulo eight. Voltage rows 1 and 9 together give 449 bits.
Bridge row 8 followed by voltage row 28 gives 540. Together they
exercise all eight alignments.

**[D063](../decisions.md) failure results.** Measurement and read
statuses and error offsets agree. Complete decode preserves the entire
sentinel object including framing, result, sections, fields and paths.
Inspection keeps only earlier validated sections. The borrowed image
and the entire opaque suffix stay available. The input is unchanged.

| Input | Result and bit | Valid sensors | Opaque from |
| --- | --- | ---: | ---: |
| 31 or 30 alone, bridge-only link | UnsupportedContent 74 | 0 | 74 |
| Combined, only 33 enabled, or replace second ID with 127 | UnsupportedContent 301 | 1 | 301 |
| 33 precision 3, or 2 removed from the test catalogue | Malformed 144 | 0 | 64 |
| Final physical choice 46 | Malformed 477 | 2 | 467 |
| Cut at 679 inside the location | Truncated 669 | 2 | 467 |

The restricted copy still accepts precision 1. Wrong edition fails
before publication, including inspection. Unknown-body and wrong-edition
writes, a bad final choice and one-bit shortages preserve destinations.
Workspace and temporary staging are disposable. The separate producer
suites cover precision loss, non-finite fields, overlap, reserved codes
and all 12,958 shorter extents per direction for the ordinary base rows
(2,676 bridge, 1,618 current and 8,664 voltage).

### Catalogue and handoffs

Verified [status and sizing](../templates.md), [manifest](../../data/templates-1451-4-2004.json),
[coverage](../../data/coverage.json), evidence paths and hashes.
Annex A ranges including the ID are 209–251 (33), 158–238 (31)
and 154–253 (30). The three members are implemented. The aggregate
and TDL coverage both remain partial. Three bridge groups include
all three configurations. Six current groups distinguish span and
supply. Sixteen voltage groups each cover both couplings.
All 50 rows below match the producer and register in both directions.
No new producer or catalogue promotion.

~~~audit-scope
{
  "subjects": {
    "15": {"revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "sha256": "6afb26d537e52ba438a9b2bc46bedf6642b224a64f16ab4e0fda247d0c43912d"},
    "16": {"revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "sha256": "049e200c31cf87cf4364b24c3c7ab2fa0d3bd0a6b4bb1e5340f27b26b05cebd9"},
    "17": {"revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "sha256": "33144b7077f422ff369416f122f55d02868f1989ee63f7a423d24e2a072a24ed"}
  },
  "checks": {
    "bridge": {"result": "PASS", "path": "tests/test_bridge_33.cpp", "sha256": "334682cc73793329354f6ba793652f56af8ab4378ee4088fd1504ce765f48c6b"},
    "current-loop": {"result": "PASS", "path": "tests/test_current_loop_31.cpp", "sha256": "64c933f52aa685cfe93d8376dd40df0312c7cc9ee08c0b75fd62f43a3873740e"},
    "voltage": {"result": "PASS", "path": "tests/test_voltage_30.cpp", "sha256": "5a1e49e5ef6f7d949fb9876d581b9570de5df6282b1349c7afac0a0ab5270a1f"}
  },
  "exclusions": [],
  "gaps": [
    "No editor interchange, physical campaign or calibration admission.",
    "No Template 31 external AC encoding, publisher correction set or ISO dispatch verified."
  ]
}
~~~

~~~template-handoffs
[
  {"template": 33, "branch": "precision-0", "direction": "decode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 33, "branch": "precision-0", "direction": "encode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 33, "branch": "precision-1", "direction": "decode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 33, "branch": "precision-1", "direction": "encode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 33, "branch": "precision-2", "direction": "decode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 33, "branch": "precision-2", "direction": "encode", "producer": 15, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/bridge-33-v1.json", "sha256": "974f240bacde2026b9e72e119b4c9a0f00882eb693f5879f320f97ccb7cb3e72"},
  {"template": 31, "branch": "fixed-loop", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "fixed-loop", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "fixed-dc", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "fixed-dc", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "fixed-bipolar", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "fixed-bipolar", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-loop", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-loop", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-dc", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-dc", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-bipolar", "direction": "decode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 31, "branch": "single-bipolar", "direction": "encode", "producer": 16, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/current-loop-31-v1.json", "sha256": "13bc55b719fa741659d4c41df4ca2373a727eecb8c5d8f23e005b172510a2785"},
  {"template": 30, "branch": "zero-ten-none", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-none", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-dc", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-dc", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-bipolar", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-bipolar", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-ac", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "zero-ten-ac", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-none", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-none", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-dc", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-dc", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-bipolar", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-bipolar", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-ac", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "bipolar-ten-ac", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-none", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-none", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-dc", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-dc", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-bipolar", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-bipolar", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-ac", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "stepped-ac", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-none", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-none", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-dc", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-dc", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-bipolar", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-bipolar", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-ac", "direction": "decode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"},
  {"template": 30, "branch": "single-ac", "direction": "encode", "producer": 17, "revision": "f019370f63e6f15aa50d5c725ae58e992cfd3c76", "fixture": "tests/fixtures/voltage-30-v1.json", "sha256": "772e2f1d38fcaa7f4c86df28b5f18ec1b155215c3fdb54c611117dcc1202d38e"}
]
~~~

## Review

Independent source, integrated behavior and metadata reviews ran
in parallel against the synchronized starting revision. Rechecked the
resulting fixes in the staged tree before committing. The source review
checked 87 producer images, including 47 ordinary rows, 14 limits,
15 excluded cases and 11 malformed or unknown cases. The audit derives
ordinary bytes independently and checks the combined record. No codec
defect was found.

- A separate host probe tested every combination of three sensor rows
  in each of six orders, plus nine bridge-first controls. First take
  rows (i, i mod 6, i) in 33/31/30 order for i from 0 to 8. Then take
  the Cartesian product in row order, permuting indices in ascending
  lexicographic order. Across 10,377 trials change
  the ID and physical choice separately in section (trial mod 3).
  Sweep every cut on the first 15 records, then slot counts and work
  limits on the first 64. All 40,210 expected refusals matched on the full link
  (10,377 unknown IDs, 10,377 undefined choices, 9,582 cuts, 4,585 slot
  shortages and 5,289 work limits). The small link stopped at the first
  omitted body in each triple. For loop → bridge → voltage with
  bridge precision 2 removed, 1,152 paths still decoded and 576 stopped at that control.
  Public entry probes also exercised overlaps, wrong tags, non-finite
  codes and binary32 neighbors. The five integral subunit scales
  agreed with nearest-even midpoint and neighbor checks.
- Negative controls forced extra archive members into the small link
  and substituted the wrong map. Each failed comparison. During review
  skipping successful decode initially escaped detection because
  inspection repopulated the same output. After limiting inspection
  to failure cases both links reject this mutation. Also kept scratch
  mutable and checked worksheet edition and directions.
- Reproduced a `KeyError` on a voltage-first synthetic catalogue.
  [The corruption suite](../../tests/test_repository.py) assumed 31
  was present, including its encode proof. It now corrupts an actual
  delivered member, verifies the exact stale claims, and checks missing
  and changed sources and fixtures, incorrect report links, missing rows
  and stale handoffs. The eleven states cover a planned catalogue,
  partial without a finished member, 25 first, all seven nonempty
  subsets of these sensors and all 19 implemented. Rechecked
  `check_inventories` on a disposable copy before refreshing
  [stage 4](prompt_4.md)'s test digest.
- The [budget checker](../../scripts/check_budgets.py) accepted a
  false voltage extent and a wrong table reference for current output.
  It now checks both columns against each manifest entry in addition
  to the public maximum. Both corruptions are rejected. The actual
  published values were correct.

### Local reproduction

Used [the stage 14 build configurations](prompt_14.md#local-reproduction)
on Windows with Ninja 1.12.1, CMake 4.0.1, CPython 3.12.10 and
Doxygen 1.13.2. Run `cmake --build B --parallel 2` and
`ctest --test-dir B --output-on-failure --no-tests=error` per build.
Use `-R 'teds_(first_sensor_audit|bridge_33|current_loop_31|voltage_30|sensor_chain)'`
for the five focused tests. See [test provenance](../../tests/README.md#first-three-sensors)
for the generated cases, caller and map checks.

| Command or configuration | Result |
| --- | --- |
| Release with adapter and examples, MinGW GCC 15.1.0, x86-64 and i686 LLVM-MinGW Clang 23.1.8 | PASS 30/30 on each, including consumers and four-byte `size_t` on i686 |
| x86-64 Clang Debug, ASan and UBSan, examples off, `-E teds_consumers` per workflow | PASS 26/26 |
| `python -B tests/check_bridge_vectors.py`, `python -B tests/check_current_loop_vectors.py`, `python -B tests/check_voltage_vectors.py` | PASS all three independent worksheets |
| `teds_basic_example`, `teds_bridge_example`, `teds_current_loop_example`, `teds_voltage_example` | PASS, sensor body/total bits 217/294, 150/227, 203/280 respectively |
| `python -B scripts/check_repository.py`, `python -B tests/test_repository.py`, `python -B tests/test_host_runner.py` | PASS repository, corruption and runner checks |
| `python -B scripts/check_promptset.py --next`, `python -B scripts/test_check_promptset.py` | PASS 77 stages, 802 regression checks |
| `doxygen tests/Doxyfile`, `git diff --check`, `git diff --cached --check` | PASS |

### Distribution and build checks

Used the [stage 15 commands and short paths](prompt_15.md#target-and-distribution-evidence)
with the pinned tools. Both packers verified all 71 permitted members.
Compared the extracted component to stage 17. Only the test registration
in CMakeLists.txt changed. No audit programs or fixtures are shipped.

- PlatformIO Core 6.1.19, platform 55.3.311 and Arduino 3.3.11.
  `python -B tests/test_distribution.py` ran the isolated native client
  against archive SHA-256
  `106c183797284d0f20f65bb8d3993261ecb60944107181c11998fe26301e2534`.
  The checkout consumer also passed
  `scripts/pio.cmd run -d examples/consumer -e esp32s3 -j 4`. Reported use was
  21,584 RAM bytes and 281,961 flash bytes.
- ESP-IDF 6.1.1 at `051e4c4eb20346e043cdd47bc388fde75ff8af63`,
  component manager 3.1.3.
  `python -B tests/test_distribution.py --component B` in the active
  SDK produced archive SHA-256
  `bad6ab2bfed201b80d9900c864ffd9ae3851aa616252aaaaf7bb77ae59fda242`.
  Built the extracted client for ESP32-S2, S3, P4 and S31 using
  `C:\esp\idf.cmd 6.1.1` with the linked arguments. The binaries
  were 124,704, 153,360, 170,272 and 153,008 bytes respectively.
  ESP GCC 15.2.0 target `nm -C --defined-only` confirmed the prefix
  inspector and absence of all three sensor definitions in the five
  raw clients. These are build checks only. The selected-catalogue
  comparison runs on hosts. No board was programmed.

## Next action

- Recheck this audit when a branch, fixture, binding or producer report
  changes. [19](../prompts/19_calibration-table-40.md) needs independent
  Template 40 inputs before extending mixed-vectors.
- For [58](../prompts/58_editor-evidence.md) and
  [59](../prompts/59_editor-matrix.md), obtain permitted images and
  two independent named editor versions per applicable branch. Compare
  both directions, including unchanged export. Edited reimport needs
  the [stage 33 editor](../prompts/33_lossless-record-editor.md).
  No independent editor exchange was available here.
- Obtain any publisher corrections and a normative resolution for the
  extra AC label before changing 31. For [38](../prompts/38_iso-mixed-mode.md)
  supply paired IEEE and ISO vectors before claiming ISO behavior.
  Repeat [57](prompt_57.md) with the actual firmware client for target
  resource claims. Each physical claim requires its own applicable 62–66
  campaign with identified board, route, driver, instruments and captures.
- Remote CI is deferred by owner instruction to promptset end. Local
  Linux and POSIX-only tests were unavailable on this Windows host.
  At [71](../prompts/71_platformio-distribution.md) and
  [61](../prompts/61_ci-foundation.md) run the [workflow](../../.github/workflows/ci.yml)
  on the synchronized candidate, including Linux GCC, Clang, multilib,
  POSIX, sanitizer, documentation, package and SDK jobs. Record the
  actual SHA, archives and terminal results. No downstream, release,
  calibration or conformance approval follows from this audit.
