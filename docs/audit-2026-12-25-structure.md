# TEDS structure and decision audit

Reviewed `5dc1200f020c52748a0adcc1ff298463268d8ffc` on 2026-12-25.
This is a repository review outside the numbered stages. All locations
refer to that revision. The recommendations below leave the
[accepted decisions](decisions.md) and [stage ledger](prompts/PROGRESS.md)
unchanged.

**Fix the evidence checks first.** In two separate copies of the repository,
a single change broke native tests without triggering a stale evidence
warning. The unmodified checkout passed all 12 native tests. No blocking
fault surfaced in the public raw reader under the documented buffer and
owner contracts.

| Priority | Finding | Preferred action |
| --- | --- | --- |
| 1 | [Missing inputs to evidence checks](#1-evidence-can-stay-current-after-a-regression) | Pin the Basic layout and the simulated region contract in the existing register. |
| 1 | [Four sensor budgets escape validation](#four-sensor-budgets-escape-validation) | Calculate all 16 from the existing Annex A inventory. |
| 2 | [Geometric conversion rejects a finite range](#2-geometric-conversion-can-reject-a-finite-range) | Test and document the limit before binding real fields. |
| 3 | [Extended Windows paths fail](#3-windows-drive-paths) | Recognize the extended drive prefix and keep stream names invalid. |
| 3 | [Two documents disagree with their sources](#4-documentation-conflicts) | Narrow the ISO statement and remove the duplicated inventory totals. |
| At first use | [Framing lacks owner input](#5-manufacturer-framing-needs-owner-input) | Pass immutable context to the existing dispatch function. |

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

## 1. Evidence can stay current after a regression

**D062, R003, R011, R022.** `python scripts/check_repository.py` hashes
the files listed for a claim. It cannot detect drift in an omitted file.
Each probe started from an unmodified disposable copy. No evidence
digests were refreshed.

| Single change | Repository checker | Native result after rebuilding |
| --- | --- | --- |
| Exchange the two adjacent `uint8_t` members at [BasicTEDS.h](../include/TEDS/BasicTEDS.h) lines 14–15. | Exit 0 | `teds_foundation` fails the independent raw field values and encoding checks. |
| Change the fake's `maxTransfer` from 13 to 14 in [RegionOwner.h](../tests/RegionOwner.h) line 27. | Exit 0 | Both `teds_region` and `teds_storage_routes` fail. |

[BasicTEDS.cpp](../src/BasicTEDS.cpp) lines 40–44 construct `BasicRaw`
by position. The swap still compiles. The decoder then puts the 5-bit
letter and 6-bit number in the wrong members, as the fixed vector in
[test_foundation.cpp](../tests/test_foundation.cpp) lines 22–27 shows.
None of the [implementation lists](../data/coverage.json) includes the
layout header.

The fake asks for more than [ReaderDevice.h](../tests/ReaderDevice.h)
line 40 permits. [Stage 39](reports/prompt_39.md) line 48 and
[stage 44](reports/prompt_44.md) line 61 pin the two test programs.
Neither pin includes their shared fake. A comment change in
[Region.cpp](../adapters/onewire/src/Region.cpp) also passed the repository
and prompt checks. As a control, a comment change in `ReaderDevice.h` invalidated
four reader claims. The [validator](../scripts/check_evidence.py) lines
413–450 already handles that dependency explicitly.

**Preferred fix**

1. Add `include/TEDS/BasicTEDS.h` to the Basic, byte prefix, bit prefix,
   projection and inspector claims. Update the exact inspector and
   projection lists in the validator.
2. Register a separate `region-contract` claim under `PROJECT_FEATURES`.
   Use `test_region.cpp` as its primary test. Pin `test_storage_routes.cpp`,
   `RegionOwner.h` and `ReaderDevice.h` as additional test inputs. Allow
   the adapter's exact `Region.h` and `Region.cpp` paths for this claim.
   Keep the physical driver gap open. The existing checker can handle
   these explicit dependencies without a dependency scanner.

**Acceptance.** In [the checker tests](../tests/test_repository.py), change
each input separately and assert that the affected claims go stale.
Restore the file and require a clean check. Run the three native cases as
well. These probes show a gap in drift detection. They do not invalidate
past test runs or show that the full CI suite would accept broken code.

### Four sensor budgets escape validation

**D007, D026, R005.** [The budget checker](../scripts/check_budgets.py)
lines 8–15 and 23–39 accepts only a bare numeric first cell and skips
entries with no tutorial maximum. The [four extra rows](teds-memory-budget.md)
at lines 165–168 start with an ID and a colon. Templates 26, 28, 29 and
43 disappear from both sides of the comparison. The checker also reads
only the public summary column of [the template table](templates.md).

Template 28 is the largest sensor case. The project chose 355 bits over
the conflicting 350 in the summary. Adding 64 Basic bits, two selector
bits and three ending bits gives 424 bits or 53 bytes. All 16 current
sensor totals and free-byte counts match the
[inventory](../data/templates-1451-4-2004.json).

In separate copies, changing only `424 / 53` to `423 / 52` in the
budget or `116–355` to `116–350` in the catalogue still gave exit 0 from
`python scripts/check_repository.py`. Changing the bridge row from
`320 / 40` to `319 / 39` correctly failed.

**Preferred fix.** Give every sensor row a numeric ID cell. Compare both
Annex A limits with the inventory and use `annex_a_max_bits + 69` for
every sensor budget. Keep `public_summary_max_bits` for the tutorial
column only. Require exactly 16 unique sensor rows and add both
Template 28 changes as negative tests.

## 2. Geometric conversion can reject a finite range

**D066, D069.** This affects the internal synthetic scalar mechanism.
[Scalar.cpp](../src/Scalar.cpp) lines 40–55 and 78–80 evaluate the
power before multiplying by the start value. For the field below,
`checkField`, `readScalar` on raw zero and `encodeReal` on the start
value all returned `OutOfRange`. The two conversions preserved the output.

```cpp
using namespace teds::scalar;
Field field{Format::Geometric, 9, 0, true, 0x1p-1022, 16.0};
```

The excluded code is 511. For codes 0 through 510 the exact values are
`2^(4*k - 1022)`. All 511 are normal binary64 numbers. The final value
is `2^1018`, but the intermediate `16^510` overflows. Two independent
checks used repeated multiplication and direct exponent scaling. A ratio
of 4 passed validation with the other inputs unchanged.

**Preferred fix.** Add this case to [test_scalar.cpp](../tests/test_scalar.cpp)
and state the finite intermediate power requirement in the
[conversion limits](format-baseline.md#internal-scalar-limits). Before
[stage 74](prompts/74_scalar-binding.md), check the endpoint of every
selected scale. If a reviewed field needs this range, scale the power
in bounded steps and require the first and last codes to round-trip.
Keep rejecting genuinely overflowing endpoints. No production template
has been shown to need this wider range.

## 3. Windows drive paths

**D072, R025.** On MinGW, [RawFile.cpp](../examples/host/RawFile.cpp)
lines 12–20 reject a colon anywhere in the relative path. The drive
colon of an extended path reaches that check. Python read the same bytes
through both spellings. The inspector accepted only the first.
The table uses `C:\work` as an example directory.

Use the ten bytes `11 00 00 00 00 00 00 00 64 00` and run
`teds_inspect inspect --source FILE --layout logical --edition Ieee1451_4_2004 --bits 74`.

| Spelling of FILE | Observed result |
| --- | --- |
| `C:\work\sample.bin` | Exit 0, template ID 25 |
| `\\?\C:\work\sample.bin` | Exit 2, `InvalidPath` |

**Preferred fix.** For an extended absolute drive path, skip only its
drive colon when checking for alternate streams. Test ordinary and
extended paths to the same file and keep rejecting `sample.bin:stream`.
This is a path compatibility limit. Neither data corruption nor an
overwrite was observed.

## 4. Documentation conflicts

| Decision | Conflicting evidence | Preferred correction |
| --- | --- | --- |
| D039, D059 | [Memory budget](teds-memory-budget.md) lines 5–9 calls the ISO reprint identical. The [catalogue](teds-standards-catalog.md) line 77 records a changed clause 2 reference and an extra annex. | Limit the statement to the sizing calculations. Keep [paired tests](prompts/38_iso-mixed-mode.md) as the condition for sharing operations. No sizing error was established. |
| D055, R024 | [Tooling plan](tooling-plan.md) lines 104–116 lists 44 files and nine core headers. The index-derived inventory and both manifests agree on 45 files and ten core headers. [Projection.h](../include/TEDS/Projection.h) entered both manifests in `9334de5`. | Point to [the inventory function](../scripts/check_promptset.py) and the two manifests for current counts. Keep historical totals in dated reports. The current allowlists agree. |

## 5. Manufacturer framing needs owner input

**D052, D061, D071.** This is a future integration constraint. The
[framing contract](prompts/CONVENTIONS.md#template-interface) gives
framing responsibility for owner changes and ID widths. With a record
starting after Basic at bit 64, two manufacturers can present the same
tail and require different ID widths for selector 1.

[Dispatch and Record](../src/Descriptor.h) lines 117–129 provide no
per-record context to that rule. [Reader::dispatch](../src/Descriptor.cpp)
lines 321–332 resets the owner before each call. The [section loop](../src/Sections.cpp)
lines 26–39 starts in state zero and reads forward. A single reusable
rule seeing the same state and tail cannot distinguish those two inputs.

**Preferred fix at binding time.** Pass the decoded Basic owner and
a borrowed immutable width lookup through the existing record and
dispatch call. Keep Basic outside the registry. Test two distinct widths
on the same tail, stop before an unknown width, and require identical
positions on measurement and replay. No new parser or global state is
needed. The current synthetic tests require no manufacturer binding.

## Review and verification

Three independent reviews covered the portable runtime, the host and
adapter boundaries, and the build and evidence checks. I reproduced
the failures in isolated copies and checked the framing inputs. A fourth
reviewer checked the draft against the sources, arithmetic and manifests.
That final review did not rerun the builds.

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
  verification. [Stage 35](reports/prompt_35.md) remains blocked on a
  named container and [stage 55](reports/prompt_55.md) remains partial.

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
