# Consumer integration

TEDS and [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM) are
independently versioned libraries. TEDS owns the format; the memory library
owns chip commands. ADC libraries and complete firmware applications are not
dependencies of either portable core.

## Binding and storage adapter

An application with logical bytes starts at the [reader](reader-api.md).
With a physical dump it first selects a mapping. A live source also needs
capture. The adapter binds a physical region, translates driver outcomes
and supplies capabilities. The driver owns programming geometry. The mapper
owns format placement and checksums. The caller chooses the exact edition
and consumes the same logical result on PC and MCU.

Budget the whole synchronous `readSnapshot` call. `maxTransfer` limits
each callback in bytes. It neither yields to another task nor aligns
transfers to a physical unit. An asynchronous owner can hand over a
completed capture. Keep pending buffers private until all required reads,
comparisons, cleanup and final source checks pass. An old view can remain
intact and still be stale.

The [region contract](../adapters/onewire/include/TEDS/onewire/Region.h) is target
`TEDS::onewire` in `adapters/onewire`, namespace `teds::onewire`, selected by
`TEDS_BUILD_ONEWIRE_ADAPTER` and off by default (TEDS-D054). The core builds
and tests without the adapter or driver headers. The adapter owns the
8-byte ROM identity type, translation of driver errors to `ReadStatus`
with the actual transfer count and underlying diagnostics, repeated-read
comparison and the blank-device definition for each exact chip profile.
EPROM devices are out of scope. The [comparison pin](prompts/SOURCE_MAP.md)
provides ROM and CRC helpers only. See the [ordinary memory reader](#ordinary-memory-reader)
for the separate read provider.

Use one `Owner` per serialized bus. The caller holds one exclusive lease
through both acquisitions. Supply an immutable `Binding` with a nonzero
key for the exact chip and revision. The owner checks that the chip,
data extent, selected range, address space, ROM and capabilities agree.
Advance the configuration generation on changes and the content revision
on mutation. Keep the port, route, epoch and generations unique through
use. The binding selects one contiguous physical interval. Use a separate
binding per range and per address space. A register capture always reads
eight bytes from register offset zero and carries the binding's lock state.
Only the separate mapper can interpret a combined image.

1. Provide nonwrapping microsecond bounds. Reserve fixed overhead plus
   twice the cost of start, all chunks and finish, including checks.
   The tighter of the blocking limit and absolute deadline applies to
   every callback. Supply worst-case uninterrupted wire, CPU, power and
   upstream windows and enforce them in the backend. A late synchronous
   callback cannot be preempted by this library.
2. Call `Owner::capture` with two disjoint buffers as large as the
   selection. Keep the old view separate. Each start gets a finish even
   on failure. Every read supplies fresh target participation and one
   nonzero ID shared by all chunks of that acquisition. Reset requires
   reselection. Never manufacture freshness by relabelling a cache.
3. Only `Ok` publishes the first buffer. Keep it immutable, rotate in
   separate scratch for the next call and recheck the binding at use.
   Failure preserves the previous view but grants no freshness. Discard
   both workspaces after diagnosing conflicts. Each diagnostic retains
   the last driver response and cleanup independently. A failed cleanup
   prevents publication and returns `TransportError` when it is the only
   failure. Read errors take precedence. After each complete read, a changed
   binding, cancellation or expiry at the post-cleanup check stops the call
   before comparison. Otherwise unequal reads return `IntegrityError` even
   if the second cleanup failed. Quarantine an unsafe release.
4. For simple pages call `capacity` with the explicit edition and required
   bits. Check both the status and `plan.fits`. Decode every selected page
   separately from capture. A checksum error leaves the raw view available.
   Only a full matching ordinary capture with a sourced erased value can
   establish blank state. Keep that value unknown for both initial chips.

For stage 41, ask the driver for the next `Unit` without I/O. Pass the
current binding, remaining relative request, whole unit and owner policy
to `preflight`. On success charge the returned time and wear, advance by
`covered` bytes and repeat until the entire request is covered. Check all
operations and cumulative limits before any mutation. A unit need not
be a format page. Protection entries use physical page numbers. Keep
`ProgramOutcome` for each attempt in the owner's record. Only the driver
can report actual effects. The contract has no write or lock entry point.

The [region contract](prompts/39_storage-contract.md) reports page size,
write granularity, the bytes each write physically affects, erased value,
one-time-programmable (OTP) status and lock state. The codec computes the
required bits. The adapter supplies the available mapped bits and compares
the two. IEEE 1451.4-2004 covers the whole data memory from address 0 with
a checksum on every 32-byte page (5.1.2, 6.2.2, 6.3.1). Supply complete
payload blocks, including zero payload for unused pages. The offline encoder
adds each checksum. Page subsets, partitions and
nonzero origins require an explicitly selected non-1451.4 profile (TEDS-D036).

TEDS owns the format documents and source register. OneWireEEPROM keeps
chip facts and links to a reviewed TEDS revision. The
[source map](prompts/SOURCE_MAP.md#onewireeeprom-evidence) records the
published comparison and ownership of the documentation pin.
The planned [bench firmware](prompts/SILICON.md#bench-firmware) in
`examples/onewire-bench/` uses the optional adapter. Each physical run
requires a OneWireEEPROM tag and its tested resolved commit (TEDS-D056).
For multiple nodes record the topology, cable length, supply or pull-up,
node count, order and each ROM. Claim only that setup. Electrical claims
need separate measurements against applicable limits (TEDS-D040).

### Ordinary memory reader

The [reader](../adapters/onewire/include/TEDS/onewire/Reader.h) uses
[OneWireEEPROM 3085b322](https://github.com/janhavelka/OneWireEEPROM/tree/3085b322077fffb498471c98f0ff61a98af99f34).
Host tests exercise the reader on a simulated bus with `Ds2431A2Plus`
and original `Ds24b33`. The pin has an
[ESP compiler error](reports/prompt_40.md#target-builds).
No physical access, programming or register path is qualified.

1. Initialize the driver on a unique or isolated target. Under one exclusive
   port lease, bind the port and route keys to that bus, master and channel.
   The driver reserves and releases the wire and master itself per chunk.
   Never enter with those lower-level resources reserved. Retire DS24B33
   staging before a read attempt, even if it fails.
2. Construct `teds::onewire::Reader` with that driver, a `Binding`, a
   `MemoryGrant` for exactly that ordinary region and a `Port`. Set the
   grant to `MemoryOp::Read` with no other regions or copies. Match ROM,
   chip provenance key, bus epoch, line configuration, connection and nonzero
   content revision. Use a known empty external checksum scope, unknown
   erased byte and no register lock observation. Report the live binding
   and extended driver clock from `observe`. Advance the owner's revisions
   on replacement, reconfiguration or mutation.
3. Use `planMemory` for the longest possible callback at the last legal
   start. A raw stream may cross units. At this pin only its length affects
   cost on a given transport. Budget both full passes as above. Include
   master occupancy in the wire allowance, callback recording in each
   transfer and planning in the first start. The earlier of the absolute
   deadline and blocking limit must fit the driver's signed half range.
4. Call `capture` with disjoint scratch. Each range needs a fresh target
   search on both sides of the data. The driver reports malformed short or
   excess counts as protocol errors. The reader returns `TransportError`
   and keeps the original count. Inspect `ReadTrace::last` for each pass's
   final chunk, including prefix, primary error and release. Use `record`
   for every chunk. Even when scratch is prefilled to expose dropped writes,
   the backend must deliver every reported byte.
5. On success retain the complete raw capture. For IEEE 1451.4-2004 select
   `Whole1451_4`, compare capacity and pass all 128 or 512 bytes to
   `decodePagedImage`, including unused pages. Apply the chosen record
   decoder only on mapping success. Changing the edition on saved bytes
   needs no bus traffic. A partition or nonzero origin needs `Non1451_4`.

#### Build selection

Supply a clean local export of the exact revision with original bytes
and notices. Keep `CMakeLists.txt`, `LICENSE`, `include` and `src`.
Host tests additionally use that revision's `tests/support`.
The [provider check](../adapters/onewire/cmake/Provider.cmake) verifies
the pin, file names and bytes. Use one of the following arrangements.

- Native source builds use the [README options](../README.md#native-build-from-a-source-checkout).
  Link `TEDS::onewire`. Use the same `OneWireEEPROM::OneWireEEPROM` for the
  application. Adding a second provider fails configuration.
- For an installation built with those options and `TEDS_INSTALL=ON`,
  add the provider once in the application, set `TEDS_ONEWIRE_REVISION`
  and call `find_package(TEDS CONFIG REQUIRED COMPONENTS onewire)`.
  A core-only import needs no provider. A region-only installation has
  the headers and region contract but no compiled reader.
- For ESP-IDF use the [client project](../tests/onewire_client/CMakeLists.txt)
  with the core, `adapters/onewire` and `OneWireEEPROM` as separate component
  directories. Pass the core directory name as `TEDS_COMPONENT_NAME` via
  `idf_build_set_property`. Require `onewire` from the client component.
- For PlatformIO use the [explicit source filter](../tests/onewire_client/platformio.ini)
  with local `TEDS` and `OneWireEEPROM` exports beside `main`. Keep the CMake
  verification command on its own build flag line. Disable automatic library
  discovery and include each source tree once. No nested manifest is needed.

## SensorCore, FieldCore and MachineCore

These are [planned consumer paths](#build-and-ownership-audit). Products
can select the codec, driver or both. The [driver contract](https://github.com/janhavelka/OneWireEEPROM/blob/5152e44530f27b4f33881e7add8fb4d3fb021b13/docs/consumer-integration.md)
describes the intended handoff. Firmware owns scheduling, permissions,
excitation, calibration admission and publication. Keep the port snapshot
in the application. Share one immutable observation across channels on a
port. Copy the facts needed for remote use before recycling local storage.

## Identity and write safety

Discovery is read-only. Distinguish no device, transport or checksum failure,
unsupported profile or template, corrupt data, invalid calibration and valid
port snapshot. ROM ID, TEDS identity, port identity and channel identity remain
distinct. Bind results to the connection/configuration generation and reject
stale results after replacement.

Keep the ROM CRC separate from data integrity. Ordinary Read Memory returns
no payload CRC on [DS2431 Rev 16, pp. 12 and 21](https://www.analog.com/media/en/technical-documentation/data-sheets/DS2431.pdf#page=21)
or [original DS24B33 Rev 6, pp. 12–13 and 22](https://www.analog.com/media/en/technical-documentation/data-sheets/DS24B33.pdf#page=22).
Apply the pinned driver's [read evidence rules](https://github.com/janhavelka/OneWireEEPROM/blob/3085b322077fffb498471c98f0ff61a98af99f34/docs/prompts/EVIDENCE.md#read-integrity-and-preservation)
to preservation, equal-data skips, verification and reconciliation.
The adapter compares two fresh complete captures under one lease and
checks the selected target's participation, route, binding epoch and
both generations for each. The [binding epoch](https://github.com/janhavelka/OneWireEEPROM/blob/3085b322077fffb498471c98f0ff61a98af99f34/docs/prompts/8_session-lifecycle.md)
identifies the active bus binding. Replacing the backend invalidates
it. A wire reset clears selection only. A bus presence pulse or a second
copy of a cached reply cannot establish those facts. Keep conflicting captures
as diagnostics and stop without a deciding third read.

The DS2431 factory contents are undefined (p. 7). The DS24B33 memory
map (p. 8) gives no erased-byte guarantee. Keep the erased value unknown
on both profiles pending evidence.
An unknown value blocks blank classification, initialization and recovery
to blank. It does not prevent reading or editing a verified existing record.

### Ordinary and extension writes

The owner approves the ordered plan and an immutable copy of the complete
physical post-image, including checksums and unchanged bytes. Keep it separate
from the original and working buffers. A digest or a later encoding cannot
replace those bytes (TEDS-D054).

Preflight size, layout, identity and every physical footprint before mutation.
Check allocation, permission, protection, power, time and wear for each
operation and the total. Count changed pages from the final image. An
unchanged maintenance edit requires no write. For one changed page write
and verify only that page, even if it takes several programming units. For multiple
changed pages follow this order (TEDS-D038, TEDS-D058).

1. Write the planned page 0 with the original payload and a deliberately
   invalid checksum. Choose a temporary page distinct from both the current
   and approved pages. Read back the entire page, match the planned bytes
   and confirm checksum failure before touching any other page.
2. Write and verify each other changed page against the approved copy.
3. Write and verify the approved page 0 last.

An edit limited to pages 2 and 3 still needs both page 0 operations.
The final write starts from the temporary page. A comparison with the
backup alone would omit it. Reject an unavailable physical page 0 or
unsupported order before any multi-page mutation.
There is no on-media commit marker or atomicity guarantee. Independent
readers may see an intermediate image that passes every checksum.

| State | Responsibility and evidence |
| --- | --- |
| Before mutation | The serialized owner rechecks the binding and complete preimage. It durably records the operation ID, port, route, binding epoch, ROM, exact chip and storage profiles, physical ranges, edition, connection and configuration generations, complete original and approved bytes and ordered plan. Without acknowledgement the adapter must issue no mutation. |
| Pending | The owner blocks admission and new transactions for the target. Before each possible copy it durably records the request ID under the operation, phase, attempt number, whole unit and possible wear debit. Persist the outcome, verified progress, failure, cleanup and uncertain effects before advancing. On failure, timeout or cancellation stop new work. OneWireEEPROM retains the bus and power through any admitted copy. |
| Verified completion | The adapter reads the full region in the same stable generation, compares every byte with the immutable approved copy and checks integrity and format with the codec. Only with all driver effects resolved may the owner durably close the record. Retire the backup only after that close is acknowledged. If the acknowledgement is lost, the reloaded durable record decides. Anything other than a closed record is still pending. |
| Interrupted or uncertain | A lost final copy acknowledgement, failed close or restart with pending work leaves admission blocked. The owner retains both images and every possible driver effect across restarts. Treat an attempt without a durable outcome as possibly issued. A missing expected record or unreadable state blocks all potentially affected ports. Never replay a write automatically. |
| Reconciliation | Under fresh authorization the owner revalidates the original target and binding. OneWireEEPROM alone resolves chip-specific uncertainty. Matching bytes cannot clear it. Require a full readback in one fresh stable generation and applicable integrity and format checks. The owner may durably close only for the exact approved or original bytes, recording which outcome occurred. Otherwise keep recovery open. |

Any restorative or driver-required recovery write needs separate
authorization within the pending operation. Preserve the original record
and both images. Before mutation, durably add the fresh physical preimage,
exact approved recovery bytes and ordered steps. Apply the same preflight,
attempt tracking and verification even when a driver requires another
copy of identical bytes. A second interruption leaves both attempts
accounted for and admission blocked. Only [stage 69](prompts/69_extension-recovery.md)
may reconcile a proven blank preimage as restored blank, with enrollment,
presence and full profile-specific erased-state evidence. Never admit a
blank result as TEDS.

### Driver handoff and recovery

Follow the [per-unit handoff](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/consumer-integration.md#durable-handoff-by-physical-unit).
After durable acknowledgement and before dispatch, recheck the binding,
permissions, protection, cancellation and remaining budgets. Require the
driver to compare the expected complete unit again before a skip or
staging. Use the last verified temporary bytes on the return to page 0.
Keep persistence outside staging, authorization, power hold and cleanup.
Charge possible copies across restart unless a durable result proves a
skip or an unsent trigger. Link each new request to the pending operation.

For the original DS24B33, require evidence of the driver's
[interrupted copy procedure](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/device-profile-contract.md#interrupted-copy-recovery)
before attempting chip recovery. Its input is the full intended 32-byte page of the interrupted
step, which can be the deliberately invalid temporary page 0. Keep it distinct from the final image
and the backup. The driver limits recovery to two additional copies per original interruption.
Reserve time and wear for both before starting. Stop on success. Only a first attempt with confirmed
completion and two agreeing reads that differ from the intended page allows a separately authorized
second attempt under the same lease and deadline. Wait for durable acknowledgement of the first
outcome and second reservation. Loss of either acknowledgement, lost continuity or restart during
recovery ends the sequence. Never reset the count or substitute an ordinary write. Resolving one
unit leaves the owner record pending until full reconciliation. The driver contract gives no such
procedure for the DS2431. An uncertain copy there keeps the record open until a reviewed driver
revision supplies one. The owner can reconcile once every issued unit write has a durable verified,
skipped or unsent outcome, or a completed driver recovery.

The [SensorCore proposal](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/consumer-integration.md#sensorcore)
assumes first and last block transitions. Temporary page 0 preserves its
payload. A single changed original DS24B33 page has one ordinary copy
under OWE-D026. Neither guarantees both transitions. Keep that provisioning
path closed until the SensorCore and TEDS owners verify the exact layout,
ordering and interruptions under [stage 69](prompts/69_extension-recovery.md).

### Application register and admission

Where present, the OTP application register precedes main memory in the
logical image (5.1.2). Only a confirmed lock supports a 1451.4 claim.
Report unlocked data as outside 1451.4 and preserve unknown status.
The [offline mapper](reader-api.md#application-register-captures) checks the
keys, supplied status and combined bytes. The simulated owner supplies
lock state. Obtaining that state and pairing the captures on hardware
require a driver binding. Neither adapter nor core exposes a lock
operation. Only the owner may issue the explicit irreversible OneWireEEPROM
command after verifying the image. Tests never lock a device (TEDS-D037).

The consumer applies a port snapshot only at a safe configuration boundary
after checking the actual measurement path. Keep memory traffic out of acquisition and
machine-control deadlines.

No physical port, chip driver, firmware binding or complete TEDS codec is
qualified by the current primitive implementation.

## Build and ownership audit

The build interfaces operate on the same core sources. Choose one provider
per final image. The [consumer examples](../examples/README.md) exercise
these paths independently of product code. The [read-only API](reader-api.md)
is available today. None of these examples binds a physical memory.

| Consumer | Integration path | Application duties |
| --- | --- | --- |
| PC application | Link `TEDS::teds` from a subdirectory or installed package. Include `<TEDS/TEDS.h>`. | Bound file I/O, identify the container and edition, preserve raw bytes and report uncertainty. |
| Standalone MCU | Compile the portable C++17 sources once. Pass a buffer or use a bounded callback. | Supply storage and a safe time window. Select only required definitions. No framework or chip library is needed for an image. |
| SensorCore | Select a single TEDS component for native CMake and ESP-IDF. Compile [the source list](../cmake/TEDSSources.cmake) once from a reviewed import, or register the root component once. Select memory hardware separately. | Bind a physical port to one or more channels. Carry acquisition source, identity state, configuration and connection generations. Invalidate affected associations on replacement. |
| MachineCore with local transducers | Use the same library in a local service. Share immutable observations rather than a mutable reader instance. | Capture outside control deadlines. Recheck generations, capability limits and calibration at application time. |
| MachineCore with remote channels | Use the remote owner's result contract. Receiving a port snapshot requires neither local chip access nor a TEDS parser. | Keep module, port and channel identities separate. Check source session, sequence, acquisition freshness, validity, health and calibration revision. Reject stale or incomplete updates. |
| FieldCore | Select exact reviewed revisions in the source build-profile manifest. Regenerate PlatformIO configuration. Keep the board and port binding in the product. | Verify enabled and omitted products. Keep discovery out of periodic acquisition. |

### Adoption status

SensorCore requires a reviewed release tag, exact normative edition and
images from at least two named independent editors for every template
listed as supported by that release. A product can enable a subset.
The broader research catalogue remains separate from the release support list. No firmware pin follows from
a successful standalone build.

Use `ReadSource::check` to test the captured connection and configuration
generations during acquisition. Recheck both before publishing a port snapshot.
A remote service may carry a port snapshot without exposing raw storage. The
owner remains responsible for integrity, provenance and freshness in either case.

### Reviewed-source component

For a project importing a reviewed snapshot under `vendor/TEDS`, retain
`cmake/TEDSSources.cmake`, `src`, `include`, the license and provenance. The
following fragment runs inside a selected component. Do not register an
additional TEDS component for that same snapshot.

```cmake
include("${CMAKE_CURRENT_LIST_DIR}/vendor/TEDS/cmake/TEDSSources.cmake")
if(COMMAND idf_component_register)
    idf_component_register(SRCS ${TEDS_SOURCES} INCLUDE_DIRS "${TEDS_INCLUDE_DIR}")
    target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)
else()
    add_library(teds_codec STATIC ${TEDS_SOURCES})
    target_include_directories(teds_codec PUBLIC "${TEDS_INCLUDE_DIR}")
    target_compile_features(teds_codec PUBLIC cxx_std_17)
endif()
```

### Data admission

A manual profile is a declaration and bypasses the parser. A file import
is also declared, even if its checksum passes. Physical read integrity,
device authentication, valid syntax, complete template interpretation and
usable calibration are separate facts. A prefix can provide diagnostic
fields only. Keep an unsupported template or reserved layout distinct from a
missing chip, a failed transfer and bad calibration.

Bind each observation to a stable endpoint and a single connection and
configuration generation. Carry a copy of the interpreted data or retain
immutable backing storage. Never reuse a previous sample's validity on a
new identity. One failed port must not invalidate unrelated channels.

### Port snapshot readiness

The [two host programs](../examples/README.md#port-snapshots) and
[owner tests](../tests/test_port.cpp) exercise the following boundaries
with synthetic inputs. All product gates below remain **unmet**.

| Consumer path | Public demonstration | Required product evidence |
| --- | --- | --- |
| SensorCore 142 | Manual profile, ordinary Basic and optional Template 33 import with one immutable observation per port and separate channel keys | Review a tagged TEDS release and resolved commit, licence, exact edition, supported branches and images from two named independent editors per supported template. Test the selected and omitted builds. |
| SensorCore 143 | The simulated source reports failures and binding changes. | Select the actual board, backend and read-only line owner. Verify a tagged driver and resolved commit for both required chip profiles, timing, power and contention independently of TEDS. |
| SensorCore 144 | Recheck connection, configuration, ROM, raw Basic, epoch and route. Reject late completions and unrelated samples. | Pin a tagged read adapter tested with the exact driver commit from 143. Repeat snapshot and discovery tests with two fresh full reads under one lease, target participation, cleanup, replacement and the actual acquisition workload. |
| SensorCore 145 | Pending, unreadable and missing expected owner records prevent use after restart. | Verify registered identity, reviewed extension and layout, tagged writers, authorized maintenance, board power, wear, exact readback and interruption recovery for each geometry. |
| FieldCore | Local snapshot example plus disabled, region and remote link checks | Pin exact reviewed TEDS and, for physical use, OneWireEEPROM tags and resolved SHAs in the source manifest. Verify the adapter uses that driver commit. Repeat enabled and omitted product builds, map inspection and port tests. |
| MachineCore local | Local configuration work runs separately from the sample join. | Qualify the bus owner, actual board limits and measurement range. Recheck identity, freshness and settings outside control deadlines. |
| MachineCore remote | The separate receiver checks copied facts and expiry without either library. | Verify the product's session authority, time basis, health, loss and restart behavior, channel mapping and calibration revision. No local memory fallback. |

For FieldCore the source of truth is `config/build_profiles.json`.
No TEDS or OneWireEEPROM dependency pin was present in the reviewed
manifest. After selecting qualified revisions, regenerate with
`python scripts/generate_build_profiles.py`, check with
`python scripts/generate_build_profiles.py --check` and run
`python scripts/check_build_profile_matrix.py` in the product checkout.
Build each selected and omitted profile and compare final maps for
duplicate providers or unwanted dependencies. Leave generated files
to the generator. No consumer checkout was changed or built here.

The [example owner](../examples/port/Owner.cpp) reads a single source
through `readSnapshot` or imports a saved [node set](reader-api.md#offline-node-assembly).
It checks each expected binding again at publication and use. Even a
change to a skipped node invalidates all channel tickets on that port.
The [projection](reader-api.md#read-only-projection) supplies raw evidence.
Separate calls decode ordinary Basic and, when selected, one complete
Template 33. The owner copies all reported values and retains the original
regions across workspace reuse. A reported date or interval grants no
calibration approval. Only a valid manual declaration permits a display
join. Live node acquisition, persistence and reconciliation remain open.
See the [stage report](reports/prompt_60.md) for retests.

### Adoption checklist

1. Review the release, exact edition, redistribution rights, supported template
   branches, malformed inputs and independent editor images. A product can
   select a subset while the public catalogue retains the wider scope.
2. Build the actual product with and without TEDS. Inspect linked components
   and the final link map for duplicate code and unwanted hardware drivers.
3. For physical use, qualify the separate adapter, exact chip, power, timing,
   replacement behavior and fault recovery. Keep discovery read-only.
4. Admit calibration or excitation only through the application's normal
   authorization and configuration process. A successful read never grants
   provisioning rights.
