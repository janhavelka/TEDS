# From bytes to a transducer record

For the synthetic load cell, the reader reports **raw template ID 33
from bits 66–73**. Inspection stops before bit 74.
It cannot tell the application how to convert a sample into force. Keep the
[existing reader](reader-api.md) usable on its own. The same logical input
can feed a selected decoder without repeating capture or acquiring
hardware. This comparison covers [the reviewed source and peer revisions](reports/prompt_1.md).

## Follow one capture

The [replay](reports/reader-walkthrough.md) uses the synthetic bridge prefix
from [testRead](../tests/test_reader.cpp). Both use `readSnapshot` and
`decodePagedImage`, as does the [packaged example](../examples/consumer/src/InspectExample.h).
The replay calls `inspectPrefixBits` with exact bit limits. The reader
test passes whole bytes to `inspectPrefix` for ID 33. The packaged
[projection](../include/TEDS/Projection.h) uses bit limits 64, 73 and 74
for ID 37. These inputs establish no sensor body.

1. The host checks a 128-byte file and retains the dump. A simulated port
   supplies the same bytes via `readSnapshot` in nine 13-byte chunks and
   one 11-byte chunk. The port borrows the file buffer. The caller owns
   separate buffers for the first capture, the pending read and each mapping.
2. With `Edition::Ieee1451_4_2004`, `decodePagedImage` checks all four
   pages before copying 124 payload bytes. It returns a view into the
   caller's destination. An MCU with logical bytes can start at step 3
   without making any transfer or checksum claim.
3. `inspectPrefix({edition, logical}, prefix)` accepts whole bytes.
   Use `inspectPrefixBits(edition, {logical, validBits}, prefix)` when
   the final byte includes padding. The five raw fields are manufacturer
   0x1234, model 0x2345, letter code 0x12, version 0x2A and serial 0xABCDEF.
   The caller supplied the edition. The numbers are synthetic.
4. With exactly 64 bits, inspection stops at `BasicOnly`. Bits 64–65
   hold selector zero. At 73 bits the ID is short (`Truncated`, bit 66,
   field 6). At 74 bits the stop is `StandardTemplate`, ID 33, range flag
   clear. Preserve everything from bit 74, including bits 2–7 of logical
   byte 9. There is no search for a following selector or proof of termination.
5. On a second read the simulated owner changes generation during the last
   transfer. The final check returns `SourceChanged` even with identical
   bytes. Discard pending scratch. The previous view is intact in its own
   buffer, but it belongs to the old connection. The owner must reject it
   again at use, invalidate settings for the affected channels and acquire
   new evidence. Other ports keep their own state.

## Where a caller must stop

| Boundary | Contract checked against source | Cases in the checkout |
| --- | --- | --- |
| [Transfer](../src/ReadSource.cpp) | Bind one stable region. Keep context and buffers alive throughout the synchronous call. The callback retains nothing. Missing arguments, zero bounds, a crossing interval or short scratch fail before I/O. Optional `check` runs before reading and after each full chunk. | [testRead](../tests/test_reader.cpp) covers offset overflow, cancellation, timeout, replacement and no retry. Without a check, the owner still guards stability and deadlines. |
| Transfer result | `ReadResult` carries a per-call count. A non-OK `ReadStatus` wins over that count. Short success becomes `ShortRead`, excess becomes `TransportError`. Only exact completion publishes a borrowed view into scratch. Keep richer driver diagnostics in the binding. | The fake reports 12 and 14 for a 13-byte request, then an explicit timeout with 14. A failed view update cannot protect backing bytes reused as scratch. |
| [Mapping](../src/StorageImage.cpp) | Keep the complete physical capture even on failure. Reject overlap, partial pages and short destinations. A checksum mismatch identifies the physical page start in bits and page index. Destination and view stay unchanged. | [Reader](../tests/test_reader.cpp) flips a bit in every byte of 128 and 512 bytes. [imageMapping](../tests/test_boundaries.cpp) covers overlap and adjacency. |
| [Basic](../src/BasicTEDS.cpp) and [prefix](../src/Prefix.cpp) | `decodeBasicRaw` preserves all 64 bits, including reserved patterns. The inspector stops after 14 bits for a first value outside 17–16381. Only that value is present. Nonzero selectors stop at 66. Selector zero preserves every ID and flags values outside 25–43. | [Foundation](../tests/test_foundation.cpp) checks all ones. [testPrefix](../tests/test_reader.cpp) covers special values, all 256 IDs and unsupported editions. [prefixes](../tests/test_boundaries.cpp) checks bit cuts. |
| Codec result | Check `CodecResult::status` before using outputs. Failure preserves them. Where available, `bitOffset` and `index` locate the field or block in the supplied stream. `BufferTooSmall` concerns output capacity. `Truncated` concerns input. | A previous successful prefix survives a failed inspection. A successful partial stop never licenses an edit or supplies calibration. |

