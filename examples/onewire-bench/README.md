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
Exit 0 means the plan printed or the declaration passed. Exit 2 indicates
invalid input. Exit 3 holds unsupported cases and `attended`. Every summary
says `admitted=false` and `physical_evidence=false`. No invocation grants
access or saves a campaign result.

## Rehearse an ordinary read

Replace P with an absolute path to the unmodified OneWireEEPROM export
at the commit above. Use an empty build directory B with GCC and Ninja.

```sh
cmake -S . -B B -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_ONEWIRE_ROOT=P -DTEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
cmake --build B --target teds_bench_observation
ctest --test-dir B -R '^teds_(hil|bench_observation|bench_link)$' --output-on-failure --no-tests=error
```

Check that all three tests ran. Link inspection needs an unstripped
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

No template, authentication, calibration or electrical verdict follows
from the bytes. Application registers, partitions, ambiguous variants
and memory mutation are excluded.
