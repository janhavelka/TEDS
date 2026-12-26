# Prompt 57 — Exercise bounded firmware consumers and measure resources

| Field | Value |
| --- | --- |
| Stage | 57 |
| Status | COMPLETE |
| Revision | 217d92293087380a9bca42382d512fe2739b0cd0 |
| Outputs | `embedded-examples` |
| Checks | PASS |
| Classes | source-review, host-test, target-build |

## Evidence

### Phase d, 2026-12-26

PASS for the standalone raw and synthetic consumers. The wrapper verified
main equal to origin/main at `217d9229`. The commit title and four paths match
request `20261226-100704`. Native receipt `20261226-101645-native-97916`
passed 8/8 on the phase c changes over `b3c70052`.

Clean acceptance `20261226-101734-acceptance-106980` passed 9/9 on the
full revision above. The wrapper ran the [local checks](../prompts/VERIFICATION.md)
with MinGW GCC 15.1.0, CMake 4.0.1, Ninja 1.12.1 and Python 3.12.10.
Release CTest passed 14/14 including `teds_embedded` and `teds_consumers`.
Whitespace, the offline example, eligibility, 2552 local links, 795
prompt checks and the repository regressions passed. Separately,
`python -B tests/test_host_runner.py`, `doxygen tests/Doxyfile` (1.13.2)
and both focused MinGW commands below passed.

The accepted revision retains the package and test inputs of `b3c70052`.
Verified both 50-file ESP-IDF archives, the isolated clients and injected
probe against those inputs. Recomputed the [resource table](embedded-resources.md)
from the eight retained links and both S2 repeats. Rechecked both Arduino
S3 links and ran the retained PlatformIO native client successfully.
These target measurements come from phases b and c. No target execution,
runtime heap measurement or product stack limit follows from them.

### Phase b, 2026-12-26

PASS for the focused checks on working changes over synchronized
`c3bc3e7244d42c68f52355cc49a8e32ea5572fdd`. The preceding documentation receipt
`20261226-092149-docs-101672` passed 7/7 over `b7ec2e8e`. The stage 9
closure commit matches the three paths in request `20261226-091436`.
Its earlier acceptance covers only `b7ec2e8e`.

~~~verified-portions
{
  "target-sdk": {"result": "PASS", "path": "docs/reports/embedded-resources.md", "sha256": "2fae29afade00cf65a8848935e1f844e364d83602eb58b037d93f3864f461ab0"}
}
~~~

### Inputs

- [Stage 8](prompt_8.md), `25cdde3577223568bddbb1369bcfe7d421814306`,
  supplies `audit-raw-foundation`. Rechecked the five raw sources,
  [workedRoutes](../../tests/test_boundaries.cpp) and reader faults.
  The sources match. Later test changes for allocation profiles and the
  shared fake retain the three bit limits and owner checks.
- [Stage 54](prompt_54.md), `b39628a6870fa996b576ea50ea86b68f84476ad3`,
  supplies the unchanged [projection](../../include/TEDS/Projection.h)
  and its tests. The shared consumer checks the original view, range,
  raw identity and unresolved meaning from one prefix call per limit.
- [Stage 13](prompt_13.md), `a289d809552f5a7c82b806ece52d6a90da6d841c`,
  supplies the unchanged [descriptor runtime](../../src/Descriptor.h)
  and [synthetic test precedent](../../tests/test_descriptor.cpp).
  No alternative prerequisite applies. All 19 template rows remain
  planned. No decode handoff, semantic identity, TDL file, physical
  driver or normative input was used.
