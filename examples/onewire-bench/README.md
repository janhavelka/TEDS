# Read-only bench rehearsal

This example uses a simulated bus. No board, release tag, live transport
or electrical limits have been qualified. Use the source checkout for the
runner and tests. The package includes [Observation.h](Observation.h)
and [Observation.cpp](Observation.cpp).

## Inspect a plan

Run `python scripts/hil.py plan` from the checkout root. It lists immediate
prerequisites, supporting reports, instruments, exclusions and human holds.
Cases 62 and 64 support offline fixture validation. Case 65 needs the
multi-node mapper and tested adapter. Case 63 needs the separate
maintenance build and a completed 62. Neither can fall back to a single read.

Save this synthetic Class 2 declaration in `build/fixture.json`.

```json
{
  "case": 62,
  "setup": "separate-line-bridge",
  "edition": "Ieee1451_4_2004",
  "driver": "3085b322077fffb498471c98f0ff61a98af99f34",
  "fixture": "simulation-1",
  "board": "fake-board-v1",
  "owner": "simulation",
  "association": "pair1",
  "supply": "sim-supply",
  "cable": "sim-cable",
  "electrical_review": "sim-only",
  "reader_version": "v1",
  "instruments": {
    "independent_reader": "sim-reference",
    "analog_recorder": "sim-recorder",
    "line_scope": "sim-scope"
  },
  "binding": {
    "port": 1, "route": 3, "epoch": 1, "chip": 19,
    "connection": 1, "configuration": 1, "content": 27,
    "profile": "Ds2431A2Plus", "rom": "2d01020304050657",
    "address": 0, "bytes": 128
  }
}
```

```powershell
Get-Content -Raw build/fixture.json | python scripts/hil.py preflight 62
```

On POSIX use `python scripts/hil.py preflight 62 < build/fixture.json`.
For Class 1 select 64 in both places, use `constant-current` and replace
`analog_recorder` and `line_scope` with `transition_scope` and `current_monitor`.
Use `Ds24b33` only for the original part with 512 bytes and its own ROM.
ROM bytes use lowercase hexadecimal in bus order. Use nonzero unsigned
64-bit binding keys. References take 1–64 ASCII letters, digits, dots,
underscores, plus or minus signs, starting with a letter or digit.
Keep underlying private records outside the checkout.

Preflight reads up to 8192 UTF-8 bytes plus one byte to detect excess.
It checks the declaration only. References, associations, measured limits,
permission and instrument independence still require verification.
Exit 0 means the requested check passed. Exit 2 indicates invalid input
or an I/O failure. Exit 3 holds unsupported cases and `attended`. Every
summary says `admitted=false` and `physical_evidence=false`. No invocation
grants access or saves a physical campaign result.

## Rehearse an ordinary read

Replace P with an absolute path to the unmodified OneWireEEPROM export
at the commit above. Use an empty build directory B with GCC and Ninja.

```sh
cmake -S . -B B -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_ONEWIRE_ROOT=P -DTEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
cmake --build B --target teds_bench_observation teds_bench_decode
ctest --test-dir B -R '^teds_(hil|bench_observation|bench_link|bench_replay|bench_route)$' --output-on-failure --no-tests=error
```

Check that all five tests ran. Link inspection needs an unstripped
executable and a compatible `nm`. Other configurations can retain unused
write code. Never use a host test binary as a firmware image.

The test supplies a serialized owner and synthetic time limits. It calls
`bench::observe` directly through `TEDS::onewire`. The CLI and the board
owner have no live connection. A port implementation must do the following.

1. Hold one exclusive lease, bind the exact driver route and source and
   establish clear maintenance state. Reserve time for entry, two full
   streams and cleanup under one deadline. Discard prior DS24B33
   scratchpad staging even if a read fails.
2. Consume one fresh approval for the exact request. Refuse stale bindings.
   For Class 1 the owner switches and settles before driver initialization.
   For Class 2 arm the analog recorder before traffic and leave excitation
   unchanged. Check remaining entry time before initialization.
   Monitor authority throughout and abort on loss.
3. Finish every attempted entry. Release the driver and confirm safe analog
   return for Class 1 or uninterrupted analog observation for Class 2.
   Keep the port unavailable on uncertain cleanup. Do not retry.
4. Check transfer status, confirmation and page mapping separately.
   A checksum error retains complete raw evidence with the bad page index.
   Only successful mapping exposes logical bytes. Use fresh scratch for each
   attempt and recheck all owner revisions before using any borrowed result.

