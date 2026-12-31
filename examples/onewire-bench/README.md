# Read-only bench rehearsal

This example uses a simulated bus. No board, release tag, live transport
or electrical limits have been qualified. Use the source checkout for the
runner and tests. The package includes [Observation.h](Observation.h)
and [Observation.cpp](Observation.cpp).

## Inspect a plan

Run `python scripts/hil.py plan` from the checkout root. It lists immediate
prerequisites, supporting reports, instruments, exclusions and human holds.
Cases 62 and 64 support offline fixture validation. The [node mapper](../../include/TEDS/NodeImage.h)
can assemble saved pages. Case 65 still needs a driver with verified
multi-region reads, the stage 68 adapter and a rehearsal of ordered
capture through that adapter. Case 63 needs the separate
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
It rejects a reader label equal to the board or owner label. Distinct
labels alone cannot establish independence. Verify actual instruments,
references, associations, measured limits and permission separately.
Exit 0 means the requested check passed. Exit 2 indicates invalid input
or an I/O failure. Exit 3 holds unsupported cases and `attended`. Every
summary says `admitted=false` and `physical_evidence=false`. No invocation
grants access or saves a physical campaign result.

## Rehearse an ordinary read

Replace P with an absolute path to the unmodified OneWireEEPROM export
at the commit above. Use an empty build directory B with GCC and Ninja.

```sh
cmake -S . -B B -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_ONEWIRE_ROOT=P -DTEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34 -DCMAKE_BUILD_TYPE=Release -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON
cmake --build B --target teds_bench_checks
ctest --test-dir B -R '^teds_(hil|bench_.*)$' --output-on-failure --no-tests=error
```

Check that all 15 tests ran. Link inspection needs an unstripped
executable and a compatible `nm`. Other configurations can retain unused
write code. Never use a host test binary as a firmware image.

`teds_bench_route` alternates two independent synthetic sensors on one
simulated route. Each fixed host build reads A, B and A again with
separate grants, two targeted acquisitions per grant and separate frame
imports. Both sensors repeat the same Basic bytes. The test checks both
distinct and identical images. A known duplicate ROM or a withdrawn
owner assurance stops publication. The owner must establish uniqueness
or isolation independently. This test neither detects duplicate ROMs
on a real line nor assembles a multi-node TEDS.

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

### Rehearse owner failures

Run `python -B tests/test_bench_attended.py B Attended.test_owner_stops`
against the provider build above. The test exercises each fixed observer
directly and through the attended runner on both memory sizes. Only the
test harness adds a switch when launching the host observer. Neither
the runner request nor the firmware accepts a fault selection.

| Test switch | Simulated event | Expected observer exit |
| --- | --- | --- |
| `--unplug` | Selected device disappears after the first read while another device remains | 3 |
| `--replace` | Same ROM, changed connection generation after the first read | 4 |
| `--unconfirmed` | Owner cannot confirm continuous analog coverage or safe return | 5 |
| `--cancel` | Cancellation after the second transfer | 6 |
| `--mismatch` | Second acquisition differs from the first | 7 |
| `--reconfigure` | Configuration generation changes during cleanup | 8 |
| `--late` | Cleanup reaches the exclusive deadline | 9 |
| `--unlock-failure` | Final bus unlock fails after both transfers | 10 |

These are test executable exit codes. The observer checks the read
status, transfer counts, release and owner confirmation and emits no
frame. On unlock failure the simulated master retains its reservation
in quarantine. Driver teardown cannot confirm safe return. The test
performs no recovery. The runner stops with exit 2 and saves no case file for the
failed action. A failure in case 64 leaves the earlier case 62 receipt
verifiable. The summary records the stop without attributing a physical
cause. Verification never repeats an observation.

## Select a read-only build

The [ESP-IDF component](CMakeLists.txt) builds only `Observation.cpp`
and depends on the `onewire` adapter. Each build accepts one case and
one exact part. A mismatch stops before the first owner callback. The
multi-profile host simulator is excluded from ESP builds.

| TEDS_BENCH_CASE | TEDS_BENCH_PROFILE | Owner requirement |
| --- | --- | --- |
| 62 | `Ds2431A2Plus` or `Ds24b33` | Separate data line. Record analog coverage throughout both reads without changing excitation. |
| 64 | `Ds2431A2Plus` or `Ds24b33` | Constant-current node. Switch under the lease and confirm restored and settled analog operation even after failure. |