- Reviewed the [consumer contract](../consumer-integration.md#build-and-ownership-audit),
  [architecture](../architecture.md#embedded-and-host-use), D010,
  D018–D019, D060–D061, D071 and D075. Checked the 16 paths and MIT
  notices at the four [comparison pins](../prompts/SOURCE_MAP.md)
  against local upstream refs. AT21CS11 `5ba8ab7c` and TMP1x2 `9cd8afe8`
  match on those files. All four TMP11x files differ at `7dc47471`
  and all three OneWireEEPROM documents differ at `cd2e0489`.
  Licenses match. No peer source was imported.

### Delivery and checks

The [shared client](../../examples/consumer/src/InspectExample.h) retains
the original synthetic ID 37 fixture from `27526a23`. Its five raw values
are 4660, 9029, 18, 42 and 11259375. Independent little-endian extraction
gave selector zero and ID 37. The page sum is 1536. The direct and
callback paths both stop at 64 bits, fail at bit 66/index 6 for 73 bits
and stop at the first ID at 74. Mapping happens only after successful
capture. Neither route interprets an opaque body. Entry points, public API
and package allowlists are unchanged.

[CTest registration](../../CMakeLists.txt) adds `teds_embedded` for the
[test-only array client](../../tests/test_embedded.cpp). Its independent
[construction](../../tests/README.md) puts count 2 and values 1 and 3
in one byte. Recomputed the declaration digest. Verified exact size,
two paths, transaction failure for two field slots (`BufferTooSmall`)
and two scratch entries (`LimitExceeded`). Omission leaves bits 1–7
opaque with `UnsupportedContent`. Native also rejects 31 bytes of
capture scratch and a changed generation without publishing a view.

Both commands below built and ran with exit zero on MinGW GCC 15.1.0.
Use the wrapper's Release archive and a separate output directory under
`$build`. The second executable links only the five raw sources.

~~~powershell
$flags = @('-std=c++17','-Wall','-Wextra','-Wpedantic','-Wconversion','-Werror','-fno-exceptions','-fno-rtti','-O2','-Iinclude','-Isrc','-Iexamples/consumer/src')
g++ @flags tests/test_embedded.cpp "$build/local-verification/host/libteds.a" -o "$work/check.exe"
& "$work/check.exe"
g++ @flags examples/consumer/src/main.cpp src/ReadSource.cpp src/StorageImage.cpp src/Prefix.cpp src/BasicTEDS.cpp src/BitStream.cpp -o "$work/raw.exe"
& "$work/raw.exe"
~~~

Ten single-change temporary variants failed as expected. Shortening
64 to 63, rounding 73 to 80, changing checksum, generation or ID and
shortening the mapped view to nine bytes each returned 1. Removing
the scratch shortage, omission or field shortage and changing the
second array element each returned 2.

[Measurements and reproduction](embedded-resources.md) cover eight
ESP-IDF links from the same verified component, maps, ELF symbols,
static storage, bounded compiler frames and the separate Arduino S3
build. Both [distribution checks](../../tests/test_distribution.py)
passed their archive comparisons and negatives. Each archive contained
50 members. The PlatformIO isolated native client also ran. These
digests identify local packer outputs only.

| Command | Archive SHA-256 |
| --- | --- |
| `python -B tests/test_distribution.py --component "$work/p1"` | `30f0f642492cc29162e367c42cd58c31b411672f4572f80a1a2d9cc7e939be5c` |
| `python -B tests/test_distribution.py` | `77d0d8e1e9f88650f4ddb588e0c008f59bf09e2d9e44d98c86f2006465b47d60` |

The isolated IDF launcher initially lacked a readable clangd. Verified the
cached Windows archive against the SDK tools manifest, extracted
`esp-21.1.3_20260408` under ignored build output and added its bin
directory to the process path. Moved ccache and temporary files to the
build directory after the default cache denied writes. PlatformIO's
default Core was 6.2.0. Used managed Core 6.1.19 and isolated writable
platform and package copies after a platform lock failed. Verified
the [workflow](../../.github/workflows/ci.yml) and [platform pins](../../examples/consumer/platformio.ini).
No system installation was changed.

Updated the [verification guide](../verification.md) and four review
digests in the [register](../../data/evidence.json) for the worked
prefix and three consumer builds. Revalidated 91 claims. All 65 gaps
remain open. Compilation supplies no consumer adoption evidence.

### Phase c, 2026-12-26

PASS for the review and focused checks on `b3c70052`. The wrapper
verified main equal to origin/main. The title and all 12 paths match
request `20261226-093705`. Receipt `20261226-095245-native-92244`
passed 8/8 on the working changes over `c3bc3e72`. Release CTest passed
14/14, including `teds_embedded` and `teds_consumers`. Clean acceptance
followed in phase d.

- Repeated the two MinGW commands above and all ten mutations. Both
  originals returned zero and the six raw and four array variants
  failed as expected. Recomputed the page sum, seven raw codes and
  declaration digest. `doxygen tests/Doxyfile` passed with 1.13.2.
- Repeated both distribution commands in fresh directories. Both
  verified 50 members and the isolated PlatformIO native client ran.
  The first component attempt stopped at Git ownership validation.
  Preserving the checkout's existing process settings when adding the
  SDK path fixed it. The new local archive SHA-256 values were
  `9332f2dc0d37484d5ec130d2ade01bfdff2695e5a8660611373e153433cde4d3`
  for ESP-IDF and
  `7cf3c150817437c1938ce1c99dc5b6aa173a205ada2ba56ba6ef15d6f995e524`
  for PlatformIO.
- Both ESP-IDF archives contained identical file bytes. Compared the
  unpacked clients and component with the committed inputs, accounting
  for CRLF endings in six files and the packer's YAML serialization. The
  injected probe matched the committed test. Verified all eight compile
  databases, maps, ELF sections, symbols and static frame sums against
  the [measurements](embedded-resources.md). Rebuilt both S2 clients
  from the fresh pack. The image lengths, section sizes and frame
  bounds matched. Rechecked both retained Arduino S3 links and the
  2096-byte frame bound. No firmware ran on a board.
- Rechecked the producer files at the revisions above and all 16 peer
  paths and licenses. The local OneWireEEPROM upstream ref advanced to
  `93f1d90dbe373046c76d2883e90e2ac59d744fd3`. Its transport addition
  supplies no stage 40 handoff for DS2431 and original DS24B33 reads.
  The other three upstream comparisons were unchanged.

## Review

### Phase b

Reread [prompt 57](../prompts/57_embedded-examples.md) against the
integrated edits. Two independent read-only reviews ran in parallel
over the base and proposed code. The raw reviewer checked the literal,
both routes, borrows, negative cases and package isolation. The runtime
reviewer checked the test arithmetic, workspace and failure paths,
and independently recomputed S2 map and stack results. Neither found
a blocking defect. Verified the same storage and frame accounting
on all four targets. External library frames and task overhead remain
outside the bounds.

### Phase c

Two fresh independent read-only reviews ran in parallel on the full
`c3bc3e72..b3c70052` diff. The source reviewer checked the literal,
live storage, recursion and all eight target results. The consumer
reviewer checked projection lifetime, short inputs, omitted dispatch,
workspace failures, package isolation and test registration. Neither
found a blocking defect.

The source reviewer and lead rechecked the base IEEE 1451.4-2004
edition with PyMuPDF 1.27.2.2. Clauses 5.1.1, 6.2.2, 6.3.1, 6.5–6.5.1,
7.2.2 and Tables 2–4 and A.1 support the raw layout, checksum, selector
and ID interpretation. This cross-check adds no build dependency.
Corrections and independent mixed-mode captures remain unverified.

The lead found that the three build vectors still cited `27526a23`.
That revision had only the callback route and four host providers.
Compared the listed test and client files with `b3c70052`, pinned the
three builds to that revision and refreshed their review digests.
All 91 claims validated with 65 gaps. Reverting each revision separately
in memory invalidated only its own digest. The original worked-prefix
fixture revision is unchanged. Phase c changed no executable or package
input.

### Phase d

Two fresh independent read-only reviewers checked the complete
`c3bc3e72..217d9229` diff in parallel. The source reviewer verified the
2004 locators listed above, raw codes, stop positions, resource totals
and optional gates. The consumer reviewer checked borrows, negative
paths, budgets, package exclusions, registration and acceptance. Neither
found a blocking issue. The lead confirmed the fixture arithmetic,
descriptor digest, maps, symbols, frame bounds and the unchanged phase c
peer comparisons. Phase d changed only the three closure records.

## Next action

Repeat the local stage 67 audit with 9 and 57 and both verified portions of 35.
Remote CI is deferred by the owner until the promptset ends. Stages
71 and 61 still need exact remote evidence.

Repeat target measurements with one and then multiple verified definitions
after stage 14 and matching decode handoffs. Repeat driver reads with
stage 40's reviewed driver and capability tests. No board execution,
physical qualification, independent editor exchange, product testing,
conformance or release clearance.
