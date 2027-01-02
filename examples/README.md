# Consumer builds

The [basic example](host/basic.cpp) decodes synthetic fields and budgets a
bridge image. The [consumer](consumer/src/main.cpp) runs the same
[inspection](consumer/src/InspectExample.h) from RAM and through a
bounded callback on native, Arduino and [ESP-IDF](esp-idf/main/main.cpp).
All examples are offline. Run the CMake commands from the checkout or
unpacked package root. The distribution checks need a Git checkout.

The [bench rehearsal](onewire-bench/README.md) checks offline fixture
declarations and exercises the optional reader on a simulated bus.
Use the source checkout and the reviewed driver export for these tests.

From a source checkout, run the [Python parser example](https://github.com/janhavelka/TEDS/blob/main/docs/tdl.md)
to list Loom and Reed from the same user file. The
[compiler example](https://github.com/janhavelka/TEDS/blob/main/docs/tdl.md#compiling-isolated-user-bodies)
checks that file against its pinned digest and emits only Loom. Its
output is `True False`. To exercise the generated tables after building
the native tests, run `ctest --test-dir build -R teds_tdl --output-on-failure --no-tests=error`.
These tests supply the user ID framing. The packaged examples cannot
load TDL files. The public prefix reader and offline inspector stop at
[user code 16382](#user-slices) after 14 bits and leave the rest opaque.

For each sensor example select `Ieee1451_4_2004` and measure before
writing. Initialize two disjoint byte arrays for scratch and destination.
Pass the same bit limit to encode and decode. A fresh write clears the
user area up to that limit and preserves higher bits. On failure discard
scratch. The destination stays unchanged. Keep the original for exact
export, including unknown codes and nonfinite values.

The [RV32 simulation at bf27959](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_17.md#distribution-and-targets)
measured stack drops through entry to the print call of 9,568 bytes for
voltage, 9,168 for current and 9,152 for bridge. These include the caller.
Measure your own build before choosing a firmware task stack.

## Selecting the raw edition

The [basic example](host/basic.cpp) makes two independent calls. With
`Ieee1451_4_2004`, it reads the raw fields and reports 84 free bytes.
In a copy of the example, change only the edition to `Iso21451_4_2010`.
The same eight bytes give the same model, serial and Chr5 code. The
second call, `planPagedStorage`, returns `UnsupportedEdition`, so the
example exits with code 1 before printing a capacity.

For an ISO capture, keep the edition and meaningful bit count with the
original bytes. Use `decodePagedImage` for complete ordinary pages and
pass the resulting logical bytes and bit count to `inspectPrefixBits`.
At a standard template ID the reader stops after 74 bits. Preserve the
remaining bits even if the ID names a familiar sensor. Both editions
also support `encodeBasicRaw` and `encodePagedImage`.

The [offline inspector](#offline-inspector), [firmware projection](#bounded-firmware-inspection)
and [port snapshots](#port-snapshots) do not interpret ISO captures.
Never switch the tag to make a rejected operation succeed.

## Microphones

Enable `TEDS_BUILD_EXAMPLES` and run each sensor example separately.

```sh
cmake --build build --config Release --target teds_microphone27_example teds_preamplifier28_example teds_capacitive29_example
./build/teds_microphone27_example
./build/teds_preamplifier28_example
./build/teds_capacitive29_example
```

- The [built-in preamplifier](host/microphone27.cpp) stores sensitivity
  in V/Pa and a separate negative sign. Its 243 bits include both test
  loss and corrected response data. A present `MicrophoneTest{}` keeps
  the ten-bit field with an excluded loss. Omitting the test removes
  ten bits. Omitting transfer removes another 60.
- The [standalone preamplifier](host/preamplifier28.cpp) stores a signed
  gain of −1.25 dB and a reference pressure of 101500 Pa in 185 bits.
  Supply input capacitance in femtofarads.
- The [capacitive microphone](host/capacitive29.cpp) takes 191 bits.
  Supply active capacitance in femtofarads and stray capacitance in
  farads. The example displays both in picofarads.

These calls take ordinary Basic identity and one IEEE 1451.4-2004 body.
Keep input bytes alive and unchanged while borrowing `original`.
For example, pass the capacitive image with a limit of 190 bits to
`decodeCapacitive29`. It returns `Truncated` and leaves the previous
record unchanged. At 191 bits the example has a complete 114-bit body
and three closing bits. The prefix inspector stops at bit 74 in both cases.

Polarization code 3 decodes as `MicrophonePolarization::Unknown`.
Keep the original for exact export. A fresh write with that value returns
`OutOfRange` at bit 90 on Template 29 or bit 99 on fixed Template 27.
Programmable settings on 27 and 28 and embedded identities on 28 still
stop the typed decoder with `UnsupportedContent`.

## Acceleration and force

With `TEDS_BUILD_EXAMPLES=ON`, build each example separately.

```sh
cmake --build build --config Release --target teds_iepe25_example teds_amplifier26_example teds_amplifier43_example
./build/teds_iepe25_example
./build/teds_amplifier26_example
./build/teds_amplifier43_example
```

The [IEPE example](host/iepe25.cpp) writes a force sensor with transfer
data in 230 bits. To try acceleration, replace the force assignment
with `sensor.sensor = IepeAcceleration{0.002};`. Keep the transfer data
and the measurement call. Omitting stiffness and mass below the gauge
reduces the record to 218 bits. Replace the three lines after the
`decodeIepe25` call to check the acceleration value in V/(m/s²).

```cpp
const auto* accel = std::get_if<IepeAcceleration>(&record.values.sensor);
if (!accel || !accel->voltsPerMetrePerSecondSquared || !record.values.transfer || bits != 218) return 4;
std::printf("IEPE acceleration, %.6g V/(m/s^2), %zu bits\n",
            *accel->voltsPerMetrePerSecondSquared, record.requiredBits);
```

The [26 example](host/amplifier26.cpp) and [43 example](host/amplifier43.cpp)
write fixed gain and phase without an attached sensor in 181 and 180
bits respectively. The printed V/C values reflect two different gain
scales. Check the returned template ID before reusing a value. None
of these examples supports programmable settings or performs unit
conversion. Keep the input bytes alive while using the decoded original.

For an ordinary Basic identity followed by one of these templates,
the typed decoders return `UnsupportedContent` at bit 78 for a
programmable sensor or amplifier alone, or at bit 89 for an amplifier
with an attached transducer. These offsets identify the first unresolved
field. Keep the original bytes and stop there. The offline inspector
reads only through the template ID at bit 74.

## Thermistor

With `TEDS_BUILD_EXAMPLES=ON`, run the [thermistor example](host/thermistor.cpp).

```sh
cmake --build build --config Release --target teds_thermistor_example
./build/teds_thermistor_example
```

The example uses a synthetic identity and three Steinhart–Hart
coefficients. It requests 33094 Ω at 0 °C and 0.00174 W/°C for
self-heating. The 332-bit record reads back as 33093.96 Ω and
0.0017411 W/°C at the displayed precision. See the
[Template 38 scales](https://github.com/janhavelka/TEDS/blob/main/docs/templates.md#thermistor).

## RTD

With `TEDS_BUILD_EXAMPLES=ON`, build and run the [RTD example](host/rtd.cpp).

```sh
cmake --build build --config Release --target teds_rtd_example
./build/teds_rtd_example
```

The example writes a 100 Ω reference with the 0.003851 curve and reads
the assigned A coefficient from the 204-bit record. It uses a synthetic
identity. See [Template 37](https://github.com/janhavelka/TEDS/blob/main/docs/templates.md#rtd)
for stored choices.

## Thermocouple

With `TEDS_BUILD_EXAMPLES=ON`, run the [Type K example](host/thermocouple.cpp).

~~~sh
cmake --build build --config Release --target teds_thermocouple_example
./build/teds_thermocouple_example
~~~

The synthetic record uses 190 bits in 24 bytes. Its −55 to 910 °C
limits and −0.004 to 0.037 V outputs are independent example fields.
`ColdJunction::External` leaves compensation to the reader. Choose
`ColdJunction::SensorZeroC` only for a sensor supplying that reference.
Neither choice evaluates a curve.

## Displacement and strain

With `TEDS_BUILD_EXAMPLES=ON`, build and run each sensor independently.

~~~sh
cmake --build build --config Release --target teds_transformer_example teds_strain_example
./build/teds_transformer_example
./build/teds_strain_example
~~~

The [rotary transformer](host/transformer.cpp) stores degrees and a
compact V/V span. Its 286-bit record includes Basic and closure.
To try linear travel, assign `LinearTravel{LinearUnit::Millimetre, -5, 5}`
to `sensor.travel`. Read it back with `std::get_if<LinearTravel>(&v.travel)`
and change the SI label from `rad` to `m`. The maximum is 5 mm (0.005 m).
For `TransformerRatio::Precision::Single`, increase **both** `scratch`
and `image` to 41 bytes. The record then uses 328 bits.

The [strain gauge](host/strain.cpp) uses 306 bits. A stored zero offset
remains present. Calling `sensor.offset.reset()` requests an excluded
offset in the same slot. To test that case, change the last failure
condition from `!v.offset` to `v.offset`. Replace `offset %g V/V` with
`offset excluded` and remove the final `*v.offset` argument from
`printf`. The gauge factor is quantized. No code here applies a
correction or establishes how the sensor is wired.

## Resistance and divider

Build each caller separately from the package root.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_resistance_example teds_divider_example
./build/teds_resistance_example
./build/teds_divider_example
~~~

The [resistance example](host/resistance.cpp) describes 0 to 100 Pa
with 10 to 1000 ohms in 10-ohm steps. It needs 241 bits. The
[divider example](host/divider.cpp) uses 0.1 to 0.9 V/V over the same
pressure range. It needs 289 bits. Use `FullDivider{}` for an assigned
0 to 1 V/V pair in 249 bits. To print those limits, use
`FullDivider::minimum` and `FullDivider::maximum` in that branch.
An explicit `DividerRatio{0, 1}` still needs 289 bits. The excitation
fields describe the sensor. The application controls the supply.

Code 3 has different meanings in these two records. A resistance
mapping of 3 supports both reading and writing. A divider excitation
of 3 is unknown. Keep the borrowed original for exact export.
A fresh divider write requires excitation 0, 1 or 2.

To inspect either record, save its logical bytes and pass the exact
bit count to the [offline inspector](#offline-inspector). It reports
the template ID and stops at bit 74. Use `decodeResistance32` or
`decodeDivider39` to validate the body and closure.

## Frequency response

Build the [two-point frequency response example](host/frequency.cpp)
from the package root.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_frequency_example
./build/teds_frequency_example
~~~

The example measures 156 bits and uses two 20-byte buffers. The second
point requests 1000 Hz and −0.25% deviation from nominal. Frequency
code 16068 decodes to about 999.999660 Hz. Keep both raw codes for
unchanged export. A missing optional excludes only that coordinate.

Pass the same point limit to `frequency42WorkspaceBytes` and
`decodeFrequency42`. Lowering the limit to one gives `LimitExceeded`
at the count, bit 74. Keeping the limit at two but providing only
one output slot gives `BufferTooSmall`. Both failures preserve the
result and point array. An empty response cannot be applied.

## Polynomial calibration

Build the [segmented polynomial example](host/polynomial.cpp) from the
package root.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_polynomial_example
./build/teds_polynomial_example
~~~

Two segments share a flat array of three terms. The first takes one
and the second takes two. The second start rounds from 50% to 49.9995%
of the physical span. The example writes 243 meaningful bits in 31 bytes.

~~~text
d2 c4 f9 16 b5 3a b5 94 a4 14 00 00 01 21 00 00
f0 4f f8 13 00 01 00 00 7d 83 00 00 00 40 07
~~~

With `--layout logical --edition Ieee1451_4_2004 --bits 243 --synthetic`,
the [offline inspector](#offline-inspector) reports ID 41, stops at bit 74
and leaves 169 bits uninspected (exit 4). Shorten the limit to 242 and
the prefix still reads the same. [decodePolynomial41](../include/TEDS/Polynomial41.h)
reports `Truncated` at bit 242 because the last closure bit is missing.

Use `polynomial41WorkspaceBytes` with limits of two segments, two terms
per segment and three terms overall. Keep this workspace separate from
the inputs and outputs. To try a smaller limit, keep the full workspace
and change only the limits passed to the decoder.

| Limits (segments, terms per segment, total terms) | Result for all 243 bits |
| --- | --- |
| `{2, 2, 3}` | Success. The second segment starts at term index 1. |
| `{1, 2, 3}` | `LimitExceeded` at the segment count, bit 75 |
| `{2, 1, 3}` | `LimitExceeded` at the second term count, bit 155 |
| `{2, 2, 2}` | `LimitExceeded` at bit 155 because only one term remains in the total budget |

The public decoder expects an isolated polynomial after Basic. It leaves
the result and both output arrays unchanged on failure. Keep the original
image for lossless export. No correction is evaluated.

## Calibration table

Build the [two-point example](host/calibration.cpp) from the package root.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_calibration_example
./build/teds_calibration_example
~~~

Use the Release subdirectory on multi-configuration builds. Expect 159 bits
through closure. The second request at 100% of physical span rounds to
99.99927%. Its electrical deviation is −0.0200%. The example describes
a table in isolation and establishes no association with a sensor.

The example produces the 20 bytes below, with 159 meaningful bits.

~~~text
d2 c4 f9 16 b5 3a b5 94 a0 14 00 00 00 09 bd a7 7f bc a0 77
~~~

With `--layout logical --edition Ieee1451_4_2004 --bits 159 --synthetic`,
the [offline inspector](#offline-inspector) reports ID 40, stops at bit 74
and leaves 85 bits uninspected. Those remaining bits cause exit 4.
With `--bits 74` the prefix consumes the entire selection and exits 0.
Both results report `partial: true`. Use `decodeCalibration40` to check
the table itself. The public decoder expects the table first after Basic.
A voltage record followed by a table starts with ID 30 and requires both
definitions in the internal traversal.

For the same two points, pass 155 valid bits to `encodeCalibration40`
to exercise a short write. The last deviation starts at bit 135 and
needs 21 bits. Expect `BufferTooSmall` there and an unchanged destination.
At 158 bits the final closure bit is missing. In both cases the writer
checks capacity before reading either point.

Ask [calibration40WorkspaceBytes](../include/TEDS/Calibration40.h) for the
workspace needed for your point limit. Keep this array separate from the
point arrays, staging bytes and output. Reuse it between calls. For an
unknown count, budget up to 127 points or reject tables above your own
capacity. A zero count reads as empty and must never be applied. Use the
original image for unchanged export. Fresh writes need at least one pair.

## Voltage-output sensor

Run the [C++17 example](host/voltage.cpp) with a synthetic identity.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_voltage_example
./build/teds_voltage_example
~~~

For a multi-configuration generator use the Release subdirectory. Expect
a 203-bit body and 280 bits through closure. Pressure runs from −1000 to
1000 Pa and output from −2.5 to 2.5 V. The example uses 20 mV steps
and a 5 V DC supply. It never sets an ADC range or powers a sensor.

In [Voltage30Values](../include/TEDS/Voltage30.h), choose the span
explicitly. For example, both `ZeroToTenVolts{}` and `VoltageSingle{0, 10}`
describe 0 to 10 V. The latter always stores 64 more bits. Empty
`supply` omits all five excitation properties and saves 35 bits.
Retain the input for exact export. The decoder uses stack storage for
122 scratch entries and up to 23 properties. Measure the complete call
path before using this example on an embedded task.

## Current-loop sensor

Build the [offline example](host/current_loop.cpp) with C++17.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_current_loop_example
./build/teds_current_loop_example
~~~

For a multi-configuration generator use the Release subdirectory. Expect
a 150-bit body and 227 bits through closure. Physical pressure spans
0 to 1000 Pa. The output spans 4 to 20 mA. The example uses a synthetic
identity and reports metadata only.

Select both alternatives explicitly in [CurrentLoop31Values](../include/TEDS/CurrentLoop31.h).
For example, set `span = AmpereSpan{0.004, 0.020}` to **store** two
binary32 values in amperes. That adds 64 bits even for this same
nominal span. Set `supply = ExternalSupply{5, 2.5, 10, 0, 1e-6}`
for a nominal 5 V DC supply and 1 µA draw. This adds 16 bits. Check the
returned alternatives with `std::get_if` before using their units.
Keep the borrowed input live and unchanged. The offline decoder uses
stack storage for 118 scratch entries and up to 21 properties.

## Bridge load cell

Build the [offline example](host/bridge.cpp) from the package or checkout.

~~~sh
cmake -S . -B build -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target teds_bridge_example
./build/teds_bridge_example
~~~

For multi-configuration builds run the executable in the Release subdirectory.
The worksheet cell uses a synthetic Basic identity, newtons, a full bridge and
25 nV/V steps. Expect 217 body bits and 294 bits through closure. Full scale
is 1000 N at 0.002000025 V/V. The record reports a nominal 5 V and a range
of 2.5 to 10 V. The example performs no device operations.

Use [decodeBridge33](../include/TEDS/Bridge33.h) for the complete record.
For the same 294 bits, [teds_inspect](#offline-inspector) reports raw
ID 33 and stops at bit 74 with 220 bits uninspected (exit 4). A prefix
alone cannot establish the bridge type, range or excitation.

### From bridge bits to pages

The 294 bits returned by `measureBridge33` occupy 37 logical bytes.
Pass the bit count to [planPagedStorage](../include/TEDS/StorageImage.h).
Each ordinary page carries 248 bits and one checksum byte. One page
returns `Ok` with `fits == false`. Two pages give the minimum of 64
physical bytes. Keep the 294-bit limit when decoding the logical bytes.

For the [sizing worksheet](https://github.com/janhavelka/TEDS/blob/main/docs/reports/inputs/record-sizing-v1.md)
case `medium`, the selected memory has 16 pages. The plan leaves
459 whole bytes and two bits after closure. A fresh whole-memory image
with no user text fills those bits with zeros and includes all 512 bytes
from address zero. The first two checksum bytes are `C4` and `39`.
The other 14 pages are all zero. On read the tail belongs to user data.
Preserve it when exporting a capture.

### Check a bridge location change

The [offline edit worksheet](https://github.com/janhavelka/TEDS/blob/main/docs/reports/inputs/record-edit-v1.md)
uses a shorter, 278-bit full bridge for `location`. The owner grants
the [internal editor](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#lossless-record-editing)
permission to change the 11-bit location from 0 to 613. Only bits
264 through 274 may change. The last two bytes go from `00 b8` to
`65 ba`. The closure and the two high padding bits stay intact.

After building the [offline inspector](#offline-inspector), run this
Python example from the root of a source checkout.

~~~python
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

fixture = json.loads(Path("tests/fixtures/record-edit-v1.json").read_bytes())
row = next(r for r in fixture["edits"] if r["name"] == "location")
with TemporaryDirectory(dir="build-tools") as folder:
    before, after = Path(folder) / "before.bin", Path(folder) / "after.bin"
    before.write_bytes(bytes.fromhex(row["before"]))
    after.write_bytes(bytes.fromhex(row["after"]))
    result = subprocess.run(["build-tools/teds_inspect", "diff",
                             "--source", before, "--other", after])
    print("Exit", result.returncode)
~~~

Expect exit 1, `firstDifferenceBit` 264, `changedBits` 5 and
`unpairedBytes` 0. A raw diff cannot verify a grant or detect a field
moving across identical bits. The editor decodes the complete candidate
and checks each field position before returning it.

## Bounded firmware inspection

The direct input borrows ten logical bytes. The simulated source also
holds the checksum and the rest of the 32-byte page. Read it in four
8-byte transfers, checking generation before the first and after each
transfer. Map the complete capture into a separate 31-byte payload
only after the read succeeds. Keep the original and mapping alive and
unchanged through the last use of the projection.

Both routes select `Ieee1451_4_2004`. At 64 meaningful bits expect
`BasicOnly`. At 73 expect `Truncated` at bit 66, field 6, with no
projected fields. At 74 expect `StandardTemplate` and raw ID 37.
The prefix stops before the RTD body. The example returns zero or
prints `TEDS prefix OK` when all six checks agree. A matching checksum
and raw codes provide no authenticated identity or calibration.

The [target measurements](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_57.md)
compare this raw client with a separate synthetic array test from the
checkout. Only the test selects the internal descriptor runtime. Those
measurements predate the bound traversal. Rebuild before using them to
size a current client.

The Basic and shared inspection examples accept only `Status::Ok` before
using a result. If replacing those checks with exhaustive switches, include
`UnsupportedFormat` and `NonFinite` for scalar conversions, plus
`UnsupportedContent`, `Malformed` and `LimitExceeded` for section
inspection. The firmware and port examples use raw prefixes. Only the
host sensor examples above decode complete sensor records for the
selected layouts of IDs 25–39 and 43.

## Port snapshots

Run the [local application](port/local.cpp) and [standalone receiver](port/remote.cpp)
with synthetic data. Use the Release subdirectory for multi-configuration builds.

```sh
cmake -S . -B build-ports -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-ports --config Release --target teds_port teds_remote
./build-ports/teds_port
./build-ports/teds_remote
```

The [owner](port/Owner.h) keeps one snapshot per port. Channel numbers
start at one. Keep the live binding at a stable address, serialize access
and use a fresh session on restart. Advance connection on every reconnect,
configuration on every declaration, layout or policy change and epoch
on backend replacement. Report route and observed identity changes.
Invalidate before mutation. After recovery require a fresh configuration
and capture or declaration. Never reuse earlier keys.

- `declare` bypasses TEDS. This example uses mV, N and ohms. Calibration
  revision zero is invalid by example convention. An omitted revision
  supplies no calibration information. The local application checks the
  channel, generations and measured voltage against the declared range.
  It displays the original sample. It never sets excitation or applies
  a calibration.
- `capture` reads a stable source of up to 64 bytes on a configuration
  worker. Supply the entire region as its capacity. The simulated memory
  profile requires exactly two simple pages and a nonzero route and
  epoch before the first read.
  Imports also accept logical bytes or an opaque wrapper. They remain
  declarations. Unrecognized origins and layouts stay opaque. Supply
  `meaningfulBits` explicitly when known, including zero for an empty
  range. If omitted it remains absent. After mapping, `inspectionBits`
  gives the validated limit or the mapped capacity when no limit was
  supplied. No prefix proves record length, identity or completeness.
- Deliver the request ID to `complete` even after client timeout. The
  worker reserves scratch until that completion, then clears it. Resolve
  a ticket with `current` each time. The pointer expires at the next owner
  operation or binding change. Check the state before using any field.
  A failed transfer provides no bytes. A complete single-source capture
  with a mapping error retains its original bytes for diagnosis.
- For a saved ordinary Node-List, put the independent expected set in
  `Binding::nodes`, list first. This example uses the module as the
  capture owner, a nonzero route and epoch, and a separate URN per node.
  Leave the single ROM absent. Pass the binding saved at capture time,
  explicit edition, selected observations in discovery order and optional
  meaningful length to `importNodes`. Exclude unrelated sensors.
  The example accepts two to six nodes and at most eight whole pages in
  total, including the list and skipped pages. Keep the inputs stable
  during the call. A failed assembly invalidates old tickets and publishes
  nothing. Keep the failed originals in the caller.
- On success `nodes` owns the physical regions in observation order, the
  bindings, the plan and all mapped bits. A shorter inspection limit
  still requires every page. Update the live binding on every source
  change, including skipped nodes. A single-source read cannot replace
  a bound list. In the example 482 mapped bits contain a 294-bit bridge.
  At 294 bits the local program reports a 350 ohm bridge, 0 to 1000 N
  and a 365 day interval. To check the two failure paths in a copy of
  [local.cpp](port/local.cpp), inspect the result of `importNodes`
  before the program's success check.
  - Pass 293 meaningful bits with all three pages present. Expect
    `Truncated`. The current snapshot retains the originals and Basic
    identity. It has no decoded bridge.
  - Restore the original inputs, shorten the observed tail by one byte
    and request only 64 bits. Keep its expected length at 32 bytes.
    Expect `IncompleteNodes`. No ticket resolves to a snapshot for that port.
- The raw prefix and ordinary Basic identity have separate results.
  A complete Basic can survive a cut in the next ID. Check the letter
  warning. Only an owner constructed with `decodeBridge33` attempts the
  full single-bridge decode. `Decoded` supplies the reported units,
  endpoints, excitation, bridge and maintenance fields. Preserve empty
  optionals, unknown codes and nonfinite values. Check the original
  for exact bits. Imports remain declarations. Only a manual profile can
  supply display settings in this example.
- [Remote.h](port/Remote.h) and `remote.cpp` also compile together with
  just C++17. The application supplies the expected session, port,
  generations, channel and calibration revision independently. Replace
  the subscription when these change. A newer sequence on that binding
  supersedes the last display even if unusable. Acquisition and use share
  a monotonic millisecond clock with a synthetic 100 ms age limit.
  The copied update has no storage access or control authority.

See [readiness and outstanding evidence](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md#port-snapshot-readiness)
before adapting this example. The example uses no driver or transport.

## Host files

Build [RawFile.cpp](host/RawFile.cpp) with a C++17 host client and
`TEDS::teds`. Add `examples/host` to the client's include directories.
The [file guide](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#host-files)
shows the separate read, mapping and prefix results. Export needs a new
destination on a filesystem with hard links. The portable source list
excludes this host helper.

### Assemble a saved DS2430A capture

This C++17 example links only `TEDS::teds`. It uses the same synthetic
prefix as the [inspector example](#offline-inspector). The first eight
bytes came from a separate register. Page byte zero checks both regions.
The raw status is a third input, independent of the bytes in the page.

```cpp
#include <TEDS/TEDS.h>

int main() {
    using namespace teds::ieee1451_4;
    const Application8 app{0x3D, 0x80, 0x11, 0x20, 0x08, 0x02, 0x02, 0x00};
    Page32 page{0x01, 0x64, 0xFC};
    page[23] = 0xA5;
    ApplicationRegisterCapture c{};
    c.edition = teds::Edition::Ieee1451_4_2004;
    c.application = {{17, 3}, {app.data(), app.size()}};
    c.page = {{17, 3}, {page.data(), page.size()}};
    c.observations[0] = {{17, 3}, RegisterStatusEncoding::Ds2430a, 0xFC};

    Logical39 logical{};
    const auto mapped = assembleApplicationRegisterImage(c, logical);
    if (mapped.result.status != teds::Status::Ok) return 1;
    return logical[8] == 0x64 && logical[30] == 0xA5 ? 0 : 2;
}
```

Expect exit 0. Changing just the page generation from 3 to 4 gives
`InvalidArgument` and exit 1 even though the checksum still matches.
Keep the original source and generation of each input. A reader that
supplies a decoded lock flag uses `RegisterStatusEncoding::LockFlag` and
value 1 for locked. Raw status 1 is unknown.

Keep the two original regions and [observations](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#application-register-captures).
Only the assembled bytes suit `--layout logical`. Use the known 74-bit
limit for this prefix. The 312 available bits include the opaque tail.

## Offline inspector

Build [teds_inspect](host/inspect.cpp) on a native C++17 host. These
commands use a single-configuration generator. For multiple configurations
add `Release/` before the executable name.

```sh
cmake -S . -B build-tools -DTEDS_BUILD_EXAMPLES=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-tools --config Release --target teds_inspect
./build-tools/teds_inspect --help
python -c "from pathlib import Path; Path('build-tools/prefix.bin').open('xb').write(bytes.fromhex('3D 80 11 20 08 02 02 00 64 FC'))"
./build-tools/teds_inspect inspect --source build-tools/prefix.bin --layout logical --edition Ieee1451_4_2004 --bits 74 --synthetic
```

The Python command creates a new synthetic file once. Reuse it to compare
the same bytes at three limits. Exit 0 still leaves the template body unknown.

| `--bits` | Exit | Result |
| ---: | ---: | --- |
| 64 | 0 | `BasicOnly`, five raw fields |
| 73 | 3 | `Truncated` at bit 66, field 6. No fields published. |
| 74 | 0 | `StandardTemplate`, selector 0 and raw ID 25 |

To compare the CLI with the [firmware example](#bounded-firmware-inspection),
create its synthetic page once and inspect the same 74 logical bits.

```sh
python -c "from pathlib import Path; Path('build-tools/page.bin').open('xb').write(bytes.fromhex('04 34 52 D1 48 AA EF CD AB 94 B8') + bytes(21))"
./build-tools/teds_inspect inspect --source build-tools/page.bin --layout paged --edition Ieee1451_4_2004 --bits 74 --synthetic
```

Expect exit 0, `Matched` integrity and raw ID 37. The checksum occupies
byte zero. The 31 payload bytes hold 248 bits. Omit `--bits 74` and
the same page returns exit 4 with 174 bits uninspected. Export still
preserves all 32 bytes, including the checksum and opaque tail.

To see why a matching checksum says little about the version letter,
try a second synthetic page with a space in that field.

```sh
python -c "from pathlib import Path; Path('build-tools/space.bin').open('xb').write(bytes.fromhex('46 34 52 D1 08 A8 EF CD AB 94 B8') + bytes(21))"
./build-tools/teds_inspect inspect --source build-tools/space.bin --layout paged --edition Ieee1451_4_2004 --bits 74 --synthetic
```

For a version letter with all five bits set, try this third page.

```sh
python -c "from pathlib import Path; Path('build-tools/at.bin').open('xb').write(bytes.fromhex('63 34 52 D1 E8 AB EF CD AB 94 B8') + bytes(21))"
./build-tools/teds_inspect inspect --source build-tools/at.bin --layout paged --edition Ieee1451_4_2004 --bits 74 --synthetic
```

All three inspections return 0 with ID 37. Compare the raw `versionLetterCode`
with a separate [Basic identity call](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#ordinary-basic-identity)
on the mapped payload. Keep the checksum byte out of the logical input.

| Page | CLI code | `decodeBasicIdentity` | `encodeBasicIdentity` with the same fields |
| --- | ---: | --- | --- |
| `page.bin` | 18 | R, no warning | Writes the first 64 bits |
| `space.bin` | 0 | Space, `versionLetterWarning` set | `OutOfRange` at bit 29, destination unchanged |
| `at.bin` | 31 | @, `versionLetterWarning` set | `OutOfRange` at bit 29, destination unchanged |

The field definition determines what five set bits mean. Code 31 is
`@` in Chr5. A new Basic version letter must be A–Z. In a five-bit
String5 count, 31 means 31 characters. In a five-bit UnInt property it
means unused. The [internal scalar rules](https://github.com/janhavelka/TEDS/blob/main/docs/format-baseline.md#scalar-types)
require a known field type and offset. The inspector stops at the ID.

Use the original capture for exact export. Neither call verifies the
manufacturer's assignment or interprets the template body.

To see where the inspector stops, try the synthetic `extent` record from
the [selector worksheet](https://github.com/janhavelka/TEDS/blob/main/docs/reports/inputs/selector-binding-v1.md).
The 22 bytes hold 173 meaningful bits.

```sh
python -c "from pathlib import Path; Path('build-tools/extent.bin').open('xb').write(bytes.fromhex('D2 C4 F9 16 B5 3A B5 94 6C A8 12 D2 43 BC 37 AF 26 9E 15 49 4C 1E'))"
./build-tools/teds_inspect inspect --source build-tools/extent.bin --layout logical --edition Ieee1451_4_2004 --bits 173 --synthetic
```

Expect exit 4, raw ID 27 and 99 uninspected bits. At `--bits 74` the
same ID ends exactly at the limit and the command returns 0. Neither
result validates the body. Only the internal framing test supplies a
known 96-bit body length for this example. It skips directly to bit 170
and checks the three closing bits. Without that length it stops at 74,
even though some body bits look like another header.

### Same prefix, different template result

The [runtime worksheet](https://github.com/janhavelka/TEDS/blob/main/docs/reports/inputs/runtime-binding-v1.md)
has two synthetic 121-bit records that differ only in the two-bit mode
at bits 97 and 98. Use fresh file names in the existing build directory.

```sh
python -c "from pathlib import Path; Path('build-tools/pair.bin').open('xb').write(bytes.fromhex('D2 C4 F9 16 B5 3A B5 94 4D EE C8 36 F3 A5 E1 01'))"
python -c "from pathlib import Path; Path('build-tools/second.bin').open('xb').write(bytes.fromhex('D2 C4 F9 16 B5 3A B5 94 4D EE C8 36 F5 A5 E1 01'))"
./build-tools/teds_inspect inspect --source build-tools/pair.bin --layout logical --edition Ieee1451_4_2004 --bits 121 --synthetic
./build-tools/teds_inspect inspect --source build-tools/second.bin --layout logical --edition Ieee1451_4_2004 --bits 121 --synthetic
```

Both commands exit 4. Selector 1 stops the public prefix at bit 66,
leaving 55 uninspected bits. The internal test supplies a five-bit ID
width and a definition for owner 1234 and ID 19. With that definition,
`pair` closes at 121. In `second`, the invalid mode at 97 rejects the
section starting at 90. Inspection retains the first section. Complete
decode leaves the caller's outputs unchanged. The inspector has no
such catalogue and cannot distinguish those two body outcomes.

### User slices

The `start` and `wrong_start` samples in the
[extension worksheet](https://github.com/janhavelka/TEDS/blob/main/docs/reports/inputs/extensions-user-data-v1.md)
differ only in the stored validation code. Try both synthetic slices
in the existing build directory.

```sh
python -c "from pathlib import Path; Path('build-tools/start.bin').open('xb').write(bytes.fromhex('FE BF 67 73 07 00 40 8E 87 00 00'))"
python -c "from pathlib import Path; Path('build-tools/wrong.bin').open('xb').write(bytes.fromhex('FE BF 87 73 07 00 40 8E 87 00 00'))"
./build-tools/teds_inspect inspect --source build-tools/start.bin --layout logical --edition Ieee1451_4_2004 --bits 82 --synthetic
./build-tools/teds_inspect inspect --source build-tools/wrong.bin --layout logical --edition Ieee1451_4_2004 --bits 82 --synthetic
```

Both inspections exit 4 with `SpecialManufacturer`, raw manufacturer
ID 16382 and 68 uninspected bits. Export preserves all 11 bytes.
Only the internal test supplies the external Basic fields, a pinned
user definition and the expected code. It reads a seven-bit ID at 14
and checks the 32-bit code at 21. The first slice passes with 15259.
The second returns `ChecksumMismatch` at 21 with 15260. Neither result
establishes where the slice belongs on a device.

### Draft 0.9 Basic from a logical file

Use the historical reader only when the producer identifies both the
revision and the framing. This synthetic file starts with eight FF bytes.

```sh
python -c "from pathlib import Path; Path('build-tools/draft.bin').open('xb').write(bytes.fromhex('FFFFFFFFFFFFFFFF 073BB7DAACB3A291'))"
./build-tools/teds_inspect inspect --source build-tools/draft.bin --layout logical --draft 0.9 --framing preamble --synthetic
```

Expect exit 0, `stop` equal to `DraftBasic`, 128 consumed bits, raw
manufacturer 2823 and serial 19088743. Selecting `--edition Ieee1451_4_2004`
in place of both historical options stops at bit 14 with code 16383
and exits 4. Neither selection retries the other.

Use `--framing slice` when Basic starts at bit zero. Compare the last
eight bytes of this synthetic sample under both field layouts.

```sh
python -c "from pathlib import Path; Path('build-tools/slice.bin').open('xb').write(Path('build-tools/draft.bin').read_bytes()[8:])"
./build-tools/teds_inspect inspect --source build-tools/slice.bin --layout logical --draft 0.9 --framing slice --synthetic
./build-tools/teds_inspect inspect --source build-tools/slice.bin --layout logical --edition Ieee1451_4_2004 --synthetic
```

Both commands consume 64 bits and exit 0. Draft 0.9 reports raw
manufacturer 2823 and serial 19088743. The 2004 prefix reports
15111 and 9544371. Neither result identifies the source format.
Keep the original file and the producer's selection for real captures.

With either draft framing,
JSON includes `draft` and `framing` and omits `edition`. Integrity stays
`Unchecked`. Selected bits beyond Basic remain opaque and give
`unsupportedContent` true with exit 4. No draft template or register
layout is interpreted. A bad preamble gives `Malformed` at bit zero.
The `beta` label returns `UnsupportedFormat` with exit 4. Unknown labels,
missing framing and conflicting selections give exit 2.

### Keeping the original

With your own complete simple-page dump, choose a fresh backup name.

```sh
./build-tools/teds_inspect inspect --source dump.bin --layout paged --edition Ieee1451_4_2004
./build-tools/teds_inspect export --source dump.bin --output backup.bin
./build-tools/teds_inspect diff --source dump.bin --other backup.bin
```

Use stable regular files up to 1 MiB each. Write `./--name` for a file
called `--name`. The inspector treats paths literally after shell
processing. Windows arguments must contain well-formed UTF-16. Use ordinary
drive paths on MinGW. Extended drive paths and stream names are rejected.
The source name and size select no format.

- `inspect` requires an explicit layout and either an exact
  [Edition](../include/TEDS/Image.h) name or the two
  [historical options](#draft-09-basic-from-a-logical-file) for logical
  files. Only `Ieee1451_4_2004` enables published prefix inspection.
  Other publication tags return `UnsupportedEdition`.
  `logical` uses the file directly. `paged` declares the complete simple
  page dump from address zero and checks every page before inspection.
  `opaque` refuses interpretation, including for unknown wrappers.
  No named container or common-function reader is enabled.
- Optional `--bits N` selects the first N logical bits in decimal, including
  zero. Omit it for all payload bits. It cannot exceed capacity or apply
  to `opaque`. Use `--synthetic` for a constructed example. Its absence
  supplies no evidence about origin.
- `diff` compares every original byte, including checksums and padding.
  `changedBits` counts differing bits within the common length.
  `unpairedBytes` counts extra bytes on the longer side. On differences,
  `firstDifferenceBit` gives the first differing or missing bit, LSB first.
- `export` copies those same original bytes, even from an unreadable format
  or a corrupt dump. Choose a new name in a trusted, stable directory
  with hard links. Existing destinations and aliases are refused. A failed
  or interrupted export can leave a `.teds-tmp` sibling. Check ownership
  before cleanup. There is no crash durability guarantee. Neither raw
  command takes inspection options. Edits and edit dry runs are unavailable.

### Results and exit codes

Except for `--help`, stdout carries one JSON object with `schema` 1 and
`status`. Usage errors also print help on stderr. Paths in `source`,
`other` and `output` preserve the supplied spelling. After JSON decoding,
percent-decode once to recover POSIX bytes or Windows UTF-8. Missing
fields are unavailable. All offsets and indices start at zero.

| Exit | Meaning |
| ---: | --- |
| 0 | Supported raw prefix or draft Basic with no remaining selected bits, equal files, successful export or help |
| 1 | Different files |
| 2 | Invalid argument, path, size or bit limit, or existing destination |
| 3 | Truncated field or physical page, or malformed draft preamble |
| 4 | Unsupported edition, format, edit or content |
| 5 | Page checksum mismatch |
| 6 | Transfer, staging, resource or internal failure |

No raw fields are published on failure. Page diagnostics
use physical bits and page indices at `mapping`. A limit beyond the
selected capacity returns `Truncated` without coordinates and exit 2.
The parser rejects counts above 8,388,608 before opening the file.

Published inspection uses [RecordProjection](../include/TEDS/Projection.h)
for the mapped extent, inspected range and availability of raw Basic
bytes. The same prefix call supplies the individual codes and stop.
On prefix success `status` is `Ok` and `partial` is true. Read `raw`,
`stop`, `consumedBits` and `uninspectedBits` together. A special first
value, nonzero selector, out-of-range template ID or any uninspected
bits sets `unsupportedContent` and exits 4. For `prefix.bin`, omitting
`--bits` includes six opaque bits and therefore exits 4.
`integrity` records only `Matched`, `Mismatch` or `Unchecked` for page
checksums. `capacityBits` counts available logical bits. For pages,
`spareBits` and `physicalBytesRequired` budget the selected `validBits`.
They cannot establish record length. No result validates a complete
record, authenticates identity, supplies decoded units or applies calibration.

## External CMake project

The default provider uses `add_subdirectory` and links `TEDS::teds`.
`sources` compiles the explicit source list once into a private static
library so the linker can omit unused objects. `disabled` builds with no
library checkout required. To use an installed library, choose `package`.

```sh
cmake -S examples/consumer -B build-client -DPROVIDER=subdirectory
cmake --build build-client
ctest --test-dir build-client --output-on-failure

cmake -S . -B build-lib -DTEDS_INSTALL=ON
cmake --build build-lib
cmake --install build-lib --prefix "$PWD/build-prefix"
cmake -S examples/consumer -B build-installed -DPROVIDER=package -DTEDS_PACKAGE_VERSION=0.1 -DTEDS_PACKAGE_PREFIX="$PWD/build-prefix"
cmake --build build-installed
ctest --test-dir build-installed --output-on-failure
```

[External build tests](https://github.com/janhavelka/TEDS/blob/main/tests/consumers.cmake) run all four providers.
Use CMake 3.20 or newer for the `ctest --test-dir` command, or run CTest
inside each build directory. During 0.x, the version file matches compatible
requests within the same minor series. `find_package(TEDS 0.1 CONFIG REQUIRED)`
accepts the current development package. A request for `0.0`, `0.2`, `0.1.1`
or the released `0.1.0` fails. `0.1.0 EXACT` and version ranges also fail for
the current prerelease. CMake's request syntax is numeric. To pin the
prerelease, compare the installed config's `TEDS_VERSION` with
`0.1.0-dev.1` after loading it.

The default installation supplies only `TEDS::teds`. To include the
optional region contract, add `-DTEDS_BUILD_ONEWIRE_ADAPTER=ON` when
configuring the library and install to a fresh prefix. Link
`TEDS::onewire` and include `<TEDS/onewire/Region.h>`. It links the core
and requires caller-owned callbacks for capture. Check `ReadStatus::Ok`
before using captured bytes. A successful `capacity` call can still report
`plan.fits == false`. Neither operation grants programming permission.

### Installed ordinary memory reader

For a native reader, build the library with the adapter enabled and both
[provider options](../README.md#native-build-from-a-source-checkout) before
installing it. A region-only install has the headers but lacks the compiled
reader. The driver is supplied separately. In the application, set
`TEDS_ONEWIRE_ROOT` to the same clean, absolute OneWireEEPROM export and
point `TEDS_DIR` at the installed `lib/cmake/TEDS` directory. For an existing
executable target `client`, add the driver once.

```cmake
set(TEDS_ONEWIRE_REVISION "3085b322077fffb498471c98f0ff61a98af99f34")
add_subdirectory("${TEDS_ONEWIRE_ROOT}" driver)
find_package(TEDS CONFIG REQUIRED COMPONENTS onewire)
target_link_libraries(client PRIVATE TEDS::onewire)
```

Include `<TEDS/onewire/Reader.h>`. Hold one port lease across both reads.
Discard prior DS24B33 staging before calling `capture`. Even an interrupted
read can replace the scratchpad contents. Use separate buffers and check
`ReadStatus::Ok` before mapping the capture. See the
[owner and grant contract](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md#ordinary-memory-reader).
Core-only applications can omit the driver and request just
`find_package(TEDS CONFIG REQUIRED)`.

The host replay uses a simulated bus with `Ds2431A2Plus` and original
`Ds24b33`. The [reader builds for ESP](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_40.md#target-builds)
fail in the pinned driver. The following SDK examples use the core alone.

## PlatformIO

Use Core 6.1.19 for the [example environments](consumer/platformio.ini).
The local symlink tests this checkout. Default builds are native.
The selected ESP32-S3 development board exercises Arduino compilation only.
Toolchain setup can download the pinned platform and its dependencies.

```sh
export PLATFORMIO_SETTING_ENABLE_TELEMETRY=no
pio run -d examples/consumer -e native
examples/consumer/.pio/build/native/program
pio run -d examples/consumer -e esp32s3
python tests/test_distribution.py
```

Run the distribution test in a Git checkout. On Windows, use
`scripts\pio.cmd` to invoke the managed installation and set
`PLATFORMIO_BUILD_DIR` under an ignored build directory for local builds.
The distribution check uses a fresh build and dependency directory for
its archive client. When adding or moving a package file, update the exact path in
[library.json](../library.json) and [idf_component.yml](../idf_component.yml).
The test compares every member with the independently selected tracked
files and runs a separate native client using the resulting archive.

## ESP-IDF

Activate ESP-IDF v6.1.1 with the selected toolchains. The [standalone project](esp-idf/CMakeLists.txt)
registers the library root by default and accepts an unpacked component via
`TEDS_ROOT`. From a checkout, use the SDK's Python environment to run the
component pack and verify step with a new output directory. Component Manager rewrites its YAML manifest
and includes directory entries in the archive. The test compares the parsed
manifest and checks the remaining file bytes. Registry downloads can add
`CHECKSUMS.json` or `.component_hash`; the local pack adds neither.

```sh
python tests/test_distribution.py --component build-component
component="$PWD/build-component/component"
cd build-component/client/esp-idf
for target in esp32s2 esp32s3 esp32p4 esp32s31; do
  idf.py -B "build-$target" -D "SDKCONFIG=$PWD/sdkconfig.$target" -D "IDF_TARGET=$target" -D "TEDS_ROOT=$component" build
done
```

Compiling these examples does not qualify a consumer application, hardware
interface or standard. See [integration](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md) and
[verification](https://github.com/janhavelka/TEDS/blob/main/docs/verification.md) for what remains.