No authentication, calibration or electrical verdict follows
from the bytes. Application registers, partitions, ambiguous variants
and memory mutation are excluded.

## Compare a replay

The runner uses [Decode.cpp](Decode.cpp) from a trusted native build.
It also works without a driver. Configure CMake with
`-DTEDS_BUILD_EXAMPLES=ON` and build `teds_bench_decode`.
Use the directory containing the executable as B. Use a new private
directory D on a filesystem with hard links. Keep it outside Git.
For a synthetic example in a source checkout, use these POSIX commands.

```sh
D=$(mktemp -d)
python -B -c 'import sys; sys.path.insert(0,"tests"); from test_bench_replay import packet,encoded; sys.stdout.buffer.write(encoded(packet()))' > "$D/input.json"
python scripts/hil.py compare 62 B "$D" < "$D/input.json"
python scripts/hil.py verify 62 B RECEIPT < "$D/case-62.json"
```

Replace RECEIPT with the printed `receipt_sha256`. Keep it separately.
Use byte-preserving redirection, including on Windows. The digest covers
the final newline. Verification checks the receipt and repeats the
comparison with the same runner and native binary. It never writes.

### Input contract

Supply one UTF-8 JSON object up to 32768 bytes. Its keys are `schema`
(value `teds-replay-1`), `fixture` (the declaration above), `capture`
and `reference`. Use lowercase hexadecimal for all byte strings.
The example uses a synthetic reference. Establish reader independence
and fixture association separately.

| Capture field | Required contents |
| --- | --- |
| `selection` | Full declaration from the capture, identical to the expected fixture |
| `image_sha256` | 32-byte digest identifying the acquisition image, recorded as supplied |
| `passes` | Two objects in order, each containing integer `pass` (1 then 2), `binding`, `physical`, `targeted` and `released` (both true) and `status` equal to `ok` |
| `after` | Final binding after cleanup. All bindings must equal the selected binding. |
| `analog_continuous` or `safe_return` | True for the case-specific confirmation, respectively 62 or 64 |

Reference keys are `reader`, `version`, `fixture`, `association`, `edition`,
`rom`, `profile`, `physical`, `logical` and `bridge`. Use the independent
reader's name and version and the same externally established fixture and
ROM association. Both passes and the reference must cover all 128 or
512 bytes. Compare all 124 or 496 logical bytes including unused and
user data. Class 1 requires `bridge` set to null. No template is inferred.

For Class 2 supply one complete Template 33 expectation. Use these keys
and the units in [Bridge33.h](../../include/TEDS/Bridge33.h).

| Keys | Representation |
| --- | --- |
| `basic`, `letter`, `warning` | Five integers in BasicRaw order, Chr5 character and boolean letter warning |
| `body_bits`, `required_bits` | Body length and exclusive end of closure |
| `measurand`, `unit`, `physical_min`, `physical_max` | Selector, exact unit symbol and endpoints |
| `precision`, `output_min_v_per_v`, `output_max_v_per_v` | Precision 0, 1 or 2 and the two decoded ratios |
| `configuration`, `element_ohms`, `response_seconds` | Bridge code, resistance and response |
| `nominal_volts`, `minimum_volts`, `maximum_volts` | Reported excitation values |
| `calibration_day`, `initials`, `interval_days`, `location` | Day count, three Chr5 characters, period and location code |

Distinguish null (unused) from `"nonfinite"` (other nonfinite Single).
Compare decoded real values as binary64, preserving zero signs. Only
response time allows relative error below 3 × 10⁻¹⁵. Original bytes
retain exceptional payloads and unknown codes.

### Private evidence

A complete comparison writes `case-62.json` or `case-64.json` once.
It contains the **unredacted** input bytes in Base64, runner and decoder
digests and the comparison result. Base64 provides no confidentiality.
Use protected storage. The runner never replaces an existing record.
External modification is detectable with the original receipt. No
filesystem tamper resistance or power-loss durability is assumed.

A match exits 0. Only a Class 2 match carries a template decode handoff.
Exit 4 records a negative comparison, including checksum failure, byte
mismatch or unsupported content. Invalid captures stop before publication.
Exit 5 means the record was published but temporary cleanup failed.
Preserve the receipt, inspect the private directory for a leftover
`.replay-*` link and verify the record before cleanup. Never retry a
physical action to resolve a file error.
