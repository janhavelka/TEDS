# Read-only integration

The caller selects a region, layout and exact edition. A complete dump, an
extracted logical payload, a file with its own header and a validated port
snapshot are different inputs. Keep the original bytes. This API never
operates a bus, programs a chip, approves calibration or changes excitation.

## Choose a path

| Available data | Start here | Preserve |
| --- | --- | --- |
| Logical bytes with a known edition | `ieee1451_4::inspectPrefix` for the 2004 or ISO 2010 layout | Complete logical input, edition and origin |
| Independently identified draft 0.9 logical bytes | [Inspect draft Basic](#draft-09-basic) | Original bytes, exact bit count, revision evidence and framing |
| Logical input ending inside a byte | `inspectPrefixBits(edition, {bytes, validBits}, result)` | Number of meaningful bits, including the Basic fields |
| Selected simple 32-byte pages | `decodePagedImage`, then inspect the logical result | Physical backup including checksum bytes |
| Single DS2430A application register and page | [Assemble a capture](#application-register-captures) for 39 logical bytes, register first | Both original regions, provenance and each status observation |
| Saved host file | [RawFile](#host-files) with explicit layout and byte ceiling | Original bytes and path, edition, bit limit and mapping outcome |
| Local device or other bounded source | Bind a region reader to `ReadSource`, then call `readSnapshot` | Read outcome, raw bytes, profile, source and generation |
| Independent bindings and ordinary node captures | [Offline node assembly](#offline-node-assembly) | All originals, including list and skipped pages, plus the exact bit limit |
| Unknown edition, unresolved container or unbound nodes | Keep the dump opaque until identified | Every region, provenance and unsupported reason |
| Remote validated port snapshot | Consume the owner's port snapshot and health directly | Remote source, channel, generation, freshness and validity |

## Offline node assembly

Use [NodeImage.h](../include/TEDS/NodeImage.h) for one logical transducer.
Supply separate expected bindings and observed captures on one route.
The owner assigns each region a unique nonzero source and each stable
capture a nonzero generation. Change the epoch on rebinding. Keep those
values, arrays and all bytes immutable until finished with the plan.
A matching URN and CRC cannot authenticate a device or detect an owner
that reuses a generation. Recheck live sources outside this offline API.

1. Select `Ieee1451_4_2004` and `Whole1451_4`. Supply the entire ordinary
   data memory from address zero per device. Confirm absence of an
   application register. Put the list binding first, then the expected
   members in any order. Keep captures in discovery order. Independent
   sensors on the route use their own single-binding requests.
2. Set limits for observed and selected nodes, links and total checked
   pages. Include list and skipped pages. The eight-bit count permits at
   most 255 other nodes. Set `requiredBits` to the exact capacity needed
   or zero to map all available bits without a minimum.
3. Call `planNodeImage(request, spans, capacity)` with caller storage for
   at most one span per checked page. On success retain the original
   request and the first `spanCount` spans together. Each names its
   source, physical bit interval, checksum page and logical start.
   The plan reports physical bytes, list bits, mapped bits and spare bits.
4. Call `assembleNodeImage(request, spans, plan.spanCount, output, writableBits)`.
   Keep both output ranges disjoint from all inputs and each other.
   On success pair the edition with `Bits{{output.data, n}, result.mappedBits}`
   where `n` is the mapped size rounded up to bytes. High guard bits are
   unchanged. The mapped extent says nothing about template closure.

For IEEE 1451.4-2004, 4.2.2, 6.2–6.4, Table 4 and Figures 5–6,
apply D035 and D036. Verify every page before publication. Read the
count after the 14-bit selector and two alignment bits. Require exactly
the other bound URNs. Preserve the list tail only in the original.
Retain an ordinary start, remove just 14 bits for continuation and
omit skipped nodes. Stop at the last listed node. An orphan continuation,
nested list, cycle, repeated link or empty assembly fails. Unsupported
starts stay raw. The [example test](../tests/test_node_image.cpp)
checks a 1,198-bit result, including bit 1,197 in the final page.

For a separate `Non1451_4` selection, supply one complete region and
strictly increasing page indices. Check and concatenate only those
pages, without interpreting selectors. No page subset is a whole-memory
1451.4 image. Both profiles use fixed working space. With N selected
nodes, M observations and P checked pages, work is O(N² + NM + P).
No partial plan or buffer is published on failure. Diagnose a bad
page by observation index, physical page index and bit offset. Retain
the originals for unchanged export on every outcome.

## Selected paged example

For a bound device, validate `ieee1451_4::PageSelection` first. Supply the
full data capacity and the device address and size of the selected range
in bytes. Require a nonzero `pageCount()` before using that count in
`planPagedStorage`. Select `StorageProfile::Whole1451_4` for the whole
device from zero or `StorageProfile::Non1451_4` for a project allocation.
The edition alone selects the transform. For repeated reads see the
[optional owner contract](consumer-integration.md#binding-and-storage-adapter).

The example below reads and maps the same preselected region, starting
at offset zero of the bound source. The caller owns the two buffers
and keeps them separate. The checked-in
[reader tests](../tests/test_reader.cpp) run this path with two capacities,
nonzero offsets and injected transport faults. The [minimal consumer](../examples/consumer/src/InspectExample.h)
reads a simulated page, checks source generation and checksum, then inspects
a resistance thermometer prefix.

```cpp
#include <TEDS/TEDS.h>

struct Observation {
    teds::ReadStatus read{teds::ReadStatus::InvalidArgument};
    teds::CodecResult mapping{};
    teds::CodecResult inspection{};
    teds::ieee1451_4::Prefix prefix{};
};

Observation inspectSelectedPages(teds::ReadSource source, std::size_t selectedBytes,
                                 teds::Buffer raw, teds::Buffer payload) {
    using namespace teds;
    using namespace teds::ieee1451_4;
    Observation out{};
    constexpr auto edition = Edition::Ieee1451_4_2004;
    Bytes dump{}, logical{};
    out.read = readSnapshot(source, 0, selectedBytes, raw, dump);
    if (out.read != ReadStatus::Ok) return out;
    out.mapping = decodePagedImage(edition, dump, payload, logical);
    if (out.mapping.status != Status::Ok) return out;
    out.inspection = inspectPrefix({edition, logical}, out.prefix);
    return out;
}
```

Only inspect the next outcome if the preceding one succeeded. On a read error
the raw scratch buffer may be incomplete. Discard it. On a mapping error the
complete physical capture still exists for diagnostics. A successful prefix
inspection yields partial data only.

For unchanged export of a larger dump, capture the whole source region
first. Keep the successful snapshot alive and pass only the selected
window to the mapper. Under the 1451.4 profile, select all data pages
from address zero. Subsets, partitions and nonzero origins require an
explicit non-1451.4 profile. Before reusing the raw buffer, copy the
entire original capture, including foreign pages,
unused bytes, stored checksums and any unparsed bits in the last inspected
byte. Rebuilding pages from the logical workspace can lose that information.

For example, the [window tests](../tests/README.md#read-only-integration-cases)
change a selector and a spare byte by opposite amounts. The same page
checksum still passes even though inspection stops at a different bit.
The checksum alone establishes neither record structure, semantic validity
nor authenticated identity.

## Application register captures

Use the [storage API](../include/TEDS/StorageImage.h) for a saved DS2430A
read. Keep two immutable buffers, eight bytes from the register read and
32 from data address zero. Assign each its own observed `CaptureKey`.
The nonzero source identifies one device in its complete binding or one
offline observation. Its nonzero generation identifies one capture.
The owner guarantees uniqueness, coherence and stable lifetimes. Matching
numbers cannot detect a mislabelled dump or authenticate a device.

For example, the following caller has one raw status byte. Pass the
original keys through independently. Never restamp a region to make it fit.

```cpp
#include <TEDS/TEDS.h>
using namespace teds::ieee1451_4;

ApplicationRegisterResult mapSaved(teds::Edition edition, DraftRevision draft,
                                   std::uint64_t container,
                                   CapturedRegion app, CapturedRegion page,
                                   CaptureKey statusKey, std::uint8_t status,
                                   Logical39& logical) {
    ApplicationRegisterCapture c{};
    c.edition = edition;
    c.draft = draft;
    c.container = container;
    c.application = app;
    c.page = page;
    c.observations[0] = {statusKey, RegisterStatusEncoding::Ds2430a, status};
    return assembleApplicationRegisterImage(c, logical);
}
```

Keep both observations when a reader brackets the capture. Leave unused
slots empty. A reader that reports a decoded flag needs `LockFlag` and
its original value. See the [two reader formats](reports/inputs/ds2430a-v1.md).

| Supplied evidence | State and outcome |
| --- | --- |
| Raw FC or flag 1, all present observations agree | `Locked`. Verify the combined checksum. A mismatch identifies page zero and leaves the destination unchanged. |
| Raw FF or flag 0, all present observations agree | `Unlocked`. The register read returned volatile scratchpad data outside 1451.4. |
| No observation, an unrecognized value, or opposing lock reports | `Absent`, `Unknown` or `Contradictory`, respectively. |

Only `result.status == teds::Status::Ok` publishes bytes. The last two
rows return `UnsupportedFormat` before conversion. The 312 available bits
include any padding. Record length, field validity and calibration remain
separate. Keep the original capture on every outcome. To export opaquely,
copy each span unchanged, retaining its key, observations, edition,
`draft` and owner `container` reference alongside the enclosing original.
An explicit `DraftRevision::Draft0_9` blocks decoding even alongside a
2004 tag. A failed parse never selects another format.

For a page plan copy the mapped bytes, change only authorized payload
bytes and call `planApplicationRegisterPage(capture, proposed, page)`
with separate output storage. It rechecks the original, compares all eight
register bytes and checksums the complete proposed payload. It cannot
authorize edits or program memory. Stage 72 owns device capture.

## Host files

The [offline inspector](../examples/README.md#offline-inspector) calls this
helper and prints the returned mapping and prefix diagnostics. Its
comparison and export commands operate on the complete original.

Compile [RawFile.cpp](../examples/host/RawFile.cpp) alongside a host client
with [RawFile.h](../examples/host/RawFile.h) on its include path and link
`TEDS::teds`. The [file tests](../tests/test_raw_file.cpp) exercise both
paths. This example accepts up to two complete pages with a 74-bit logical
limit. The owner supplies the file, its size ceiling and the selection.

```cpp
#include "RawFile.h"
#include <TEDS/TEDS.h>

void inspectFile(const std::filesystem::path& path) {
    using namespace teds;
    host::RawFile file;
    const host::Selection input{host::Layout::Paged, Edition::Ieee1451_4_2004, 74};
    if (file.read(path, 64, input) != host::FileStatus::Ok) return;
    std::uint8_t payload[62]{};
    Bits view{};
    const auto mapping = file.logical({payload, sizeof payload}, view);
    if (mapping.status != Status::Ok) return;
    ieee1451_4::Prefix prefix{};
    const auto result = ieee1451_4::inspectPrefixBits(file.selection().edition, view, prefix);
    if (result.status != Status::Ok) return;
    // Use only the fields available at prefix.stop.
}
```

Keep the regular file stable through the read. The ceiling applies to
physical file bytes, including any checksums. The host checks size before
allocation and requires the exact byte count, EOF and successful close.
The byte count must also fit in `size_t` after multiplication by eight.
A failed read preserves the prior capture. A successful read replaces it
and expires previous borrowed originals. Concurrent same-size changes
can escape detection. The path records the supplied spelling only.

- `Layout::Paged` maps every complete 32-byte page from offset zero.
  Keep the mapping diagnostic and the original checksum bytes. On success
  the view borrows the caller's separate workspace, 31 bytes per page.
  Even a short bit limit checks the last page. A checksum match proves
  neither identity nor completeness.
- `Layout::Logical` accepts an empty workspace and borrows the original.
  No checksum has been verified. In both paths the optional limit counts
  logical bits. Omitting it selects all payload bits. Zero remains zero.
  A limit above capacity returns `Truncated`. Only the explicit 2004 tag
  enables these views. All failures leave the workspace and view intact.
- Select `Layout::Opaque` for unresolved files including unknown wrappers.
  Extraction returns `UnsupportedFormat`. No header, extension or plausible
  value chooses a reader. There is no edit operation.

After any successful read, `exportOriginal(destination)` can copy the
complete capture, including damaged checksums and unknown bytes. Keep
the selection and origin separately. Use a stable, trusted directory with
hard-link support. Export creates a sibling with suffix `.teds-tmp`
exclusively, checks the write and close and links the finished file to a
new destination. Existing names including source aliases are refused.
An interruption or failed cleanup can leave the sibling behind, possibly
as another link to a successful export. Check its ownership before cleanup.
There is no crash durability guarantee. See TEDS-D072.

## Read-only projection

Use [RecordProjection](../include/TEDS/Projection.h) to keep an immutable
capture available for exact export during inspection. Bind the complete
original, including unused bytes, padding and physical checksums. Omit
the logical argument when the mapping is unknown or failed. The original
remains available under any declared edition, including `Unspecified`.
A supplied `Bits` with zero meaningful bits is a known empty range.

The owner supplies a matching original and mapping. Keep a separate
`RecordStamp` at a stable address for as long as any projection can query
it. The keys identify a source and record in the owner's inventory.
Keep paths, display names, device identifiers and port state separately.

```cpp
// One serialized access. The caller owns the stamp, original and mapping.
teds::CodecResult inspect(teds::RecordStamp& live, teds::Edition edition,
                          teds::Bytes original, teds::Bits logical,
                          teds::RecordProjection& projection,
                          teds::ieee1451_4::Prefix& prefix) {
    const auto status = projection.bind(live, edition, original, logical);
    if (status != teds::Status::Ok) return {status};
    return projection.inspectPrefix(prefix);
}
```

Before each use, obtain `const auto* view = projection.current()`.
A null result means no current borrow. For export, copy all
`view->original.size` bytes from `view->original.data` during that access.
Discard the pointer and all borrowed spans before releasing access,
rebinding or destroying the projection. Set `live.revision = 0` before
releasing or reusing either buffer. Assign a fresh nonzero revision
after a new capture, mapping or declaration. Never reuse the same three
key values while an old handle exists. Copies check the same live slot.
The library cannot detect an unreported mutation, protect concurrent
access or establish freshness at application time.

A failed bind leaves the prior projection unchanged. After a successful
bind, prefix failure leaves the new capture opaque and preserves the
caller's previous prefix. Use that result only on success. A missing
mapping gives `UnsupportedFormat`. Only `Ieee1451_4_2004` supports prefix
inspection. For that edition, a supplied `Bits{}` binds an empty range
but inspection returns `InvalidArgument` for its null data pointer.
A zero-bit limit on readable storage gives `Truncated` at bit zero.
On success the inspected logical range is
`[0, inspectedBits)`. Keep `[inspectedBits, logical->validBits)` opaque.
The [prefix](#meaning-of-a-successful-inspection) retains its stop,
selector, first ID and individual codes. A complete raw Basic exposes
eight identity bytes. A special first value exposes none.

`Missing` means the producer supplied no property. The raw path leaves
label, quantity, units, direction, transform, precision and calibration
missing. After a successful raw inspection, semantic identity is
`Unknown`. No identity or calibration decision follows. The
[cross-format rules](standards-map.md#cross-format-projection) distinguish
multiple interpretations (`Ambiguous`), lost information (`Lossy`) and
an exact value (`Exact`). No semantic producer is bound yet. There is
no writeback from a projection.

## Draft 0.9 Basic

Use [DraftBasic.h](../include/TEDS/DraftBasic.h) only when the producer
or another independent source establishes both the revision and the
logical starting point. For an image with eight FF bytes, select
`WithPreamble` to check all 64 ones and start Basic at bit 64.
Select `BasicSlice` only if you already located Basic at bit zero.
Neither choice performs any storage mapping. Keep the original file,
bit limit and provenance together on success and failure.

```cpp
using namespace teds::ieee1451_4;

// The owner has identified this logical input as draft 0.9 with preamble.
teds::CodecResult read09(teds::Bits input, DraftBasicInspection& basic) {
    return inspectDraftBasic(DraftRevision::Draft0_9, DraftFraming::WithPreamble,
                             input, basic);
}
```

On success use `basic.raw` for the unsigned codes. The serial spans
bits 103 through 127 with the preamble. A 127-bit view truncates field
4 at bit 103. Any bits after `basic.consumedBits` give
`basic.remainder == teds::Status::UnsupportedContent`. They stay opaque,
including any apparent template ID. To re-encode, copy the complete
original and pass the same revision, framing, raw fields, copy buffer
and meaningful bit count to `encodeDraftBasicRaw`. The tail and padding
survive. Failed operations leave their outputs unchanged.

Neither 64 ones nor a low ID establishes provenance. The 2004 prefix
reader still sees 16383 at bit zero and stops at 14. On the same
[eight-byte asymmetric slice](reports/inputs/draft-records-v1.md),
2004 gives manufacturer 15111 and draft 0.9 gives 2823. Missing,
beta and unknown revision tags return `UnsupportedFormat` on the draft
path. Letter semantics, registration, register mapping and draft
template definitions remain unverified.

## Ordinary Basic identity

Use the [Basic API](../include/TEDS/BasicTEDS.h) with logical bytes and
the exact meaningful bit count. The following example accepts a decoded
letter for display only when it falls within A–Z.

```cpp
#include <TEDS/TEDS.h>

bool readVersionLetter(teds::Bits input, char& letter) {
    using namespace teds::ieee1451_4;
    BasicIdentity identity{};
    const auto tag = teds::Edition::Ieee1451_4_2004;
    const auto read = decodeBasicIdentity(tag, input, identity);
    if (read.status != teds::Status::Ok || identity.versionLetterWarning) return false;
    letter = identity.versionLetter;
    return true;
}
```

On success `identity.raw` holds all five fields. Code 0 and codes 27–31
set the warning. The character is still available. No template or closing
selector is required. Keep assignment evidence from a reviewed offline
manufacturer list separately. Verify sensor authenticity with the owner.

Use `inspectBasicSelector(tag, input, selector)` for the exact value and
layout at bit 14. Only `BasicLayout::Ordinary` permits identity decoding.
Beta selectors return `Malformed` from the identity decoder. All other
nonordinary starts return `UnsupportedContent`. Both point at bit 0,
field 0. Keep the entire node, including an unresolved 16382. For a
forensic view of eight bytes use `decodeBasicRaw` separately. Those raw
slices have no ordinary field meaning after a special start.

For an offline write, prepare a `BasicRaw` tuple. Use
`encodeChr5(tag, letter, fields.versionLetterCode)` and check its status.
`encodeBasicIdentity(tag, fields, destination, writableBits)` applies the
stricter letter rule, validates every width and writes only the first
eight bytes. Keep the original on any refusal. The raw writer remains
available for exact reproduction.

## ISO mixed-mode raw operations

Use the edition established by the producer. Keep the original label and
bytes with the result. For ISO/IEC/IEEE 21451-4:2010 use
`Edition::Iso21451_4_2010`. These [paired calls](reports/prompt_38.md)
also accept `Edition::Ieee1451_4_2004`.

| Operation | Calls | Limit |
| --- | --- | --- |
| Raw Basic | Both `decodeBasicRaw` overloads and `encodeBasicRaw` | Five bit fields, including reserved values. No character conversion. |
| Logical prefix | `inspectPrefix`, `inspectPrefixBits` | A raw ID never authorizes reading a body. Keep every bit beyond the stop. |
| Ordinary pages | `decodePage`, `encodePage`, `decodePagedImage`, `encodePagedImage` | Whole 32-byte pages with a checksum and 31 payload bytes each. |

For a saved ISO page, pass the ISO tag to `decodePagedImage`, then pass
the same tag and the known meaningful bit count to `inspectPrefixBits`.
The returned byte view carries no tag. Both calls preserve prior outputs
on failure. A successful mapping can still be followed by a failed prefix.

Standalone manufacturer classification, semantic identity, checksum helpers,
capacity planning, register and node mappings, templates and projection
inspection still reject the ISO tag. File interpretation and the CLI retain
their own edition limits. Never retry under a different tag.

## Reading diagnostics

Check `CodecResult::status` for Basic, prefix and page operations.
A namespace cannot select the edition.
Use `decodeBasicRaw({edition, bytes}, raw)` for whole bytes or
`decodeBasicRaw(edition, {bytes, validBits}, raw)` for an exact bit limit.
Use `encodeBasicRaw(edition, raw, destination)` for an exact eight-byte write.

On a field error, `bitOffset` points to the field start from the low bit
of logical byte zero. `index` counts Basic fields from 0 to 4, then the
selector (5) and ID (6). A 72-bit prefix ending inside the ID reports
`Truncated`, bit 66, index 6. Page decoding locates the failing 32-byte
physical page. Page encoding locates the incomplete 31-byte logical block. Both count
blocks from zero. The application-register checksum identifies page zero
but cannot locate damage within the combined input. A coordinate that
cannot be represented or does not apply is `CodecResult::absent`. Both
are absent on success, invalid arguments, unsupported editions and short
output buffers.

Both bit-limited readers check the edition, data pointer and full declared
bit count before reading fields. For example, with nine backing bytes,
73 meaningful bits exceed the buffer. Both readers return `Truncated`
with both coordinates absent. With ten backing bytes and the same 73-bit
limit, the [worked example](../tests/test_boundaries.cpp) yields a complete
raw Basic value. Prefix inspection still needs one ID bit and reports
`Truncated` at bit 66, index 6.

`Truncated` means missing input, including a partial block passed to an
encoder. `BufferTooSmall` means insufficient output capacity. All codec
failures preserve the destination and result. Raw fields are exact.
Generic `readUnsigned` and `writeUnsigned` take a `Bytes` or `Buffer` view,
bit offset, width in bits and value. They return `Status` directly.

## Ownership and failure contract

- `Bytes` and `Buffer` borrow storage. Use distinct, stable source, scratch,
  output and active application records. Keep them alive through every use.
  Do not point a published record into scratch that the next request can overwrite.
- Bind one address space to each `ReadSource`. The context supplies any chip,
  node, lock, time limit and expected generation. The callback completes
  synchronously and never retains a buffer. Use an asynchronous owner's
  worker or pass its completed capture directly. Avoid blocking a real-time task.
- `readSnapshot` checks the requested interval, nonzero transfer bound and
  destination size before I/O. It submits at most
  `ceil(count / maxTransfer)` reads of contiguous chunks. There are no retries.
  The callback must cap every access to the supplied buffer, enforce cancellation
  and check source stability. Return `SourceChanged` on replacement. Reject
  results that became stale before publication, including after the last read.
- Set the optional trailing `ReadSource::check` callback to test a connection
  generation, deadline or cancellation using the same context. It runs once
  before the first transfer and after every successful full transfer, including
  the last. A non-`Ok` result stops the read. Without this callback the owner
  still handles source stability. Serialize access or detect mutation and
  recheck freshness at admission. This API cannot make a changing source atomic.
- A non-`Ok` transfer status takes precedence over its byte count. For `Ok`,
  a short count returns `ShortRead` and an excess returns `TransportError`.
  The first failure ends the call immediately. The snapshot keeps its
  previous pointer and size. Discard scratch even if the last transfer
  filled it before the owner check failed. The previous view carries no
  guarantee of freshness. Keep the source identity and both connection
  and configuration generations with each observation. Compare them with
  the current binding before use. Rebinding for a new read must leave
  earlier observations tied to their original source and generations.
- `decodePagedImage` needs complete selected pages with the simple checksum
  mapping. It verifies every page before copying any payload. Both destination
  and view remain unchanged on error. Per page budget 32 raw and 31 logical
  bytes when retaining both. A single-page reader may use `decodePage`.
  For a full 1451.4 simple mapping include every data page from address 0,
  even unused pages. Page subsets, partitions and nonzero origins belong to
  a separate explicitly selected profile outside 1451.4 (TEDS-D036).
  Keep foreign and register regions out of this simple mapping.
- `decodeApplicationRegisterImage` verifies the checksum across the eight
  register bytes and the 32-byte data page. It cannot verify lock state.
  Require independent evidence of a locked register on the same device
  before interpreting the result as 1451.4 Basic TEDS. Report unlocked
  data as outside 1451.4 and keep unknown status explicit (TEDS-D037).
- For an offline inverse, `encodePagedImage` accepts a nonempty multiple of 31
  bytes and writes 32 bytes per block into a separate buffer. Preserve unknown
  tails yourself. There is no implicit fill. Both transforms reject overlapping
  input and written output ranges with `InvalidArgument`. Adjacent ranges work.
  Empty checksum verification also returns `InvalidArgument` and leaves the
  boolean unchanged. An empty sum can still generate a checksum of zero.
- `inspectPrefix` requires one of the [two explicit tags](#iso-mixed-mode-raw-operations).
  The caller supplies the edition. A wrongly labelled dump can still look plausible.
  On failure ignore any previous output. For eight logical bytes it reports
  only what was available. It cannot determine whether a longer record was cut
  at that exact boundary.

## Meaning of a successful inspection

| Stop | Consumed bits | Interpretation |
| --- | ---: | --- |
| SpecialManufacturer | 14 | The first 14 bits hold a special use value, not a manufacturer (IEEE 1451.4-2004, 6.3.1, Table 4). Only `basic.manufacturerId` is set. The following bits are not Basic TEDS fields. |
| BasicOnly | 64 | Only the eight raw bytes are present. Completeness is unknown. |
| OtherSelector | 66 | Selector is available. Additional bits remain opaque. |
| StandardTemplate | 74 | Selector zero and raw ID are available. The body is unparsed, even for known IDs. |

These stops apply only to the public prefix calls. The internal
[framing loop](architecture.md#ieee-14514-2004-framing) checks a separate
meaningful-bit view from the beginning. With 64 bits it reports a missing
descriptor. With 74 bits and a complete IEEE ID it still needs a body
definition or a verified extent to advance. The internal
[record traversal](architecture.md#bound-records) can apply caller-supplied
definitions. It adds no template lookup to the public prefix calls.
For a complete 2004 record with one sensor use the
[voltage API](templates.md#voltage-output-sensor) for Template 30,
[current-loop API](templates.md#current-loop-sensor) for Template 31
or [bridge API](templates.md#bridge-sensor) for Template 33.
For an isolated [Template 40 table](templates.md#calibration-table)
use `decodeCalibration40`. It keeps point order and both raw codes.
The caller supplies point capacity and separate workspace.
For [Template 41](templates.md#polynomial-calibration) use `decodePolynomial41`.
Set separate segment, per-segment term and total term limits. Allocate
the two output arrays and workspace separately. Keep the original image
for unchanged export. An empty table or segment must never be applied.
For an isolated [Template 42](templates.md#frequency-response) use
`decodeFrequency42` with a processing limit and a separate output capacity.
Each point carries Hz, signed percentage deviation and both raw codes.
Test each optional value independently before use.

`Uninspected` is the initial state. Use `inspectPrefixBits` when the last
byte contains padding. After the edition and data pointer checks, a count
outside the buffer or below 14 bits returns `Truncated`. A value outside
17–16381 stops at bit 14: 1 starts a Node-List, 2 free-form TEDS, 4 memory
continued from the previous node, 16382 a user-defined template and 16383
means skip the rest of this node. 10 and 14 are reserved by the beta format;
the other values are reserved for future use. Use `decodeBasicRaw` when the
raw 64-bit pattern is needed for diagnostics. For an ordinary ID, fewer than
64 bits is truncated, 64 bits yields `BasicOnly`, 65 is truncated and 66
suffices for a nonzero selector. Selector zero needs 74 bits. A nine-byte input only provides 72.
An incomplete field never borrows bits from padding. On error the previous
result stays unchanged. The original tail starts at bit `consumedBits`,
often inside a byte. Never byte-align it, search for another ID or re-encode
from the partial result. An all-zero page passes the additive checksum and
has the future-use value 0.

The [IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf)
on printed pages 8–10 and the [template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
on pages 1–2 motivate these limited operations. IEEE 1451.4-2004 defines the
selector of descriptor in 6.5.1 and Figure 7; the tutorial's reference to 6.4
uses older numbering. An ID after selector 0 is reported as read. Only 25–43
are IEEE templates in the 2004 edition (Table A.1). The tutorial gives four
draft 0.9 examples (Tables 20–23, pp. 18–19).
Both inspectors set `templateIdOutOfRange` for IDs
outside 25–43 while preserving `StandardTemplate` and the raw ID. The flag
is false at other stops. Interpret draft 0.9 IDs only on a draft path with
positive draft evidence (TEDS-D041). See the [clause map](ieee1451-4.md) for
evidence, open points with their decisions and the limits of the vendor
comparison.
