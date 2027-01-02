# Native test provenance

## Offline node assembly

Run `ctest --test-dir <build> -R teds_node_image --output-on-failure`.
The [caller](test_node_image.cpp) uses literal images, URNs, spans and
payloads from the [independent worksheet](fixtures/node-list-v1.json).
Follow the [reproduction steps](../docs/reports/inputs/node-list-v1.md)
to verify the two lists, fresh tails and separate selection. Corruption
of excluded data must still fail whole-memory validation. The tests
exercise no reader hardware or driver.

## Historical Basic

Run `ctest --test-dir <build> -R teds_draft_basic --output-on-failure`.
The [caller](test_draft_basic.cpp) uses the six literal draft 0.9
pairs and 29 suffix controls from the [worksheet](fixtures/draft-records-v1.json).
The [independent calculation](../docs/reports/inputs/draft-records-v1.md)
also derives each 2004 interpretation. Exercise every shorter bit limit,
individual preamble faults, raw overflow and all 1–24 bit opaque tails.
The suffixes test prefix boundaries only. No draft ID definition follows.

## Offline application register

Run `ctest --test-dir <build> -R teds_application_register --output-on-failure`.
The [caller](test_application_register.cpp) uses literal X and Y from the
[worksheet](fixtures/ds2430a-v1.json). Both register sums are 373. Either
register passes the combined checksum with either page. The source keys
must still match. Check all 39 bytes and both page plans, the five status
cases on unchanged bytes, independent key changes, all 640 single-bit
faults, exact sizes, alias refusal and opaque draft export.
The [private comparison procedure](../docs/reports/inputs/ds2430a-v1.md)
uses two published responses separately. Neither reader image ships here.

## First three sensors

With host tests enabled, build `teds_bridge_only` and `teds_first_sensors`,
then run `ctest --test-dir <build> -R teds_first_sensor_audit --output-on-failure`.
[The worksheet](check_sensor_audit.py) independently packs the 47 producer
rows and three chains, including the [683-bit record](fixtures/first-sensors-v1.json).
It emits test inputs in the build tree. [One compiled caller](test_sensor_audit.cpp)
checks each selected section against its bit slice, varies the physical units
and preserves unknown tails. Only [the catalogue](sensor_selection.cpp) changes
between links. On Linux and MinGW the comparison also checks the map and
defined symbols. See [the audit](../docs/reports/prompt_18.md) for scope.

## Port snapshots

CTest runs the local and remote examples and [test_port.py](test_port.py).
The latter runs [the owner cases](test_port.cpp) and compares the output
with the separate inspector. The first page is the synthetic projection
vector below. The second has checksum FF, 30 zero bytes and a final 01.
The sums are 768 and 256. At 64 bits the raw prefix stops after Basic.
At 73 the ID fails at bit 66, field 6. At 74 and 77 ID 255
ends inspection at bit 74. Changing the last byte to 02 breaks page 1.
The independent ordinary identity remains available at 73 bits even
though the prefix fails. Check excessive extents and unsupported editions in combination.
An omitted bit count, zero and an explicit full length stay distinct.
Unknown origin or layout codes leave the complete original opaque.

Both [node lists](fixtures/node-list-v1.json) use separate expected and
discovery orders. Check every original and compare both 1198-bit results
with the worksheet and the inspector. Losing the final page prevents even
a 64-bit inspection. Change the generation of each node in turn, including
the list and skipped node. The second port stays current.

The [bridge worksheet](fixtures/bridge-33-v1.json) supplies three full
bridge records at 278, 294 and 320 bits. Cut the last bit or select an
invalid measurand. Replace closure at 291 by selector 0 and ID 40 to stop
at 301 without publishing any bridge fields. Check unused properties.
The local example splits the 294-bit case at 248. D starts with selector
4 followed by 46 remaining bits and zero fill. L lists A then D using the
node worksheet URNs. The three page checksums in L, A, D order are
9e, c4 and cb hex. The two data pages supply 248 + 234 bits.

The owner scenarios inject transfer faults, replace the backend, change
raw Basic while balancing the checksum, and keep a timed-out request
reserved. The interrupted-write case changes FF and 01 to FE and 02
on the second page. Either complete image passes both sums. Neither
clears the synthetic owner's pending state. No device is written.
Also check that a journal change between the last chunk and publication
blocks the result. A missing route or epoch prevents the first read.

The receiver rejects channel zero even on a matching subscription.
A higher sequence carrying an expired observation clears a fresh display.
A delayed lower sequence cannot restore it. The other port stays current.
The [consumer matrix](consumers.cmake) builds just the archived receiver
source and header and checks the resulting map and symbols where supported.

## Read-only projection

[teds_projection](test_projection.cpp) uses a synthetic eight-byte Basic
starting with 11 hex and seven zero bytes. The first 14 bits give 17.
FC FF 5A follows. Its low two bits select zero, the next eight give
255 and three more bits remain at a 77-bit limit. The 31-byte payload
ends with twenty zero bytes. Its sum is 614, so checksum 9A brings the
sum to 768. Export all 32 bytes even at a zero-bit limit or after
truncation. Compare all other edition selections on the same logical
bytes. Change the first byte to 02 only after invalidating the borrow.
The new capture stops at bit 14 without an ordinary identity.

## Ordinary driver reads