## Change one choice at a time

Hold the synthetic logical prefix fixed. Check compatibility at the boundary
that changes. The [architecture](architecture.md#read-paths) separates these
choices even where only an offline substitute exists.

| Change | Affected calls or checks | What stays the same |
| --- | --- | --- |
| File to callback | Replace host I/O with `ReadSource` and `readSnapshot`. With logical RAM skip both capture and mapping. | The same prefix caller sees the same bit cuts in the replay. |
| Chip profile only | Rebind the exact profile, identity, region limits, timing and transfer budget. The [driver replay](../tests/test_onewire_read.cpp) uses `Reader::capture` on a simulated bus with `Ds2431A2Plus` and original `Ds24b33`. At a 13-byte limit each pass takes 10 or 40 reads respectively. | Check all 4 or 16 pages with `decodePagedImage`. Reuse the same prefix inspector. The core needs no chip API. |
| Mapping only | Repack the same first 39 logical bytes offline as eight register bytes and a data page. Call `decodeApplicationRegisterImage` instead of simple page extraction. The combined checksum passes and the page alone fails. | Same logical prefix caller. Preserve both regions. A physical claim separately needs observed lock on that device. Unlocked data is outside the profile and unknown lock stays unresolved. |
| Edition only | On retained logical bytes `Ieee1451_0_2024` returns `UnsupportedEdition`. The two [paired tags](reader-api.md#iso-mixed-mode-raw-operations) give the same raw prefix. Mapping also requires its own explicit supported tag when starting from a dump. | No callback or fallback. Keep the same input and reporting path. IEEE 1451.0 requires a separate family reader and access metadata. |
| Select sensor definitions | Supply a complete record. The [same caller](../tests/test_sensor_audit.cpp) reads the bridge with either catalogue. With only 33 enabled, an initial 30 or 31 stops at bit 74 and leaves its tail opaque. | Only the [selected definitions](../tests/sensor_selection.cpp) change. Capture, mapping, raw Basic and prefix calls stay independent. |

A selected page or nonzero device origin cannot establish whole-memory
coverage. The four leading bytes in `testRead` exercise a region offset.
For the 2004 simple profile require every page from device address zero,
including unused pages (D036). Never infer the mapping from capacity.

## Who owns the result

The [consumer matrix](consumer-integration.md#build-and-ownership-audit)
describes integration choices. Product bindings and publication are design
only. A file supplies declared data even with valid checksums. A manual
profile bypasses parsing. Only a physical owner can add an observed ROM,
route and capture outcome. Keep these separate from Basic identity,
registration, authentication, port and channel.

| Caller | Ownership and checks | Can omit |
| --- | --- | --- |
| PC file | The application bounds reads, identifies the container and preserves original bytes, provenance, edition and bit limit. Unknown wrappers stay opaque. File errors stay with the host. | Driver, board, adapter and network. A logical file also skips page mapping. The [file tools](../examples/README.md#host-files) support raw images. Named containers remain open. |
| Standalone MCU | The caller lends immutable memory for each use. Copy fields or retain the entire backing store while views survive. A supplied buffer alone says nothing about transfer success. | File I/O, firmware framework, transport and template definitions for raw inspection. |
| FieldCore | Select reviewed pins in the product build manifest and regenerate configuration. Its port owner schedules discovery separately from sampling and owns buffers, validity and settings. | Unrelated products omit TEDS. A declared image needs no memory binding. Check enabled and omitted builds in the product. |
| SensorCore | Compile one provider. One owner holds an immutable observation per port shared across channel keys. It tracks source, both generations and acquisition health. Recheck before publication and application. | Manual profiles need no codec. Offline imports omit physical access. A read path needs no provisioning. |
| Local MachineCore | A local service holds the capture outside control deadlines. Match the live sample's port, connection, configuration, units and operating limits before admitting any settings at a safe boundary. | Remote transport and, for declared data, chip access. ADC sampling stays independent of TEDS. |
| Remote-only MachineCore | The publisher copies module, port, channel, identity provenance, generations, validity, health, acquisition time and calibration revision. The receiver owns its copy and checks source session, sequence and freshness. Reject stale or incomplete updates even with a higher sequence. | Both libraries, local bus, borrowed pointers and raw bytes. The product supplies communication. No local read fallback. |

For [SensorCore adoption](consumer-integration.md#adoption-status), require a
reviewed release tag, exact normative edition and images from at least two named
independent editors for every template the release lists as supported.

For a future physical port the serialized owner binds route, bus binding
epoch, ROM, connection and configuration generations. A backend replacement
invalidates the binding even if both port counters match. The [simulated adapter](reports/prompt_39.md)
keeps counts, transport and cleanup evidence, checks participation and
compares two fresh complete captures under one lease. Stop on disagreement
or failed cleanup. A single successful `readSnapshot` cannot establish that
coherence. Recheck at publication and use (39–40 and 60).

## What remains beyond the prefix

Use [decodeBridge33](../include/TEDS/Bridge33.h) on a complete ordinary
bridge record. It reports configuration, physical and electrical ranges,
impedance, excitation, calibration metadata and the original bit view.
An unsupported second body prevents a complete decode. Keep the input
for diagnosis. The [sensor audit](reports/prompt_18.md) checks partial
inspection separately. Independent worksheets cover the [calibration table](reports/prompt_19.md),
[polynomial](reports/prompt_20.md) and [frequency response](reports/prompt_21.md)
in isolation and after Template 30. Published handoffs, [broader sensor
pairing](prompts/22_audit-calibration.md) and independent editor exchange
remain open.
Only the application decides whether calibration fits the measurement chain.

Today `writeUnsigned`, `encodeBasicRaw` and `encodePagedImage` operate on
caller memory. The last requires whole 31-byte blocks and adds no fill.
Keep the original. Never reconstruct a record from a prefix. A future
[offline edit](prompts/33_lossless-record-editor.md) needs known field
extents and roles, measurement, full validation after re-encoding and
unchanged unrelated bits. No programming permission follows.

[Physical maintenance](consumer-integration.md#identity-and-write-safety)
separately requires owner authorization, a durable original and immutable
approved image, preflight of every affected unit, driver verification and
full readback. An interrupted update can pass checksums. Block admission
until explicit reconciliation of pending effects. Never replay automatically.

## Compatibility decisions

Keep the [portable sources](../cmake/TEDSSources.cmake) and
`TEDS::teds` independent of chip headers, GPIO, firmware and network clients.
The raw replay needs only the original five sources and standard C++17. The optional
`TEDS::onewire` target tests the region contract without a driver (D054). Preserve the current
development API under D049–D051 and D060–D061.

- The original `78737c8` caller used pointer/count bit and Basic operations,
  `inspectPrefixBits(LogicalImage, count, result)` and direct `Status`
  returns for prefix inspection. Migrate to borrowed views, explicit tags,
  `Bits` and `CodecResult` for field and page diagnostics. Replace
  `encodeLegacyPage` and `decodeLegacyImage` with
  `encodeApplicationRegisterPage` and `decodeApplicationRegisterImage`.
  Both now take an edition and return `CodecResult`.
  Keep the existing `ReadSource` callback shape and transfer statuses.
- AT21CS11 separates driver binding, bus generations and transfer phases.
  Retain driver detail at the owner and keep command confirmation in tools.
  Its single-wire protocol cannot supply a Dallas 1-Wire binding.
- TMP1x2 keeps board choices in examples and exposes typed device errors.
  Keep board configuration outside the codec and separate transfer errors
  from parse locations. No device lifecycle or in-progress token is needed.
- TMP11x distinguishes header and linked versions. TEDS exposes the full
  generated `teds::VERSION` string. Verify the selected package and build
  independently. No linked runtime version function is implied.
- OneWireEEPROM owns commands and chip geometry. The stage 1 comparison
  covered ROM and CRC helpers only. The [ordinary reader](consumer-integration.md#ordinary-memory-reader)
  uses a separate driver pin. A matching ROM CRC says nothing about
  payload integrity. The mapper still works without the driver.
