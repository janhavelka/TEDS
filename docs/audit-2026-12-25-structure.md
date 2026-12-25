# TEDS structure and decision audit

Reviewed `5dc1200f020c52748a0adcc1ff298463268d8ffc` on 2026-12-25.
This is a repository review outside the numbered stages. All locations
refer to that revision. The recommendations below leave the
[accepted decisions](decisions.md) and [stage ledger](prompts/PROGRESS.md)
unchanged.

**Prioritize the evidence and sizing checks.** The unmodified revision
passed all 12 CTest cases. Two isolated changes passed the repository and
prompt checks but failed rebuilt tests. One changed raw decoding. The
other gave a simulated device inconsistent transfer limits. Neither
failure occurred in the unmodified reader or adapter.

| Priority | Finding | Preferred action |
| --- | --- | --- |
| 1 | [Missing inputs to evidence checks](#1-evidence-checks-miss-two-changes) | Pin the Basic layout and register the simulated region tests separately from driver qualification. |
| 1 | [Unchecked sizing cells](#sensor-budgets-and-annex-a-ranges) | Check all 16 sensor budgets and all 19 catalogue ranges against the inventory. |
| 2 | [Geometric conversion can reject a finite range](#2-geometric-conversion-can-reject-a-finite-range) | Test and document the intermediate power limit before binding real fields. |
| 3 | [Extended drive path rejected on MinGW](#3-windows-drive-paths) | Decide whether to support this spelling while keeping stream names invalid. |
| 3 | [Ambiguous ISO wording and older package counts](#4-documentation) | Limit the ISO statement to sizing and identify the inventory revision. |
| At first use | [Owner selection for manufacturer framing](#5-owner-selection-for-manufacturer-framing) | Choose an owner-specific callback or supply context to a shared rule. |

## Repository structure

Keep the present boundaries. The [core source list](../cmake/TEDSSources.cmake)
contains eight translation units. [Host file I/O](../examples/host/RawFile.cpp)
stays with the examples. The [optional adapter](../adapters/onewire/CMakeLists.txt)
links to the core in one direction. The [raw prefix](../src/Prefix.cpp)
uses bit access and Basic decoding directly. This fits D002, D060 and D061.
None of the findings requires moving files or changing the public codec API.

Build and release have different prerequisites. The core builds on its own.
Under D053, even a core-only [release](prompts/VERIFICATION.md#release-scope)
waits for the reviewed driver through stages 70 and 40. Keep that explicit
release condition separate from CMake dependencies.

## 1. Evidence checks miss two changes

**D062, R003, R011, R022.** The [evidence validator](../scripts/check_evidence.py)
includes selected files in each claim's digest. The following changes
left those digests unchanged. For each probe, start from the reviewed
revision, change just one file and leave the recorded digests alone.
Both `python scripts/check_repository.py` and `python scripts/check_promptset.py`
exited 0 in each case.

| Single change | Failures among the 11 CTest cases rerun after rebuilding (`-E teds_consumers`) |
| --- | --- |
| Exchange the two adjacent `uint8_t` members in [BasicTEDS.h](../include/TEDS/BasicTEDS.h) lines 14–15. | `teds_foundation`, `teds_reader`, `teds_boundaries`, `teds_region`, `teds_storage_routes`, `teds_inspector` |
| Change the fake's `maxTransfer` from 13 to 14 in [RegionOwner.h](../tests/RegionOwner.h) line 27. | `teds_region`, `teds_storage_routes` |

[BasicTEDS.cpp](../src/BasicTEDS.cpp) lines 40–44 construct `BasicRaw`
by position. The swap still compiles. The decoder then puts the 5-bit
letter and 6-bit number in the wrong members, as the fixed vector in
[test_foundation.cpp](../tests/test_foundation.cpp) lines 22–27 shows.
The letter becomes `0x2A`, too large to encode in five bits. All five
[coverage entries](../data/coverage.json) that list `BasicTEDS.cpp`
omit the layout header.

The second change allows 14-byte requests while [ReaderDevice.h](../tests/ReaderDevice.h)
line 40 still rejects anything above 13. Only the fixture changed.
[Stage 39](reports/prompt_39.md) line 48 and [stage 44](reports/prompt_44.md)
line 61 pin the two test source files. Neither digest covers the shared
fake. The [register](../data/evidence.json) records physical capture as
an open gap under `onewireeeprom-adapter`. It has no separate regression
claim for the simulated contract.

A comment change in [Region.cpp](../adapters/onewire/src/Region.cpp)
also passed the repository and prompt checks. As a control, a comment
change in `ReaderDevice.h` invalidated four claims that use `test_reader.cpp`.
The [validator](../scripts/check_evidence.py) explicitly pins that header
for this test.

**Preferred fix**

1. Add `include/TEDS/BasicTEDS.h` to the Basic, byte prefix, bit prefix,
   projection and inspector claims. Update the exact inspector and
   projection lists in the validator.
2. Add a project coverage entry and regression vector for the simulated
   region contract. Register the feature in `PROJECT_FEATURES`. Pin
   `test_region.cpp`, `RegionOwner.h` and `ReaderDevice.h`, and allow
   the adapter's exact `Region.h` and `Region.cpp` paths for this claim.
   Include the reader and mapper inputs exercised by the test. For
   `test_storage_routes.cpp`, also pin the test and its host file inputs.
   Keep the physical driver gap open.

**Acceptance.** In [the checker tests](../tests/test_repository.py), change
each input separately and assert that the affected claims go stale.
Restore the file and require a clean check. Rebuild and run CTest with
the adapter enabled. The probes concern drift detection. They leave past
test results intact and do not establish that CI would accept either change.

### Sensor budgets and Annex A ranges

**D007, D026, R005.** The [budget checker](../scripts/check_budgets.py)
checks all 19 IDs and public summary cells in the [catalogue](templates.md),
including dashes where the tutorial gives no maximum. It ignores the
adjacent Annex A ranges. For the [sensor budgets](teds-memory-budget.md)
it parses only bare numeric ID cells and expects totals only for sensors
with a tutorial maximum. Rows 26, 28, 29 and 43 start with an ID and a
colon and have no tutorial maximum. Their totals and free space go unchecked.

The recheck replaced each cell in turn with `000` in memory and counted
the changes that `check_budgets` reported.

| Changed column | Changes detected |
| --- | ---: |
| Catalogue public summary | 19 of 19 |
| Catalogue Annex A range or fixed width | 0 of 19 |
| Sensor record bits and rounded bytes | 12 of 16 |
| Sensor free whole bytes | 12 of 16 |

Template 28 has the largest single-sensor maximum in this inventory.
The Annex A listing gives 355 bits including the ID. The project follows
that listing over the 350 in summary Table A.5. Adding 64 Basic bits, two selector
bits and three ending bits gives 424 bits or 53 bytes. That leaves 71
and 443 whole bytes in the two profiles. All 19 catalogue ranges and
all 16 sensor totals and free-byte counts agree with the
[inventory](../data/templates-1451-4-2004.json).

In separate runs, changing only `424 / 53` to `423 / 52` in the
budget or `116–355` to `116–350` in the catalogue still gave exit 0 from
`python scripts/check_repository.py`. Changing the `33 | Bridge` sensor row from
`320 / 40` to `319 / 39` correctly failed.

**Preferred fix.** Parse both sensor tables by ID. Compare both catalogue
limits with the inventory, treating a single width as equal limits. Use
`annex_a_max_bits + 69` for every sensor budget and check both free-byte
counts. Keep `public_summary_max_bits` for the tutorial column. Require
one budget per sensor and add both Template 28 changes as negative tests.

## 2. Geometric conversion can reject a finite range

**D069.** This is a range limit of the internal synthetic scalar mechanism
on the tested binary64 host. [Scalar.cpp](../src/Scalar.cpp) lines 40–55
and 78–80 validate the last usable code before converting even the first
one. The calculation evaluates the power before multiplying by the start
value. For the field below,
`checkField`, `readScalar` on raw zero and `encodeReal` on the start
value all returned `OutOfRange`. The two conversions preserved the output.

```cpp
using namespace teds::scalar;
Field field{Format::Geometric, 9, 0, true, 0x1p-1022, 16.0};
```

The excluded code is 511. For codes 0 through 510 the exact values are
`2^(4*k - 1022)`. All 511 are normal binary64 numbers. The final value
is `2^1018`, but the intermediate `16^510 = 2^2040` overflows binary64.
Repeated multiplication from the start and direct exponent scaling
agreed for all 511 values. A ratio of 4 passed validation with the
other inputs unchanged. Rejection precedes D066 nearest-code selection.

**Preferred fix.** Cover this case on binary64 in [test_scalar.cpp](../tests/test_scalar.cpp)
and clarify the finite intermediate power requirement in the
[conversion limits](format-baseline.md#internal-scalar-limits). At
[stage 74](prompts/74_scalar-binding.md), distinguish this mechanism
limit from the range of each production field. Check the endpoint when
selecting each scale. If a reviewed field needs this range, scale the power
in bounded steps and require the first and last codes to round-trip.
Keep rejecting genuinely overflowing endpoints. No production template
has been shown to need this wider range.

## 3. Windows drive paths

**D072, D074, R025.** On the tested Windows MinGW build,
[RawFile.cpp](../examples/host/RawFile.cpp) lines 12–20 reject a colon
anywhere in `relative_path()`. For the ordinary spelling below the
relative part is `work\sample.bin`. For the extended spelling it is
`?\C:\work\sample.bin`, so the drive colon reaches the stream check.
Python read the same bytes through both spellings. The inspector accepted
only the first. The table uses `C:\work` as an example directory.

Use the ten bytes `11 00 00 00 00 00 00 00 64 00` and run
`teds_inspect inspect --source FILE --layout logical --edition Ieee1451_4_2004 --bits 74`.

| Spelling of FILE | Observed result |
| --- | --- |
| `C:\work\sample.bin` | Exit 0, template ID 25 |
| `\\?\C:\work\sample.bin` | Exit 2, `InvalidPath` |
| `C:\work\sample.bin:stream` | Exit 2, `InvalidPath` |

**Compatibility choice.** D072 and R025 do not require extended drive
paths. If supported, recognize the exact extended absolute drive prefix
and exempt only its drive colon. Keep rejecting stream suffixes under
both spellings. This probe exercised inspection only.

## 4. Documentation

**ISO wording (D039, D059).** The [sizing introduction at 5dc1200](https://github.com/janhavelka/TEDS/blob/5dc1200f020c52748a0adcc1ff298463268d8ffc/docs/teds-memory-budget.md#L5-L9)
calls the ISO reprint “identical”. That could refer to the sizing
assumptions. As a claim about the full publication, it conflicts with
[S060](audit-2026-12-16-standards.md) and the [catalogue](teds-standards-catalog.md),
which record a changed clause 2 reference and an additional informative
annex. Specify the shared template lengths and retain [paired tests](prompts/38_iso-mixed-mode.md)
before sharing operations. No sizing error was found.

**Package counts (D055, R024).** The [tooling plan](tooling-plan.md#archive-boundary)
says “at this baseline” without naming a revision. Its 44 files and nine
core headers match the parent of `9334de5`. That commit added
[Projection.h](../include/TEDS/Projection.h). At `5dc1200` the tracked
inventory and both manifests agree on 45 files and ten core headers.
Date the snapshot or refer to [package_inventory](../scripts/check_promptset.py),
[library.json](../library.json) and [idf_component.yml](../idf_component.yml).

## 5. Owner selection for manufacturer framing

**D052, D061, D071.** This is a design choice for
[selector binding](prompts/75_selector-binding.md) and
[manufacturer definitions](prompts/31_extensions-user-data.md).
For selector 1 the [framing rule](prompts/CONVENTIONS.md#template-interface)
needs the ID width for the manufacturer named in Basic. The public
[prefix reader](../src/Prefix.cpp) deliberately stops after that selector
at bit 66.

The [section loop](../src/Sections.h) accepts context. The descriptor
reader uses it for its own state. [Reader::dispatch](../src/Descriptor.cpp)
clears the owner before calling [Record::dispatch](../src/Descriptor.h).
Starting at bit 64, a single callback sees state zero and can read only
forward. Given identical tails, it cannot recover a difference in the
preceding Basic fields.

**The caller can already select a callback by owner.** A synthetic probe
used the same eight tail bits (`0xFD`, LSB first) with two Basic IDs.
After the two-bit selector, one rule read a one-bit ID and a three-bit
body. The other read a three-bit ID and a one-bit body. The bodies
started at bits 67 and 69. Both used a synthetic two-bit ending and
finished at bit 72 on measurement and replay. A third rule with unknown
width stopped before the ID at bit 66.

For a single table-driven callback, consider passing the decoded Basic
owner and an immutable width lookup at binding time. Keep Basic outside
the registry. These invented widths and endings demonstrate callback
selection only. No manufacturer definition was tested.

## Review and verification

The independent recheck used an export of `5dc1200` and restored each
changed file before the next probe. The unmodified export passed all
12 CTest cases. The 11 cases used for the two regression probes passed
again after restoration. Temporary host clients checked the scalar range,
path decomposition and owner selection. The sizing checks compared the
documents with the repository inventory.

The original audit in `7f429fc` reports three reviews covering the
portable runtime, host and adapter boundaries, and build and evidence
checks. A fourth reviewer checked the draft against the sources, arithmetic
and manifests without rerunning the builds. The original audit recorded
the following results at `5dc1200`.

- Windows x64, MinGW GCC 15.1.0, CMake 4.0.1, Ninja, Python 3.12.10.
  Fresh C++17 Release build with tests, examples and the optional adapter
  enabled, extensions, exceptions and RTTI disabled, and CI warning flags.
  All 12 CTest cases passed, including the four consumer configurations.
  The offline example reported 40 logical bytes and 84 free bytes.
- The pre-existing local build listed four tests. The
  [host runner](tooling-plan.md#host-entry-point) assumes an up-to-date
  build. Configure and build before using its results.
- The repository checker, prompt validation, repository regression tests
  and host runner tests passed on the unmodified source.
- Scope was local source review and host testing. No remote CI, target
  builds, physical devices, independent editor exchange or new standards
  verification. [Stage 35](reports/prompt_35.md) was blocked on a
  named container and [stage 55](reports/prompt_55.md) was partial.

To repeat the native checks from PowerShell, use a fresh build directory.
Rebuild after each isolated change and restore the original before the next.

```powershell
$flags = '-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti'
cmake -S . -B build-audit -G Ninja -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=$flags" `
    -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_EXAMPLES=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON
cmake --build build-audit --parallel 3
ctest --test-dir build-audit --output-on-failure --no-tests=error
python scripts/check_repository.py
```