No default case or part is supplied. Case 65 needs ordered multi-node
mapping, per-ROM reads and independent sensor checks. Case 63 requires
separate maintenance firmware. Neither is selectable here.

### Passive ESP-IDF probe

Use the source checkout. Copy `tests/bench_idf` to an empty short
directory A outside the checkout. Use absolute paths for A, the TEDS
root R and the verified provider export P named `OneWireEEPROM`.
Use an independent build directory B and sdkconfig file S per row.
The following Windows command uses ESP-IDF 6.1.1 at
`051e4c4eb20346e043cdd47bc388fde75ff8af63`.

~~~powershell
C:\esp\idf.cmd 6.1.1 -C A -B B --no-ccache -D SDKCONFIG=S -D IDF_TARGET=esp32s3 -D TEDS_ROOT=R -D TEDS_ONEWIRE_ROOT=P -D TEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34 -D TEDS_BENCH_CASE=62 -D TEDS_BENCH_PROFILE=Ds2431A2Plus build
~~~

Repeat with case 64 and with `esp32p4` and `Ds24b33` for each case.
The observer and passive caller compile. All four links are blocked by
the provider compile error at `Transport.cpp:566`. A successful probe
would exercise only the refusal of an unconfigured request. Do not
flash this probe. A board application must supply its reviewed owner,
transport, line limits, action approval and safe-state checks. Require
the exact release tag, build digest and inspection of the final link
for mutation code before considering any physical use.

### Capture protocol

Keep a separate [Frame](Observation.h) and Scratch in owner storage.
Call `bench::observe(request, owner, driver, scratch, &frame)` once
under the lease. Include formatting and final checks in the cleanup
budget. Use only `frame.data[0..frame.size)` after success. A zero
length invalidates all prior contents. Buffer tails may contain private
bytes. A complete corrupt image remains available via the diagnostic
raw view with its mapping failure and no successful frame.

Each frame is one ASCII JSON object ending in LF, at most 4096 bytes.
It contains the preflight `binding`, the case-specific confirmation
(`analog_continuous` or `safe_return`), `reads` with both full images
in order and the full `logical` payload. Bytes use lowercase hex. The
caller must preserve selection, exact firmware digest, action scope,
reader record and instrument traces separately. The frame cannot prove
their origin.

## Import a saved frame

