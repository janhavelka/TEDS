# Prompt 78 — Build the campaign runner and read-only fixture firmware

| Field | Value |
| --- | --- |
| Stage | 78 |
| Status | PARTIAL |
| Revision | 2f3709d2945439cb6f2db5bb93d3ebf191a3b775 |
| Outputs | `bench-runner` |
| Checks | PASS |
| Classes | source-review, host-test |
| Driver | 3085b322077fffb498471c98f0ff61a98af99f34 |

## Evidence

### Phase b, 2026-12-29

Passing results cover the offline plan, declaration checks and ordinary
capture rehearsal in the working changes over the synchronized base
above. The runner has no live backend. No board, physical observation,
reader exchange or template result enters a campaign report.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_bench_observation.cpp", "sha256": "bae128c8131a0b5358f3710fba212d55809063c76d50642ebf9ae56951e4b70b"}
}
~~~

### Source checks

[39](prompt_39.md) at `d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972`
is the sole prerequisite. Compared Region.cpp, Region.h, RegionOwner.h
and test_region.cpp. Only namespace documentation changed in those
files. The region test digest still matches. No alternative or template
selection required. The [ordinary reader](prompt_40.md) and its test
match `ea347de`. The stage 40 regression still uses the [stage 15](prompt_15.md)
precision-1 Template 33 decode at `f019370f63e6f15aa50d5c725ae58e992cfd3c76`.
The worksheet and generator match. `python -B tests/check_bridge_vectors.py`
passed all 414 combinations, limits and negative cases. No new bench
decode handoff.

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
and an absolute provider export P. That recipe passed 3/3 in a fresh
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

## Next action

Continue phase b with bounded capture and independent-reader import,
immutable per-case evidence, association and raw, logical and decoded
comparisons. Exercise swapped and repeated identities, missing or reordered
regions and exact template handoffs. Connect attended holds to a fake
transport before any live implementation. The fixture declaration and
C++ rehearsal currently run separately. No production authorization
mechanism, board configurations, qualified firmware or live access.

Stage 40 still needs a compatible reviewed driver for ESP. Case 65
needs 37, 68 and driver-multi. Registers require 36, 72 and driver-register.
Keep 63 disabled through 79. Require the tagged driver, actual board
inputs, named reader, measurements, freeze and subset review separately.
The wrapper owns Git writes, synchronization and acceptance. Remote CI is
deferred to promptset end. Stage 67 and release gates remain open.