With the [reviewed provider](../docs/consumer-integration.md#build-selection)
and tests on, run `ctest --test-dir build -R 'teds_(onewire|storage_routes)' --output-on-failure`.
[The bus test](test_onewire_read.cpp) uses the real driver and that
revision's fake transport. It checks both full captures and all selections,
counts, cleanup and release traces. The independent [bridge worksheet](fixtures/bridge-33-v1.json)
row for precision 1 and full bridge has 294 bits. Its first 31 bytes and
remaining six require checksum bytes C4 and 39. The last user byte 91
requires 6F. The 74-bit prefix fixture uses A6. No encoder supplies these images.
[The configuration test](onewire_provider.cmake) rejects a second provider
and a conflicting comparison pin by diagnostic. See the [external client](onewire_client/CMakeLists.txt)
and [results](../docs/reports/prompt_40.md) for SDK limits.

## Optional region contract

With `TEDS_BUILD_ONEWIRE_ADAPTER=ON`, [teds_region](test_region.cpp)
extends the [stage 6 source](ReaderDevice.h) with a [serialized fake](RegionOwner.h).
Chip keys 1 and 2 model 128 and 512 data bytes. ROMs are opaque test
identifiers. The ten stage 8 bytes alone sum to 602, so the first checksum
is A6. All other bytes are zero. Four and sixteen pages yield 992 and
3968 bits. Each pass takes 10 or 40 reads at a 13-byte limit.

For four pages inject each transfer cause with short, exact and excess
counts at all 20 positions. Check both cleanups, including a failure
after unequal complete reads. Inject changes at all 28 owner samples
and try reentry with shared diagnostics at every callback. Costs,
protection and clocks are synthetic. Each row reserves 40 microseconds
and six wear units for two attempts including persistence. Check both
rows against a shared budget of 80 microseconds and 12 wear units
before simulating the first copy.
Only invented key 3 has a known erased byte. A partial selection cannot
prove blank state. No fixture here establishes chip behavior.

On native hosts the same option enables [teds_storage_routes](test_storage_routes.cpp).
Compare the [worked prefix](#boundary-and-independent-checks) in RAM, a saved
dump and two fresh reads of each geometry at 64, 73 and 74 bits. The first
payload ends in A5, bringing its sum to 767 and its checksum to 01. Zero
pages separate it from the final page with checksum FF and last byte 01.
Changing only that byte to 02 must block both mappings at bit 768 or 3840.
The raw capture and exact file export must still include the damaged byte.

Repeat both sizes and the last-byte fault with each first page from the
[paired raw worksheet](fixtures/iso-mixed-v1.json). Keep the origin in
the dump path. For all three prefixes, select each edition explicitly.
Compare direct, saved and captured bytes at the same limits. The raw
page decoder accepts both tags. For ISO, check that file interpretation
and bound capacity planning reject the request without changing outputs.
Pass the original file bytes separately to the raw decoder with the same
ISO tag. Expect IDs 25, 30 and 31 respectively at 74 bits. After each
mapping attempt compare the retained original and export it to a new
destination before selecting the next limit, tag or capture source.

Replay the same first 39 logical bytes through the offline application
register mapper. Save eight register bytes and one 32-byte page separately.
The register sums to 250. Page bytes 1, 2 and 23 hold 64, FC and A5
in hex, for a payload sum of 517. The combined check byte is 01.
The synthetic owner supplies a common key and raw locked status FC.
Compare the same three prefix limits in RAM, the assembled image and
a saved logical file. The file fits 312 bits and rejects 313. Changing
page byte 31 from zero to one must prevent assembly before inspection.
Export both opaque regions exactly in either case. See the separate
[independent reader comparisons](../docs/reports/inputs/ds2430a-v1.md).

For the offline node replay use the L, D, A and S URNs from the
[node worksheet](fixtures/node-list-v1.json) with shorter synthetic
images. List A and D, optionally preceded by S. Follow the URNs with
3D 80 and zero fill. The list checksums are E1 and 28 respectively.
S has FF FF and zero fill with checksum 02. Give A the worked first
page above. D has selector 4 and zeros on its first page, then only
the last payload bit set on its second. Its checksums are FC and 80.
After removing 14 bits, D contributes 234 + 248 bits. Expect 730 bits
in all, ending at bit 1 of byte 91. Start with empty spans at each
prefix limit and compare against a saved logical file. Retain each
plan and shorten D to 32 or 63 bytes. Expect truncation at D with
zero counts and unchanged output even though the prefix fits on A.
Export each opaque source unchanged. No live node capture is involved.

Selecting the [ordinary reader](#ordinary-driver-reads) also runs these
same twelve ordinary dumps through the pinned driver in `teds_storage_routes`.
Cancel after the second full stream and check both targeted read results.
The prior capture uses key 3 and the opposite size. Its binding, view,
blank state and bytes must survive. Both driver profiles keep unknown
erased values.
Clear both scratch buffers and issue a new request. Compare both
acquisitions, the mapped payload, source capacity and failure offsets
with the saved dump. The two driver tests compile the fake transport
directly. The host bench tests share it through `teds_bench_bus`.

## Host files

[teds_draft_inspector](test_draft_inspector.py) reads the independent
[draft worksheet](fixtures/draft-records-v1.json). Both framings use
the same six field sets. Compare each file under explicit 2004 selection
and check the 29 suffixes, one-bit tails, exact export and rejection of
conflicting labels. The historical branch reads only logical files.

[teds_inspector](test_inspector.py) runs the executable with a temporary
directory under the build tree. It reuses the literals below for direct
comparison with `workedRoutes` and `teds_raw_file`. The ID 255 case
appends `FC 13 02` to the eight Basic bytes as in the
[fault replay](../docs/reports/raw-reader-replay.md). The apparent ID 33
after bit 74 must stay opaque. Changing FC to 7C in the last worked byte
flips only bit 79. Appending a zero byte makes the first difference bit 80.
All hosts test an interrupted staging file. POSIX also limits output to
two bytes and checks that the failed export publishes no destination.

[teds_raw_file](test_raw_file.cpp) writes independent literal inputs with
binary streams. The [worked prefix](#boundary-and-independent-checks)
supplies the ten logical bytes. Add the same first-page tail and checksum
as `workedRoutes`, then a page with checksum FF, 30 zeros and byte 01.
The file contains 64 bytes and maps to 496 bits. Changing the final byte
to 02 must fail at physical bit 256 even with only 74 bits requested.
The five opaque control bytes are invented. No TEDS encoder, actual
device capture or named file format supplies these fixtures.

The test needs a writable build directory with hard links. It checks
alternate names, existing output and staging collisions, and exercises
symbolic links where available.

## Bound runtime

Run `ctest --test-dir build -C Release -R "^teds_record_editor$" --output-on-failure --no-tests=error`
for the [editor caller](test_edit.cpp). The [generator](edit_vectors.py)
checks the digest and emits literal bytes and masks from the
[worksheet](fixtures/record-edit-v1.json). Its [derivation](../docs/reports/inputs/record-edit-v1.md)
separates the three bridge precisions, retained empty table and synthetic
array, dependency and relocation cases. No external editor was used.

Run `ctest --test-dir build -C Release -R "^teds_record_sizing$" --output-on-failure --no-tests=error`
for the [sizing caller](test_sizing.cpp). The [generator](sizing_vectors.py)
checks the [worksheet](fixtures/record-sizing-v1.json), reconstructs
each physical image from frozen checksums and payload, and checks its
digest. See the [independent derivation](../docs/reports/inputs/record-sizing-v1.md)
and [three-template chain](fixtures/first-sensors-v1.json).
The sizing and extension callers share [test definitions](ExtensionDefinitions.h).

Run `ctest --test-dir build -C Release -R "^teds_extensions$" --output-on-failure --no-tests=error`
for the [extension caller](test_extensions.cpp). Its [generator](extension_vectors.py)
checks the [worksheet](fixtures/extensions-user-data-v1.json), file sums
and digests. The [independent derivation](../docs/reports/inputs/extensions-user-data-v1.md)
covers 809 required-field cuts and 96 tail limits. Only Template 30
uses an existing IEEE definition. A, A2, B and U stay in the test binary.

The [mixed-mode audit](test_mixed_audit.cpp) uses the separate
[114-bit calculation](../docs/reports/inputs/mixed-audit-v1.md).
Run `ctest --test-dir build -R teds_mixed_audit --output-on-failure --no-tests=error`.
It checks every bit limit, including the distinction between an incomplete
text group on read and insufficient space for a requested character on
write. With the second owner omitted, inspection stops at 95. With a
known width but missing ID, it stops at 99. Both retain the original.

`teds_runtime_binding` uses [the independent worksheet](../docs/reports/inputs/runtime-binding-v1.md)
and [frozen images](fixtures/runtime-binding-v1.json). The [generator](runtime_vectors.py)
checks both input digests before emitting the test include in the build tree.
The [caller](test_runtime_binding.cpp) sweeps all limits under low and high
guard bits. For the 121-bit pair the exact budgets are three sections, 11
framing operations, 21 body operations, 11 scratch entries, 14 property
slots and five paths. The rejected second mode is at 97. Its section starts
at 90. The 118-bit boundary ends the second valid body before closure.
Owner 1234 and 4321 definitions are test-only. IEEE 30 exercises only the
isolated selection prefix.

## Synthetic descriptor catalogue

[teds_descriptor](test_descriptor.cpp) uses an invented two-bit marker.
One selects a body, two skips three opaque bits and three ends the view.
All codes are LSB first. The tags, owners, unit and meaning IDs carry no
publication semantics. The example digest covers the UTF-8 test declarations
from `constexpr std::uint32_t units` up to but excluding
`constexpr Descriptor definition`, with LF endings.

For `A5 3A FA A2 B3 AB` use the low 42 bits. Start the two bodies after
markers at bits 0 and 23. Both select case 1 with meaning 88. The outer
and inner counts have width two. Each inner item assigns code 1 without
reading a bit, then reads three bits scaled by −4 + 2 × code in unit 200.

| Start | Width | Value or operation |
| ---: | ---: | --- |
| 2, 4, 6 | 2 each | Case 1, outer count 2, first inner count 2 |
| 8, 11 | 3 each | Codes 2 and 7 give 0 and 10 |
| 14 | 2 | Second inner count 0 |
| 16, 20 | 4, 3 | Skip a full word, then excluded code 7 |
| 25, 27 | 2 each | Case 1, outer count 0 |
| 29, 32 | 3, 3 | Skip to bit 32, then ordinary code 3 |
| 35, 37, 40 | 2, 3, 2 | Opaque marker, code 5, end |

The bodies use 18 and 6 work units, 9 and 3 property slots, 5 and 1
path nodes. The four markers and two body calls cost ten framing units
including dispatch. Omission stops at bit 2. A 13-bit view ends inside
field 8 at bit 11. Writing the first body over `01 00 8A A2 B3 AB`
recovers the original. A request for 1 ties between codes 2 and 3,
giving code 2 with error −1. In case 0 the two three-bit codes 1 and 2
follow the two-bit case at bit 2. From `FF FF` this gives `13 FD`.

## Synthetic section traversal

[teds_sections](test_sections.cpp) uses invented three-bit markers, four-bit
IDs and mock bodies. Count bits from zero, low bit first. For the literal
`6B DA DA FA F3`, bit 39 and bits 0–2 are guards.

| Start | Framing values | Body start | Body | Next |
| ---: | --- | ---: | --- | ---: |
| 3 | 5, ID 9 | 10 | 22 in five bits | 15 |
| 15 | 5, ID 6 | 22 | 3 in two bits | 24 |
| 24 | 2 | 27 | Six opaque ones | 33 |
| 33 | 1 | 36 | Empty | 36 |
| 36 | 7 | 39 | Exact end | 39 |

With just guards and bodies the bytes are `03 58 C0 F8 81`. Setting
all framing bits gives `FB DB FF FF FF`. For either starting image,
place 5, 9, 5, 6, 2, 1 and 7 at bits 3, 6, 15, 18, 24, 33 and 36.
Five dispatches, seven framing reads and three body calls cost 15 units.
Changing byte index 2 to E6 repeats ID 9. Omitting ID 6 stops at 22 even
when the remaining bits look like an ending. A marker of 6 stops before
an ID of unknown width. None of these rules defines a publication layout.

## IEEE 1451.4-2004 selector binding

[selector_vectors.py](selector_vectors.py) checks the frozen
[worksheet](fixtures/selector-binding-v1.json) digest and translates its
literal fields and bytes into `selector_vectors.inc` in the build tree.
See the [independent derivation](../docs/reports/inputs/selector-binding-v1.md)
for offset, capacity and tail calculations. Run
`ctest --test-dir build -C Release -R "^teds_selector_binding$" --output-on-failure --no-tests=error`
after a native test build.

[The test](test_selector_binding.cpp) checks every meaningful bit limit
through 43 images. The 24-byte arrays include unused guard storage.
Compare reads with recorded offsets and writes with literal bytes.
Check whole and partial groups separately and keep the original user
bits. With a 96-bit opaque extent the next descriptor is at 170.
Without that extent stop at bit 74. Repeating ID 33 is legal for one
mock. A stricter rule rejects it at 79, and a separate body error at 87
retains only the first section. These mocks establish no template claims.

## Synthetic scalar fields

[teds_scalar](test_scalar.cpp) uses original, non-normative parameters.
Numeric fixtures start at bit 5 with low guard bits 0x11 or all ones.
At width six the signed limits have codes 32 and 31. Shifting by five
and preserving the high five guard bits gives `11 FC` and `F1 FB`.
The sign of binary32 negative zero lands at bit 36, changing the fifth
byte from A0 to B0. A signaling NaN payload of one sets bit 5 and the
eight exponent bits at 28–35, giving `31 00 00 F0 AF`.

The linear sequence −4, −2, 0, … gives codes 0 and 2 at −3 and −1.
The geometric sequence 1, 4, 16, … gives codes 0 and 2 at 2.5 and 10.
At 2.25 the distances are 1.25 and 1.75, so select code 0 even though
the request exceeds 2. Both scales also test the nearest doubles on
each side of every midpoint. With three bits and the exclusion selected,
code 6 ends the range. Code 7 survives unchanged export.

With four linear codes starting at 1 and a step of one double epsilon,
the gap below the last value equals the step. The spacing check rejects
that step and accepts the next larger one. A geometric ratio of 1 plus
three epsilons fails and 1 plus four epsilons passes. With ratio 2, the
smallest normal start passes and half of it fails.

For the [wide scale](../docs/functional-audit-2026-12-25.md), bit 5 starts
a two-bit code in `91 B1 D1 F1` (one byte per case). The exponents are
−1000, −600, −200 and 200. With start 2⁻¹⁰²² and ratio 16, codes 0–510
give 2 raised to `4 * code - 1022`. For the binary64 limit case, multiply
the exact hexadecimal start by the cubed ratio before rounding. The result
is 25682303/134217728 of one spacing below the largest double. Advancing
the start by one representable value puts the result more than half a
spacing above the largest double and must fail without changing outputs.

For the three additional binary64 endpoints, let M be the largest finite
double. Evaluate `(start * ratio**code - M) / 2**971` using exact
fractions of the hexadecimal inputs. The spacing below M is 2⁹⁷¹.
For `nearTie` at code 3 the result is 262117/524288. Rounding first
to 64 significand bits gives 0.5 and would cause overflow on conversion
to binary64. A single rounding gives M. At code 7 the two larger starts
give approximately −0.139300 and +0.753419 spacings respectively.
The former rounds to M and the latter overflows.

For `sparse`, code 0 is 2⁻⁵⁴ + 2⁻⁷⁰ and code 1 exceeds 2²⁹⁶.
The request 1 selects code 0. Its signed error is 2⁻⁷⁰ above the
midpoint between −1 and −1 + 2⁻⁵³, so it rounds to −1 + 2⁻⁵³.
An intermediate rounding to 64 significand bits loses that offset.

For three 3-bit characters starting at bit 6, the indices 2, 5 and 7
contribute 0x0080, 0x0A00 and 0x7000. Adding guard bits 0x802A gives
`AA FA`. The suite checks all shorter bit limits and byte capacities,
including an attempt to write just the first character of a short span.
A count of 2^63 + 1 would become 1 if narrowed to 32 bits. At three bits
per character even the 64-bit extent overflows.

## IEEE 1451.4-2004 scalar binding

The host build runs [scalar_vectors.py](scalar_vectors.py) on the frozen
[worksheet](fixtures/scalar-binding-v1.json) to create `scalar_vectors.inc`
in the build directory. It checks the digest and translates exact fractions,
dates and literal octets into C++ inputs. For a direct build run
`python -B tests/scalar_vectors.py build/scalar_vectors.inc` with an existing
build directory. Add that directory, `include` and `src` to the include path.
To reproduce the [target hashes](../docs/reports/scalar-targets.md), pass
[test_scalar_binding.cpp](test_scalar_binding.cpp) first, then
`src/ScalarBinding.cpp`, `src/Scalar.cpp`, `src/BitStream.cpp`,
`src/BasicTEDS.cpp` and `src/BasicIdentity.cpp` in that order.

Run `ctest --test-dir build -C Release -R "^teds_scalar_binding$" --output-on-failure --no-tests=error`.
The [derivation](../docs/reports/inputs/scalar-binding-v1.md) gives the
independent placement and rounding methods. The two signed integer controls
exercise stage 11 directly. The missing enum entry tests lookup separately
from raw preservation. The remaining layouts have 1,629 shorter bit limits
per direction. The test also checks unsupported editions, character span
overflow, overlap and the Basic letter restriction.

## Basic identity

Run `python tests/check_basic_vectors.py` to reproduce the independent
[worksheet v1](fixtures/basic-identity-v1.json) by bit strings and octet
arithmetic. CTest registers this check as `teds_basic_vectors` on hosts.
[teds_identity](test_identity.cpp) compares the public API with the literal
fields and octets, including the 32 middle-octet pairs. It checks all
14-bit selectors, short reads and writes, warning codes, exact field
diagnostics, guards and unchanged outputs. See the [derivation](../docs/prompts/EVIDENCE.md#basic-identity-worksheet).
These synthetic inputs supply no registered identity or editor result.

## Raw foundation

The fixed Basic TEDS fixture uses the public bit map in
[IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf),
printed page 8. The example is synthetic; it does not claim an assigned
manufacturer identity. The raw fields 0x1234, 0x2345, 0x12, 0x2A, 0xABCDEF
produce bytes 34 52 D1 48 AA EF CD AB by direct field placement, independent
of the driver functions. This tests the raw layout, not Chr5 or semantic
validity. Raw all-ones identity is retained but is not an ordinary sensor.
The same layout is normative in IEEE 1451.4-2004, 5.1.1, Tables 2 and 3.

For the page fixture, payload bytes 0–30 sum to 465, whose low byte is 209,
so the checksum is 47 (0x2F). The eight synthetic application bytes sum to
1200; adding 465 gives low byte 129, so the register checksum is 127 (0x7F).
IEEE 1451.4-2004, 6.2.2 defines both checksums. The register test holds that
page and its 39 logical bytes as literals. It
compares the encoder with them, decodes them and flips one bit in each of
the 40 input bytes. The image is hand-calculated, not from another editor.
The tests also inject a single-bit change at every byte in the physical page
and check output preservation on failure. Additive checksums have limited
error-detection capability; no authentication is implied.

Capacity cases are calculated from four or sixteen pages of 31 payload
bytes. Bit tests cover explicit expected bytes, invalid widths, overflow,
short reads (`Truncated`), short writes (`BufferTooSmall`), 64-bit operations
and unchanged outputs. The Basic and prefix sweeps check field start bits
and zero-based indices. These are primitive
tests, not an external reader interoperability or a complete TEDS codec.

## Read-only integration cases

[Reader tests](test_reader.cpp) use independent arithmetic and synthetic
input. The first page contains the eight example bytes followed by 0x84
and 0xBC. The first two bits are zero and the next eight are 33. The sum
is 1520 before the 0x10 checksum. The next six bits remain unparsed.
Each subsequent page uses a last byte equal to its page index and the
corresponding additive inverse at the start.

At offset 4 with a 13-byte limit, 128 bytes need nine full reads and 11
more bytes. For 512 bytes the split is 39 full reads and five more bytes.
`testReadCallbacks` injects short and excess counts and seven errors with
both counts at every read, with and without owner checks. Each request
records how many checks preceded it. With checks enabled, read N follows
check N. A failed transfer stops there. A complete transfer requires check
N+1, even at the end. Cancellation, timeout and replacement are injected at
each check. Every failure preserves the previous view over separate storage.

`testReadOwners` alternates two regions starting at offset 4. In the
16-byte region a five-byte limit gives requests of 5, 5 and 2 bytes.
In the 11-byte region a four-byte limit gives 4 and 3. Replacement during
the final read of the first region leaves identical bytes in scratch.
Reconfiguration during its first read leaves a partial copy. Both prevent
publication and invalidate the previous observation for that source.
The second region remains usable until its own generation changes.

Both 128-byte and 512-byte captures are corrupted one byte at
a time. The mapping must leave the entire destination unchanged on failure.

`testPageWindow` covers every contiguous window in four and sixteen pages.
The whole-memory profile starts at address zero. Every proper subset and
the offset-4 example above use an explicitly selected non-1451.4 profile.
Unselected pages contain 32 copies of 0xA5, which sum to 160 modulo 256.
The selected first page uses the eight example bytes followed by FC BF
for selector 0, ID 255 and six unparsed bits. With 0xA5 in the last byte
and zeros between, the sum is 1808 and the checksum is 0xF0. The remaining
pages use indices relative to the window.

Changing FC to FD and A5 to A4 in that page preserves the sum but changes
the selector to 1. Subtracting one on the next page instead leaves the
aggregate unchanged and fails the first page check. Each single-byte fault
must preserve input, destination and view. After the logical buffer has
been reused, exporting the original snapshot must reproduce every byte of
the source, including the foreign pages.

Both prefix entry points preserve each raw ID from 0 to 255 and its stop,
flagging IDs below 25 or above 43 (Table A.1). Every other successful stop
clears the flag. Empty input truncates at bit zero. An all-zero page passes
the checksum and its payload stops at the special value zero.

For all 16,384 first values, place the low eight bits in byte zero and
the high six in byte one. Set bits 14–63 to one. The raw fields after the
first value are therefore 32767, 31, 63 and 16777215. Check both raw
decoders and compare the guarded encoder output with those eight bytes.
At 13 bits the first field is incomplete. At 14 bits the 19 special values
stop (IEEE 1451.4-2004, Table 4). Values 17–16381 still need the model at
bit 14. At 64 bits these ordinary values stop before selector 3 in the
backing buffer. These synthetic patterns imply no registered identity.
The [consumer](../examples/consumer/src/InspectExample.h) uses 0x94 for template 37.
Its ten bytes sum to 1532. The remaining payload bytes are zero, so
checksum 0x04 makes the page sum 1536. Both the ten-byte view and the
checked payload use limits 64, 73 and 74. At 73 the ID is one bit short.
These vectors exercise prefix extraction only. They are not complete sensors.

Run `ctest --test-dir build -C Release -R "^teds_embedded$" --output-on-failure --no-tests=error`
for the [embedded consumer test](test_embedded.cpp). Its separate array
input is `1 + (2 << 1) + (1 << 3) + (3 << 5) = 0x6d`. The top bit ends
the record. Count and array control cost two work units, followed by
one iteration and one stored value twice. Framing costs two dispatches,
two reads and one body call. Check exact slots, a short field array,
short scratch and omitted dispatch. The [target comparison](../docs/reports/embedded-resources.md)
uses the same test source without shipping it in either archive.

[Consumer builds](consumers.cmake) run the archived example in separate
projects using a subdirectory, a static library from reviewed sources,
a relocated installation and a disabled product with an absent library path.
Run `ctest --test-dir build -C Release -R "^teds_consumers$" --output-on-failure --no-tests=error`
from a Git checkout with the native tests configured. For the archive and
negative cases alone, use `python -B tests/test_distribution.py --host build-host-trial`
with a new directory. That command keeps the dirty and unpacked copies.
The matrix also checks the [logical and region clients](selection.cpp),
installed headers, license and version probes. With the [reader options](../docs/consumer-integration.md#build-selection),
the same test installs the reader from the archive and moves the provider.
It checks a core import without a driver, an explicit `onewire` import
with one driver and a separate driver-only executable. An absent provider,
a conflicting revision and an extra production source must each fail
with the expected diagnostic. Linux and MinGW use linker
maps and `nm` to check which implementations the executable contains. The
[example commands](../examples/README.md) cover PlatformIO and ESP-IDF.

The three build claims in the [register](../data/evidence.json) share
`examples/consumer/src/InspectExample.h` as their fixture. Each test
entry and the client sources it uses also contribute to its digest.
Changing only the native entry affects the host and distribution checks.
Changing only the ESP-IDF entry affects the embedded and distribution checks.
The host check also pins the CMake provider selection, installed selection
client and shared distribution test. Distribution
pins the PlatformIO project. Embedded and distribution checks both pin
the ESP-IDF project and component registrations. Compare these build
scripts with LF line endings. Repeat the affected builds after a change.
The embedded claim covers compilation only.
Check actual CTest registration and results separately. The client
digests do not cover the root build configuration or workflow.

## Paired raw editions

`pairedRaw` in [test_boundaries.cpp](test_boundaries.cpp) uses the
[literal worksheet pages](fixtures/iso-mixed-v1.json), fields and cuts.
Follow the [independent calculations](../docs/reports/inputs/iso-mixed-v1.md)
before changing either input. Run each origin under both tags. For two
pages put the other page first. Compare all fields, the exact 62 and 64
byte spans in both orders, and unchanged outputs on failure. Seven Basic
bytes truncate at 40/4 and nine prefix bytes at 66/6. For an unknown ID
set the last two prefix bytes to FC FF and stop at 74 with the range flag.
`rejectUnpaired` in [test_reader.cpp](test_reader.cpp) keeps separate
helper, capacity and register checks. The identity and projection suites
verify that shared internals do not admit an unpaired edition.

## Boundary and independent checks

[Boundary tests](test_boundaries.cpp) derive the first 74 bits of a worked
example from [MMF AN11E](https://mmf.de/wp-content/uploads/documents/an11e-teds.pdf#page=6),
pages 1 and 6–7. The fields are manufacturer 61, model 70, raw version code 1,
revision 2, serial 514, selector 0 and template 25. The six remaining bits
in the test buffer are artificial ones. This read-only diagnostic fixture
checks field placement and truncated inputs. It grants no manufacturer ID
and provides no evidence about the rest of the template.

`workedRoutes` uses that ten-byte reconstruction directly, via a
six-byte read followed by four bytes, and after extraction from a
synthetic page. The ten bytes sum to 602. Twenty zero bytes and a final
0xA5 bring the payload sum to 767, so the checksum at byte zero is 1.
Only the first ten extracted bytes enter the comparison. The test
retains the page, payload, callback source, snapshot and direct input
separately and checks them after inspection.

For each backing length from zero through ten bytes, the test supplies
each meaningful bit count from zero through 81 and also `SIZE_MAX`.
Both readers reject a count beyond the backing bytes before locating a
field. Within the buffer, Basic succeeds from bit count 64 onward.
Prefix inspection stops at exactly 64 or needs at least 74 bits for this
selector. Each failure checks the field coordinates and every member of
the previous output. A separate special value checks that its early stop
cannot hide a missing backing byte.

Check the MMF source digest in the [clause map](../docs/ieee1451-4.md)
against `MMF-STORAGE` before updating the worked example. The five
full-format review rows also depend on the map's contents. Keep reader,
writer, assignment and gateway gaps separate. When resolving a branch in
`REQUIRED_GAPS` in [the validator](../scripts/check_evidence.py), replace
its gap check with a check for the evidence required by that role.

Keep the manufacturer guide with assignment and the registration service
with later templates. The template tutorial informs the language and
draft reviews. The DS2430A source also belongs to adapter capture.
For [2024 records](../docs/ieee1451-0.md#text-based-teds), keep the schema
project reference on each text branch and the unresolved GML reference
on geographic text. These references identify work still to review.
Keep the [edition-specific references](../docs/teds-standards-catalog.md)
with their original publications. Check the XML editions, UCS dates and
draft versus published GML citations before updating any review digest.

The packed-bit sweep checks 140,352 combinations of start (0–128), width
(1–64) and byte count (0–16) for each of two patterns. A mixed pattern
tests bit order and all ones exercise the largest value at each width.
The test checks both guards and every bit outside the field. For each width
below 64, the first excess value leaves the buffer intact. A short buffer
fails the capacity check before the value check. A field ending
at `SIZE_MAX` exceeds the small test buffer. Moving that field one bit
further, where the start still fits, overflows the last bit index.

In `imageMapping`, the first payload byte increases from 1 to 32 across
the fixture. All other payload bytes are zero. Subtract
that first byte from 256 to obtain the checksum. For each prefix of 1–32
pages, both transforms check every overlap, both adjacent placements,
every short destination and every nonempty partial final block. A 61-byte
logical input stops at bit 248, index 1. A 63-byte physical input stops
at bit 256, index 1. Short destinations have neither coordinate. Failures
preserve the complete arena and both fields of the previous view.

The same suite covers the first invalid value for each Basic field,
zero-length checksum verification, a 19-page transform, capacities from 0 to
32 pages and arithmetic near the size limit. Reader tests check cancellation,
deadlines, inconsistent transfer counts and replacement on the final check.

## Bounded fuzz replay

Run `ctest --test-dir build -C Release -R "^teds_boundaries$" --output-on-failure --no-tests=error`
after building the native tests. The same test runs in the sanitizer job.
[fuzzBoundaries](test_boundaries.cpp) replays ten small synthetic cases
and generates 4,096 more using `std::mt19937` seeded with `0x145104`.
Separate draws select 0–12 backing bytes and 0–97 meaningful bits.
Each case runs both readers twice, then again with padding and bytes
beyond the view inverted. Compare diagnostics, all fields and input bytes.
An independent little-endian word supplies the expected raw fields and
packed bits. Check the entire guarded output after Basic encoding and
after inverting a bit range selected by bytes 10 and 11 of the test array.

On failure, copy the printed initializer to the front of `seeds` and
rebuild to replay it first. Keep the byte count, bit count and twelve
array bytes separate. Reduce the counts and clear irrelevant bits while
the same check still fails. Retain the reduced case with the repair.
The high model bit and 13-bit write cases came from injected test faults.

## Calibration table

[The fixture checker](check_calibration_table_vectors.py) verifies the
[worksheet](fixtures/calibration-table-40-v1.json) by exact fractions
and a reverse fold over the closure. It emits literal inputs for
[the C++ caller](test_calibration_table_40.cpp). See the [reproduction
notes](../docs/reports/inputs/calibration-table-40-v1.md) for units,
bit positions, exclusions, negative cases and the voltage prefix.

## Polynomial calibration

Run `python -B tests/check_polynomial_vectors.py` to check the pinned
[worksheet](fixtures/polynomial-41-v1.json), reconstruct 28 literal images
and compare six large image hashes. With an output path it generates
`polynomial_vectors.inc` for [the caller](test_polynomial_41.cpp).
The [derivation](../docs/reports/inputs/polynomial-41-v1.md) gives
the counts, exact field cuts and rounding rules for both domains.

## Displacement and strain

Run `python -B tests/check_displacement_strain_vectors.py` to reproduce
the [worksheet](fixtures/displacement-strain-v1.json) by two placements.
A destination path generates `motion.inc` for the
[caller](test_displacement_strain.cpp). Run
`ctest --test-dir build -R teds_displacement_strain --output-on-failure`
to check unit choices, both precisions, gauge and bridge combinations,
retained codes, truncation and the next section with either definition
omitted. See the [limits and calculations](../docs/reports/inputs/displacement-strain-v1.md).

## Microphones

Run `python -B tests/check_acoustic_vectors.py build/acoustic.inc`
with an existing build directory. The [worksheet](fixtures/acoustic-27-29-v1.json)
and [derivation](../docs/reports/inputs/acoustic-27-29-v1.md) cover
118 records, five chains and one undefined case. Build the registered
test and run `ctest --test-dir build -R teds_acoustic --output-on-failure`.
The [caller](test_acoustic.cpp) checks six fixed layouts in both
directions, retained polarization, every shorter input, exact and
short destinations, and disputed stops. It also tests each String5
length in isolation, including the last character at 30 and 31.
The typed calls check all admitted fields and reject crossed units,
unknown choices and multiple bodies. The generator compares exact
distances to the binary64 endpoints for every adjacent pair of
linear codes in public units. Check each rounded midpoint and its
two neighbours, including both volume and reference positions.

## Acceleration and force

Run `python -B tests/check_dynamic_force_vectors.py build/dynamic_force.inc`
in a configured checkout or build the CMake test target to generate the
same inputs. The [worksheet](fixtures/dynamic-force-v1.json) and
[derivation](../docs/reports/inputs/dynamic-force-v1.md) cover 48 records
and three chains. Run `ctest --test-dir build -R teds_dynamic_force --output-on-failure`
for the [caller](test_dynamic_force.cpp). It checks fixed IEPE and
amplifier-only cases, every shorter read, short writes, excluded values,
unknown axis retention, disputed properties and omitted definitions.
The public calls reject multi-section records without publishing the
first section. Compare phase, slope, temperature coefficient and
reference temperature against rational midpoint calculations and
their adjacent binary64 inputs. Check both amplifier phase offsets.

## Temperature

Run `python -B tests/check_temperature_vectors.py` to check the
[worksheet](fixtures/temperature-36-38-v1.json) digest, 28 thermocouple
images, 39 RTD images, five thermistor images and three chains.
CMake passes a destination for `temperature.inc`.
Run `ctest --test-dir build -R teds_temperature --output-on-failure`
for the [runtime and public calls](test_temperature.cpp). They cover
Template 36 alone and omitted, all type and junction combinations,
rounding across zero, short reads and transactional writes. See the
[field positions and scales](../docs/reports/inputs/temperature-36-38-v1.md).
For the RTD body and public API the test checks four reference choices
against eight curves, including assigned words, compact coefficients
and stored Singles. It verifies all 1536 shorter limits across six
layouts and the stop at bit 74 with the definition omitted. The public
calls also check the resolved properties, rejected fixed selectors,
nonfinite coefficients and binary64 limits for R0 and compact C.
For 38 the same caller checks the Steinhart–Hart words, R0, self-heating,
exclusions and all 332 shorter read and write limits. The worksheet
checker joins pairs of standalone images at the next selector, dropping
the first closure and the second Basic identity. The runtime checks
36 → 37, 37 → 38 and 38 → 36 with all three definitions and with only
the first enabled. Inspection must preserve the prefix and stop before
the missing body at 197, 327 or 339. Complete reads and writes must
fail without replacing the caller's result or destination.

## Resistance and divider

Run `python -B tests/check_resistance_divider_vectors.py` to check the
two frozen worksheet digests and replay placement for 48 base records.
A destination path emits `passive_vectors.inc` for the
[caller](test_resistance_divider.cpp). Run `ctest --test-dir build -R
teds_resistance_divider --output-on-failure` for all physical choices,
each definition alone, together, swapped and omitted. See the
[independent calculations](../docs/reports/inputs/resistance-divider-v1.md)
for decimal tolerances, retained codes and invalid images.

## Frequency response

Run `python -B tests/check_frequency_vectors.py` to reproduce the frozen
[worksheet](fixtures/frequency-response-42-v1.json) with integer bounds
for both frequency scales. Supply a path to emit `frequency_vectors.inc`
for the [C++ caller](test_frequency_42.cpp). The [derivation](../docs/reports/inputs/frequency-response-42-v1.md)
covers the 12 records, the following section, damaged count, exact cuts
and rounding expectations.

## Repository checks

[Repository tests](test_repository.py) alter a disposable copy to verify
that malformed inventory and sizing data fail validation. Run
`python tests/test_repository.py` for all 16 sensor budgets, including
independent changes to the Annex A references, extents, logical bits,
rounded bytes and both device remainders for IDs 26, 28, 29 and 43.
These checks use the catalogue regardless of codec availability. The separate
[distribution test](test_distribution.py) checks for unexpected files and
builds the archived package. See [consumer commands](../examples/README.md).