Use `import-frame` with the trusted native decoder B and a private
directory D as in [replay](#compare-a-replay). No driver or observer is
needed. Supply two LF-terminated lines on standard input, at most
32768 bytes total. Use binary concatenation to preserve the original.

1. Provide a one-line UTF-8 JSON object with `schema` set to
   `teds-frame-1`, the expected `fixture` and separate reader `reference`
   from the [input contract](#input-contract), and a `capture` object.
2. Append exactly the [frame](#capture-protocol), from the opening
   brace through the closing brace and final LF. Use printable ASCII
   inside the line. The 4096-byte limit includes the LF.

| Capture key | Source |
| --- | --- |
| `selection` | Full declaration recorded for the action. Compare it with the independently selected fixture. |
| `image_sha256` | Lowercase hex SHA-256 of the acquisition executable, supplied by the caller |
| `frame_sha256` | Lowercase hex SHA-256 of the exact frame including LF, recorded at capture |
| `action`, `trace` | Private references to the action scope and instrument record, using the preflight label rules |

For a synthetic example in a POSIX shell, run from the checkout root.

~~~sh
D=$(mktemp -d)
python -B -c 'import sys; sys.path.insert(0,"tests"); from test_bench_replay import packet,frame_input,frame_parts; sys.stdout.buffer.write(frame_input(*frame_parts(packet())))' > "$D/input"
python scripts/hil.py import-frame 62 B "$D" < "$D/input"
python scripts/hil.py verify 62 B RECEIPT < "$D/case-62.json"
~~~

The importer checks the frame digest, binding, confirmation, two full
matching reads, all logical bytes and every page checksum. A corrupt
page contradicts a successful frame and stops import before publication.
Use [compare](#compare-a-replay) for diagnostic raw reads. Valid frames
follow the same reference comparisons and exit codes as replay.
The private `teds-offline-frame-1` record stores both original lines
together in `original`. Verification repeats the import. Keep the printed
receipt and the exact runner and decoder versions for later checks.

The references and acquisition digest are declarations. Verify their
association externally. No import establishes who captured the data,
freshness, permission, actual release or electrical safety. There is
no live transport.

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

### Helper limits

Use the trusted, single-process decoder and fake observers from this
build. Each consumes one request through EOF. The runner reads at most
4096 response bytes plus one byte to detect overflow. Standard error
from the helper is discarded. After launch, the decoder has five seconds
and each observer has ten seconds for input, output and process exit
combined. The runner requires EOF and a zero exit status.

On overflow, timeout or interruption the runner stops and waits for
the child. It never repeats the action. An incomplete logical image or
unexpected decoder response keys also stop processing. These failures
exit with code 2 before saving the affected case. An attended run keeps
earlier receipts. Keep the original runner for verification because its
digest is part of the evidence.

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

The runner checks the five Basic integers, single version character
and three initials before prompting or decoding. It checks the same
structure on successful decoder output. Keep all Chr5 characters,
including spaces and punctuation. A version letter outside A–Z carries
a warning. A different complete identity is a comparison mismatch.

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
An interrupted comparison or frame import exits 2. If the runner confirmed
the link before stopping it returns a receipt. Verify the file separately.
Without a receipt treat any existing file as unconfirmed.
Exit 5 means the record was published but temporary cleanup failed.
Check for `cleanup_pending` also on exit 2 after an interrupted link.
Inspect the private directory after any interrupted or failed publication.
If cleanup also fails before a link is confirmed, a private `.replay-*`
file can remain without a receipt or a cleanup flag. Keep it private.
Preserve any receipt and verify the record before cleanup. Never retry
a physical action to resolve a file error.

## Rehearse operator holds

Only `attended --fake` runs observations. Use the [provider build](#rehearse-an-ordinary-read)
in a trusted directory B. Keep that build, the runner and the private
working directory under your control throughout the rehearsal.
After linking, CMake writes a `.bench` file beside the decoder and each
fixed host observer, appending the suffix to the complete executable
name. Preserve these files with the binaries for verification. If a
record is missing, an incremental build can leave it missing. Restore
the original files for verification. For a new rehearsal, rebuild in a
fresh directory and generate a new request.

The example below creates a synthetic request from the test worksheet.
Use absolute paths for B and a fresh private directory D outside Git.
Run from the checkout root with a terminal available for responses.

~~~sh
python -B -c "import sys,pathlib; sys.path.insert(0,'tests'); from test_bench_attended import encoded,example; pathlib.Path(sys.argv[2]).open('xb').write(encoded(example(sys.argv[1])))" B D/request.json
python scripts/hil.py attended --fake B D/request.json D/run
~~~

Review the request privately before responding. It is a UTF-8 JSON object
of at most 32768 bytes. Keep the original with the results.

| Key | Contents |
| --- | --- |
| `schema` | `teds-fake-2` |
| `decoder_sha256` | Lowercase hex SHA-256 of `teds_bench_decode` |
| `62`, `64` | Each has `fixture` and `reference` as in [replay](#input-contract), `memory` with the full simulated chip bytes in lowercase hex and `observer_sha256` with the lowercase hex SHA-256 of `teds_bench_CASE_PROFILE`. Use null to skip one case. |

For example, case 62 with profile `Ds2431A2Plus` uses
`teds_bench_62_Ds2431A2Plus`. Before the first prompt the runner checks
the decoder and all selected observers against the original request and
the build records. Each observer record identifies the case, profile,
driver revision and executable digest. The decoder record identifies
its role and digest. The runner repeats the checks before starting each
observation and before saving its result. A skipped case needs no observer.
There is no fallback to the matrix executable. The records detect mix-ups
within a trusted build. They do not authenticate the binaries.

Select one synthetic sensor per case from the fixed host bindings in
`tests/test_bench_observation.cpp` in the checkout.
Port, epoch, connection and configuration are 1, route is 3 and address
is 0. Keep the ROM, chip and content together.

| Sensor | Chip | Content | DS2431 A2+ ROM (128 bytes) | Original DS24B33 ROM (512 bytes) |
| --- | --- | --- | --- | --- |
| A | 19 | 27 | `2d01020304050657` | `2301020304050628` |
| B | 20 | 28 | `2d010203040586db` | `23010203040586a4` |

The example selects A for both cases. To try B for case 62, use
`example(sys.argv[1], bridge_second=True)` in the command above with
fresh paths. Use `raw_second=True` for case 64. Add `identical=True`
to repeat A's complete image on B. Both examples repeat the Basic bytes.
The runner derives A or B from the binding. No extra request field is
needed. Each case takes one memory image and its own reader reference.
To observe another sensor in the same case, start a separate rehearsal
with a new request, directory and approval. Never concatenate the images.
No application register, multi-node or maintenance action is available.

1. Check the request and observer digests, case, profile and sensor A or B
   at each prompt on standard error. Check the owner, association,
   instruments and listed holds against the private request. Each prompt covers
   one simulated observation including entry, two full reads and cleanup.
   There is no disconnect, replacement or change to a physical line.
2. To proceed, type the exact `respond` line and press Enter. Each prompt
   accepts one response. A blank line, EOF, wrong response or expired
   challenge stops the run. The runner waits for input and checks the
   120-second limit again before starting the fake reader. This exercise
   accepts test input and cannot authenticate a person or grant live access.
3. Keep the final JSON from standard output separately. Use its
   `run_sha256` to [verify the run](#verify-a-rehearsal). Case files
   contain the [original frame](#import-a-saved-frame) and a generated
   context. The selected observer digest is the `image_sha256`.
   The request digest is the `action`. The `trace` is
   `simulated-` followed by the fresh 32-digit hexadecimal `run_id`.
   Keep the request separately. No response is stored.

The runner creates D/run once. A zero exit covers selected simulations
only. Inspect all four rows for comparisons, skipped, blocked or unstarted
cases. `observation_exit` records the result before saving the summary.
Exit 3 indicates refusal or expiry, 4 a recorded mismatch and 5 a cleanup
problem. Exit 2 covers invalid inputs, interruption or an I/O failure.
If the summary link was confirmed during interruption, standard output
includes `summary_interrupted` and the digest of the saved summary.
Check for `cleanup_pending` on individual rows and on the summary.
An `unavailable` row retains the earlier receipt if rechecking fails.
An `unconfirmed` row supplies only an expected digest for a publication
the runner could not establish. On either condition, a missing summary
or `summary_unconfirmed`, preserve available receipts and reconcile the
directory manually. Follow the [private evidence](#private-evidence)
cleanup guidance even if no receipt was returned. No action is retried.

## Verify a rehearsal

Use the exact original request, the trusted build directory B and the
same runner. Replace RUN_SHA256 with the separately retained receipt.

~~~sh
python scripts/hil.py verify-run B D/request.json D/run RUN_SHA256
~~~

This command checks the build records and binary digests for every
selected case and invokes only the native decoder. It never prompts for
approval, repeats observations or writes evidence. Keep the files stable
during verification. Use
regular files and a dedicated run directory without symbolic links.
The directory must contain only `run.json` (up to 8192 bytes) and one
`case-N.json` (up to 49152 bytes) per recorded case. Reconcile any
leftover private files before checking the whole run.

The verifier checks the `teds-fake-run-3` summary against the request,
builds, case order and stop conditions. Each selected row retains its
profile and observer digest even if the run stopped before that case.
The verifier checks each original frame
against its run ID, selection, simulated memory and reader reference,
then recomputes the verdict and any decode handoff. The run ID separates
repeated rehearsals of identical requests. Keep earlier requests and
summaries with their original runner, builds and receipts. Version 2
summaries identify one matrix executable for the whole run. Version 1
has no run ID and needs [individual case receipts](#compare-a-replay).

On consistent evidence, `run_verified=true` and the command returns the
saved `observation_exit`. This includes stopped runs, refusals, comparison
failures and cleanup problems. Check the original standard output
separately for errors saving the summary itself. Missing, changed,
unconfirmed or extra files fail verification with exit 2,
`run_verified=false` and no case results. A receipt can check recorded
bytes and their consistency. It cannot authenticate the producer, confirm
operator actions or establish physical evidence.
