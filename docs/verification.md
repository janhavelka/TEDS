# Verification and conformance

See [test provenance](../tests/README.md) for the current fixtures and
[verification commands](prompts/VERIFICATION.md) to reproduce the checks.

## Evidence levels

| Level | Record required |
| --- | --- |
| Planned | Source, edition, intended feature and missing information |
| Implemented | Reviewed code and explicit public behavior |
| Host verified | Fixed independent expected values, boundary/failure cases and exact test result |
| Target built | Selected SDK, toolchain, product, library revision and result |
| Physically qualified | Exact part, board, electrical mode, voltage, timing, cable and actual measurements |
| Interoperable | Named external reader/editor/version, exact image and exchange evidence |
| Conformance | Named standard edition and applicable normative requirements with evidence and exclusions |

Tests use fixed synthetic patterns, arithmetic from public bit diagrams and
a [worked vendor prefix](../tests/test_boundaries.cpp). The vendor example
covers 74 bits only. Two [independent DS2430A images](reports/inputs/ds2430a-v1.md)
cover offline register mapping. Other layouts need their own evidence.
Test output preservation on failure, truncated buffers, invalid widths,
capacity limits, arithmetic overflow and checksum failures. Codec tests
must include independent inputs, every selector branch, variable array limits,
numeric precision, unsupported units, malformed input, lossless preservation
and cross-edition rejection. An encoder/decoder round trip alone can hide a
common mistake.

[Reader tests](../tests/test_reader.cpp) cover selected pages, injected
read failures, cross-edition refusal and raw first IDs. The
[external host builds](../tests/consumers.cmake) use four dependency modes.
See the [conformance process](standards-and-conformance.md) for the
additional evidence required for each claim.

## Offline prefix comparison

The [boundary suite](../tests/test_boundaries.cpp) passes the same ten
logical bytes to `checkWorkedExtent` from RAM, a two-transfer snapshot
and a checked page. Each path uses an explicit bit limit. The five raw
Basic fields agree at all three limits.

| Meaningful bits | Expected prefix result |
| ---: | --- |
| 64 | `BasicOnly`, 64 bits consumed |
| 73 | `Truncated` at bit 66, field 6. Every prior output field survives. |
| 74 | `StandardTemplate`, selector 0, ID 25, 74 bits consumed |

The capture needs no edition. On the same snapshot both raw readers reject
`Ieee1451_0_2024` and accept `Iso21451_4_2010` and `Ieee1451_4_2004`
at 74 bits without another read. Separate [paired inputs](reports/inputs/iso-mixed-v1.md)
test each edition as an independent origin. The [fixture calculation](../tests/README.md#boundary-and-independent-checks)
covers a synthetic page and a partial prefix. No template body is decoded.

[File tests](../tests/test_raw_file.cpp) repeat those three limits from
a saved logical file and map a two-page file with a 74-bit limit. They
compare full exports to the input literals, including padding, a damaged
last page and an opaque fragment. These checks cover raw file handling.
The [virtual file gap](../data/coverage.json) still needs a named
specification and independent sample.

## Complete sensor records

The [sensor tests](../tests/README.md#first-three-sensors) compare
independent bytes, fields and lengths for IEEE 1451.4-2004 Templates
30, 31 and 33. Run the [three examples](../examples/README.md) to
exercise the individual APIs. The same bytes still stop at bit 74 in
the prefix inspector. See [the audit](reports/prompt_67.md) for omitted
definitions, failed writes and outstanding editor checks.

[Stage 25](reports/prompt_25.md) adds the [resistance and divider
checks](../tests/README.md#resistance-and-divider). Run the two
[examples](../examples/README.md#resistance-and-divider) separately
and check their link maps in the installed consumer suite.

[Stage 26](reports/prompt_26.md) adds the [displacement and strain
checks](../tests/README.md#displacement-and-strain). Run the two
[clients](../examples/README.md#displacement-and-strain) independently
and check that each links only the selected definition.

[Stage 27](reports/prompt_27.md) checks the three [temperature
definitions](../tests/README.md#temperature) alone, in pairs and with
missing bodies. Run `ctest --test-dir build -R teds_consumers
--output-on-failure --no-tests=error` to check the installed thermocouple,
RTD and thermistor clients and their link maps on GNU-compatible hosts.

## Calibration tables

Run `python -B tests/check_calibration_table_vectors.py` to reproduce
the independent [Template 40 worksheet](reports/inputs/calibration-table-40-v1.md).
The native `teds_calibration_table_40` test checks both domains alone and
after a voltage sensor. The [isolated example](../examples/README.md#calibration-table)
uses 159 bits for two points. See [stage 19](reports/prompt_19.md) for
the tested revision, malformed inputs and target link checks.

Run `python -B tests/check_polynomial_vectors.py` for the
[Template 41 worksheet](reports/inputs/polynomial-41-v1.md).
The registered `teds_polynomial_41` caller checks isolated and paired
records, omitted definitions, count limits and exact field cuts.
The [isolated example](../examples/README.md#polynomial-calibration)
uses 243 bits for two segments and three terms. See [stage 20](reports/prompt_20.md#phase-d-acceptance)
for the tested revision and pending handoffs.

Run `python -B tests/check_frequency_vectors.py` for the
[Template 42 worksheet](reports/inputs/frequency-response-42-v1.md).
The registered `teds_frequency_42` caller checks both directions,
truncation, point limits and the following unaligned section.
The [example](../examples/README.md#frequency-response) uses 156 bits.
See [stage 21](reports/prompt_21.md#phase-d-acceptance) for the tested
revision and [pending handoffs](reports/prompt_21.md#next-action).

## Standalone build evidence

The [embedded comparison](reports/embedded-resources.md) records local
ESP-IDF links for S2, S3, P4 and S31, Arduino S3 and the native checks.
The [shared client](../examples/consumer/src/InspectExample.h) repeats
the three bit limits above with synthetic ID 37. Only the separate
[array probe](../tests/test_embedded.cpp) enables descriptor dispatch.
See [stage 57](reports/prompt_57.md) for the tested source and limits.

All six jobs passed on the [reviewed foundation](https://github.com/janhavelka/TEDS/commit/00445b8364d636f5eb38e5ef9bd342769850f352)
in [run 50481912984](https://github.com/janhavelka/TEDS/actions/runs/50481912984).
Use the [workflow](https://github.com/janhavelka/TEDS/actions/workflows/ci.yml) for the exact revision under review.

| Job | Verified result |
| --- | --- |
| [Native](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650628) | GCC 13.3, 4/4 CTest tests, 3/3 with address and undefined behavior sanitizers, offline example, repository checks and 778 promptset cases |
| [32-bit](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650869) | GCC multilib, four-byte `std::size_t`, 4/4 tests |
| [Clang](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650817) | Clang 18.1.3, 4/4 tests |
| [API documentation](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650840) | Doxygen and Graphviz with warnings treated as errors |
| [PlatformIO](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650827) | Core 6.1.19, 32 archive members, isolated native client and Arduino ESP32-S3 build from the checkout |
| [ESP-IDF](https://github.com/janhavelka/TEDS/actions/runs/50481912984/job/155765650927) | ESP-IDF 6.1.1, component manager 3.1.3, 32 archive members and isolated ESP32-S2, S3, P4 and S31 builds from the component |

No board was flashed. The raw firmware examples use synthetic inputs with
known first IDs and incomplete bodies. Product qualification and independent
reader evidence remain [open](open-questions.md).
