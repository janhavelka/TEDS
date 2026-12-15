# Mixed-mode TEDS: format baseline

Source evidence: [IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf),
printed pages 8–10 (figures 5 and 6), and [template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf),
pages 1–3. These are public explanatory sources, not the complete normative
edition. IEEE 1451.4-2004 and ISO/IEC/IEEE 21451-4:2010 require normative
comparison and independent images before a conformance claim.

## Implemented primitives

The core entry header is `TEDS/TEDS.h`. The current development API is not
a frozen release contract.

| API | Behavior |
| --- | --- |
| readSnapshot | Read one selected region through a bounded synchronous callback with optional owner checks. The result view changes only on success. Scratch may contain partial data on failure. |
| decodePagedImage | Check all selected 32-byte pages, then extract 31 bytes per page, preserving input and unparsed content. |
| encodePagedImage | Build one or more simple pages from whole 31-byte blocks. Both multi-page transforms reject overlapping input and output. |
| inspectPrefix / inspectPrefixBits | Explicit byte or bit limit and 2004-layout selection, raw identity and the first selector or standard ID when available. See [stop reasons](reader-api.md). |
| readUnsigned / writeUnsigned | 1–64 bits, LSB-first within bytes and field. Explicit byte count and bit offset. Reject invalid width, overflowing offset, short buffer and unrepresentable writes before changing output. |
| decodeBasicRaw / encodeBasicRaw | Pack/unpack the fixed eight logical bytes; keep raw five-bit version-letter code and reserved manufacturer patterns. No implicit character table or normative validity claim. |
| isOrdinaryManufacturerId | Numeric range helper (17 through 16381); not proof of registration or identity. |
| checksum8 / checksum8Valid | Additive two's-complement checksum. Generation on empty input returns zero. Verification requires at least one byte. |
| encodePage / decodePage | Explicit selected 32-byte image mapping; checksum at byte zero, 31 logical bytes. Reject bad checksum before modifying payload. |
| encodeLegacyPage / decodeLegacyImage | Single DS2430A arrangement, separate 8-byte application register plus 32-byte data page. Checksum covers both regions; decode produces 39 logical bytes. Image operations only, never programs OTP. |
| planPagedStorage | Calculate logical rounded bytes, available payload, required physical bytes and pages, fit and exact spare capacity under the simple 32/31 mapping. Does not determine record grammar, node-list overhead or partitions. |

Result arguments remain unchanged on failure. Read scratch is temporary and may change. Raw buffer pointers
must address the declared number of bytes; no portable API can check the actual
size of a caller's allocation.

## Basic identity bit map

| Offset from logical stream start | Width | Meaning |
| ---: | ---: | --- |
| 0 | 14 | Manufacturer ID |
| 14 | 15 | Model number |
| 29 | 5 | Raw Chr5 version-letter code |
| 34 | 6 | Version number |
| 40 | 24 | Transducer serial number |

Bit offset zero is the least significant bit of the first logical byte. Reserved
manufacturer values are not ordinary transducer IDs and may have special
format meaning. Decode raw values without claiming a valid sensor. The
Chr5 character mapping, reserved cases and normative semantic validation are
deliberately pending; preserve the five-bit code. Do not confuse the Basic TEDS
serial with a 1-Wire ROM or firmware board identity.

## Next sections and scalar types

The public tutorial describes a two-bit descriptor selector, an eight-bit
standard-template identifier when the selector denotes an IEEE template, and
an extended final selector for user data. Complete selector, termination and
unknown-section handling require the normative edition. A template's constants
may consume no bits. Stored fields can cross byte boundaries.

The standard-template research identifies unsigned integers, Chr5, ASCII,
date (days from 1998-01-01), single-precision values, linear and logarithmic
compressed resolution encodings, and enumerations. Do not implement guessed
rounding, saturation, invalid values or range endpoint behavior. Record each
type's normative mapping, unit interpretation and tests. The
[template catalogue](templates.md) lists the tutorial’s Table 2 identifiers. See the [clause map](ieee1451-4.md) for conflicting ranges and registration limits.

## Physical image rules

A simple single-node page contains one checksum and 31 logical bytes. The
checksum makes the sum of the 32 bytes zero modulo 256. The single DS2430A
application register is logically prepended, and its eight bytes also
participate in the data-page checksum. These are distinct from the 1-Wire
device's bus CRC. A valid checksum is not a valid or authenticated TEDS record.

The 32-byte page helper transforms exactly one page; it does not choose which
pages are TEDS pages or identify a node. It does not strip unknown metadata,
fill memory, change protection or authorize a write. Multi-node arrangements
must be implemented separately with reviewed node-list semantics. The
[capacity note](teds-memory-budget.md) records planning assumptions and
the difference between logical and physical images.
