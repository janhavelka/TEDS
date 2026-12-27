# Prompt 40 — Connect an optional OneWireEEPROM read adapter

| Field | Value |
| --- | --- |
| Stage | 40 |
| Status | BLOCKED |
| Revision | daa0b49a74f91d171dc8e8dc4ef2ff3a85d09a34 |
| Outputs | `onewire-read` |
| Checks | FAIL |
| Classes | source-review, host-test |
| Driver | 3085b322077fffb498471c98f0ff61a98af99f34 |

## Evidence

### Phase b, 2026-12-27

**Host reads passed. The pinned provider fails to compile for ESP.**
Results cover the working changes over the synchronized revision above.
The previous three-file request `20261227-185028` matches the base.
Wrapper receipt `20261227-190401-docs-33488` passed 7/7 including the
inventory over `93a91ffb`. The 9/9 acceptance receipt with 43 CTest
results covers that earlier commit only.

The [reader](../../adapters/onewire/src/Reader.cpp) connects the
[region contract](prompt_39.md) to a caller's initialized driver.
See [selection and ownership](../consumer-integration.md#ordinary-memory-reader)
and D092. Stage 39 at `d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972`
is the sole prerequisite. Compared Region, the owner fixture, region
tests, storage header and ReadSource implementation. Only a namespace
comment was added to Region.h. No alternative or required template gate.
The optional record client uses the [stage 15](prompt_15.md#independent-fixtures-and-handoffs)
precision-1 decode handoff at `f019370f63e6f15aa50d5c725ae58e992cfd3c76`.
The worksheet, generator and Bridge33.cpp still match.

~~~verified-portions
{
  "onewire-driver": {"result": "PASS", "path": "tests/test_onewire_read.cpp", "sha256": "d433c08437db7dfe0dd25dcca0251aa4ebff083ac5f8202053385e58b6b09a6c"}
}
~~~

### Source review

Reopened the authorized IEEE 1451.4-2004 base edition internally using
PyMuPDF 1.27.2.2. Checked 5.1.2 p. 11, 6.2.2 p. 16 and 6.3.1 pp. 18–19.
Use all data memory from address zero, verify every 32-byte page and
retain the entire user area. Other allocations require explicit
`Non1451_4`. No redistribution. Corrections remain unverified.

Rechecked the 16 [source map paths](../prompts/SOURCE_MAP.md) and four
MIT licenses with read-only Git. AT21CS11 and TMP1x2 comparison paths
match local upstream refs `2cdf531c` and `9cd8afe8`. All four TMP11x
paths differ at `892a93e6`, as do all three OneWireEEPROM documents
at `4945f2bd`. The comparison pin `033b45dd` supplies no chip provider.

Rechecked 65 exported files against the pinned Git blobs for the
[driver input](prompt_67.md#driver-read-input), including the MIT
notice. Preserve the copyright and permission notices. No provider
sources are shipped. Read its
[consumer handoff](https://github.com/janhavelka/OneWireEEPROM/blob/3085b322077fffb498471c98f0ff61a98af99f34/docs/consumer-integration.md),
Driver.h, Memory.h, Types.h, Profile.h, Transport.h, Bus.h, Status.h,
RomId.h, src/Profile.cpp, Memory.cpp and Transport.cpp, test support
and both read suites. Raw Read Memory uses one addressed stream with
target checks before and after the bytes. A DS24B33 read attempt can
replace prior staging. No ROM CRC or repeated all-ones image supplies
payload integrity or factory blank evidence.

The [eight provider checks](prompt_67.md#driver-read-input) passed
again on that export, including `ds2431_read`, `ds2431_evidence`,
`ds24b33_read` and `read_blocks`. The newer public
[main at inspection](https://github.com/janhavelka/OneWireEEPROM/commit/4945f2bdb301612418faaa48d21954743237b0f0)
changes memory, session, test transport and build inputs. Excluded it
and local work ahead of that revision. No write, register, multi-node
or tagged driver input was established.

### Host verification

Ran Python 3.12.10, CMake 4.0.1, Ninja 1.12.1 and GCC 15.1.0.
Use a fresh build directory B and a clean, absolute driver export P.

~~~sh
python -B tests/check_bridge_vectors.py
cmake -S . -B B -G Ninja -DTEDS_BUILD_TESTS=ON -DTEDS_INSTALL=ON -DTEDS_BUILD_ONEWIRE_ADAPTER=ON -DTEDS_ONEWIRE_ROOT=P -DTEDS_ONEWIRE_REVISION=3085b322077fffb498471c98f0ff61a98af99f34 -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_EXTENSIONS=OFF "-DCMAKE_CXX_FLAGS=-Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti"
cmake --build B --parallel 5 --target teds_onewire_read teds_region_tests teds_storage_routes teds_boundary_tests
ctest --test-dir B --output-on-failure --no-tests=error -R 'teds_(onewire_read|region|storage_routes|boundaries|onewire_provider)$'
cmake --install B --prefix I
~~~

- PASS 3/3 reader, boundaries and raw file in a separate source copy
  with neither adapter nor driver. PASS 5/5 above and 5/5 each with
  LLVM-MinGW 23.1.8 i686 Release (`TEDS_TEST_REQUIRE_32_BIT=ON`) and
  x86-64 Debug with the CI ASan and UBSan flags. Initial i686 loader
  failures cleared with the i686 runtime directory first on PATH.
  Doxygen 1.13.2 passed using tests/Doxyfile with output redirected.
- R004, R005, R007, R017. The [worksheet check](../../tests/check_bridge_vectors.py)
  passed 414 combinations, limits and invalid cases. The
  [independent page calculations](../../tests/README.md#ordinary-driver-reads)
  feed the same decoder on RAM and both captures. Verified 294 bits
  through closure, nonzero trailing data, 992 and 3968 available bits,
  exact fit and one bit excess. Edition rejection caused no traffic.
  Replayed the 64, 73 and 74-bit stops with 13-byte chunks. A damaged
  unused last page prevented mapping and preserved the whole raw image.
  Nonzero two-byte reads crossed 7–8 and 31–32 in separate allocations.
- R011, R016, R022. The [driver tests](../../tests/test_onewire_read.cpp)
  check ROM selection, releases and absence of mutation commands on both
  acquisitions. Interleaved owners, cancellation, target removal with
  a responding peer, replacement under the same ROM, configuration,
  content, route and epoch changes prevented stale publication. Tested
  all-ones, wrong variants, insufficient windows, unequal reads, reentry,
  expired time, short and excess responses and terminal cleanup.
  `counts` injected six errors with three counts and failed release at
  all 20 and 80 positions. All 1,800 cases passed. The provider reports
  malformed counts as Protocol. Retained RX totals and valid prefixes
  independently. The stage 39 fake still exercises successful short counts.
- PASS source and installed reader clients and installed core-only
  client from [onewire_client](../../tests/onewire_client/CMakeLists.txt).
  Use `cmake -S client -B C -G Ninja`, build and run `client`. For installed
  clients add `-DTEDS_DIR=I/lib/cmake/TEDS`, then also `-DCORE_ONLY=ON`
  for a separate client without driver files. Defined symbols showed
  one Reader::capture and Driver::read each in the two reader clients
  and neither in the core. The provider test rejected the comparison
  pin and a second provider by their exact diagnostics.

### Target builds

Used [test_distribution.py](../../tests/test_distribution.py) with
the proposed new paths included in the disposable file list before
wrapper indexing. Dirty snapshot inventory, archive bytes and rejection
checks passed for 96 members in each mode. Reproduce after commit with
`--host H`, no arguments for PlatformIO and `--component D` in IDF Python.
Both manifests name the adapter production files explicitly. Neither
the driver nor the fake bus is packaged.

| Local archive | SHA-256 |
| --- | --- |
| Host | `0834ff76a6b304247e6bc86ad6b0a15470c3b3e0c13ece04be84d279cd466f16` |
| Managed PlatformIO 6.1.19 | `469d8ce49d764cac97e0ad8d18b66085e4750a52cd14dbb09dec5a70d05df866` |
| ESP-IDF 6.1.1, component manager 3.1.3 | `2a4019d2161ff90d398fdfb7953e55ed457301d5e5a3d858b1991f1ba525c9a2` |

Copy [the client](../../tests/onewire_client) to a short build directory.
Place the unpacked package in `TEDS` and the provider export in
`OneWireEEPROM` beside its `main` directory. Run from that client.

- PASS PlatformIO native isolated package and reader executables.
  `pio run -e native` used native 1.2.1 and writable build caches.
  FAIL `pio run -e esp32s3` on platform 55.3.311, Arduino 3.3.11.
- FAIL ESP-IDF `051e4c4eb20346e043cdd47bc388fde75ff8af63`, GCC 15.2.0,
  for esp32s2, esp32s3, esp32p4 and esp32s31. Used the reviewed clangd
  runtime on PATH and disabled a stalled compiler cache. Run
  `C:\esp\idf.cmd 6.1.1 -B B --no-ccache -D SDKCONFIG=S -D IDF_TARGET=T build`
  with separate B and S for each T.
- All five builds compiled Reader.cpp and Region.cpp. Each failed in
  [provider Transport.cpp line 566](https://github.com/janhavelka/OneWireEEPROM/blob/3085b322077fffb498471c98f0ff61a98af99f34/src/Transport.cpp#L566).
  The arguments to `std::max` have different types. The literal is
  unsigned int and uint32_t is unsigned long on these toolchains.
  The same expression remains at `4945f2bd`. No target link passed.
  No local fork or type override was used.

## Review

Reread the complete prompt against the changes. Two parallel independent
read-only reviews covered the working diff over `daa0b49a`. Reproduced
stale destination reuse on dropped receives and loss of participation
on failed cleanup. Seed first chunks and complement them for pass two.
Reject cleanup loss before it can look like absence. A backend must still
deliver every byte it reports. Both geometries passed the new tests.

The build review found the installed package required a driver even for
core use and the client linked the driver directly. Split the installed
reader export, exercised only transitive linkage and registered both
configuration negatives. Two fresh parallel reviews checked the repairs
and found no remaining blocker in those paths. Documented the distinction
between a region installation and a compiled reader. Updated coverage
while retaining the physical gap. Reopened [44](prompt_44.md),
[56](prompt_56.md) and [67](prompt_67.md) for the changed evidence.

All 186 register digests matched after refreshing the single adapter
gap. D055 inventories and package bytes matched the working tree,
allowing for the IDF manifest serialization. Git whitespace checks and
`python scripts/check_promptset.py --next` passed. The checker selected
44 for the storage audit. The wrapper still owns the full repository,
native and regression checks on the proposed files.

## Next action

Resume phase b with a reviewed upstream OneWireEEPROM revision that
builds on both ESP compiler families. Verify the corrected source, license,
all provider tests and both profiles before updating the ledger, digest
checks, clients and documentation together. Repeat the host and packaged
builds above, then obtain phase c review and clean committed acceptance.
Git writes and synchronization belong to the wrapper. Remote CI is
deferred by the owner until promptset end. No hardware, editor exchange,
product adoption, conformance or release verdict.
