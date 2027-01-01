# Mixed-mode TEDS: format baseline

Normative source: IEEE 1451.4-2004, checked against the licensed text in the
[standards fact audit](audit-2026-12-16-standards.md). ISO/IEC/IEEE
21451-4:2010 reprints that text with the same page numbers. Locators below
name the IEEE edition. The [IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf),
printed pages 8–10 (figures 5 and 6), and the [template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf),
pages 1–3, remain public explanations; where they differ, the standard
governs. A recorded clause fact is source evidence, not implemented
behaviour, a passing test or a conformance claim. A conformance claim still
needs independent images.

## Implemented primitives

The core entry header is `TEDS/TEDS.h`. The current development API is not
a frozen release contract. Select the publication explicitly. The [raw Basic,
prefix and ordinary page calls](reader-api.md#iso-mixed-mode-raw-operations)
accept both `Ieee1451_4_2004` and `Iso21451_4_2010`. Other published
mixed-mode operations require the 2004 tag and return `UnsupportedEdition`
for ISO. Bit I/O and transfers are independent of edition. Historical
Basic uses a separate draft revision and explicit framing (D113).

| API | Behavior |
| --- | --- |
| readSnapshot | Read one selected region through a bounded synchronous callback with optional owner checks. The result view changes only on success. Scratch may contain partial data on failure. |
| decodePagedImage | Check all selected 32-byte pages, then extract 31 bytes per page, preserving input and unparsed content. |
| encodePagedImage | Build one or more simple pages from whole 31-byte blocks. Both multi-page transforms reject overlapping input and output. |
| inspectPrefix / inspectPrefixBits | Explicit byte or bit limit and 2004-layout selection, raw identity and the first selector or standard ID when available. See [stop reasons](reader-api.md). |
| readUnsigned / writeUnsigned | 1–64 bits, LSB-first within bytes and field. Borrowed `Bytes` or `Buffer` and zero-based bit offset. Reject invalid width, overflowing offset, short buffer and unrepresentable writes before changing output. |
| decodeBasicRaw / encodeBasicRaw | Pack/unpack the fixed eight logical bytes; keep raw five-bit version-letter code and reserved manufacturer patterns. No implicit character table or normative validity claim. |
| inspectDraftBasic / encodeDraftBasicRaw | [Draft 0.9 raw Basic](reader-api.md#draft-09-basic) only. Informative Annex I places the five fields at 0, 12, 28, 33 and 39 in a Basic slice. Add 64 for the preambled form. |
| isOrdinaryManufacturerId | Numeric range helper (17 through 16381, Table 2 and 6.3.1); not proof of registration or identity. |
| inspectBasicSelector | Classify the first 14 bits without interpreting any alternate layout. |
| decodeBasicIdentity / encodeBasicIdentity | [Ordinary fields](reader-api.md#ordinary-basic-identity) at an exact bit limit. Leave the tail untouched. |
| decodeChr5 / encodeChr5 | Convert a single Table 9 character in either direction. |
| checksum8 / checksum8Valid | Additive two's-complement checksum (6.2.2). Generation on empty input returns zero. Verification requires at least one byte. |
| encodePage / decodePage | One-block wrappers around the paged transforms with checksum at byte zero, 31 logical bytes. Reject bad checksum before modifying payload. |
| encodeApplicationRegisterPage / decodeApplicationRegisterImage | Application-register arrangement of 5.1.2 and 6.2.2, as on the DS2430A: separate 8-byte register plus one 32-byte data page. Checksum covers both regions; decode produces 39 logical bytes. Image operations only, never programs or locks the OTP register. |
| measure / encode / decode Resistance32 and Divider39 | [Single-sensor records](templates.md#resistance-and-divider) under D090. Explicit resistance precision or assigned versus stored divider ratios. |
| measure / encode / decode Thermocouple36, Rtd37 and Thermistor38 | One [thermocouple](templates.md#thermocouple), [RTD](templates.md#rtd) or [thermistor](templates.md#thermistor) record through closure. Preserve reference choices and raw bits. The application evaluates curves and applies compensation. |
| assembleApplicationRegisterImage / planApplicationRegisterPage | [Offline DS2430A captures](reader-api.md#application-register-captures) require one source, generation and confirmed lock. Plans preserve all register bytes. |
| planPagedStorage | Calculate logical rounded bytes, available payload, required physical bytes and pages, fit and exact spare capacity under the simple 32/31 mapping. Does not determine record grammar, node-list overhead or partitions. |

Basic, prefix and page operations return [`CodecResult`](reader-api.md#reading-diagnostics)
with status and zero-based field or block location. `Bits` bounds meaningful
input independently of its backing bytes. Short input returns `Truncated`.
Short output returns `BufferTooSmall`. Raw operations never round or clamp.
Result arguments remain unchanged on failure. Read scratch is temporary and may change. Raw buffer pointers
must address the declared number of bytes; no portable API can check the actual
size of a caller's allocation.

## Basic identity bit map

Source: 5.1.1, Tables 2 and 3 (pp. 10–12). Basic TEDS and all other TEDS
data are written and read lsb first.

| Offset from logical stream start | Width | Meaning |
| ---: | ---: | --- |
| 0 | 14 | Manufacturer ID |
| 14 | 15 | Model number |
| 29 | 5 | Raw Chr5 version-letter code |
| 34 | 6 | Version number |
| 40 | 24 | Transducer serial number |

Bit offset zero is the least significant bit of the first logical byte. Do
not confuse the Basic TEDS serial with a 1-Wire ROM or firmware board
identity.

In Basic TEDS, model 32767, version number 63 and serial 16777215
are ordinary values in both directions. Table 2 includes them
and 7.1.4 keeps Basic outside template UnInt semantics (TEDS-D067).
See the [2004 diagnostics and offset check](reports/mixed-mode-evidence.md).

The first 14 bits are the manufacturer or special use selector (6.3.1,
Table 4, pp. 18–19). Values 17–16381 name a manufacturer from the IEEE list;
only then do the other 50 Basic TEDS bits follow (6.5, p. 20). The special
values are:

- 1: this node holds the Node-List.
- 2: the rest of the memory is free-form TEDS outside this standard.
- 4: the rest of the memory continues the previous node's memory; the
  selector itself is not appended.
- 16382: a user-defined template added to a transducer that has a
  manufacturer's Basic TEDS. The manufacturer test of Figure 7 also admits
  it, but the text does not say where that Basic TEDS is. A reader stops and
  keeps the node raw; it decodes the node only with a caller-supplied user
  description file and its validation code (TEDS-D027).
- 16383: do not read the rest of this node; continue with the next node in
  the Node-List.
- 10 and 14 were used by the beta format and shall not be used. 0, 3, 5–9,
  11–13 and 15–16 are reserved for future use.

Chr5 (7.4.5.2.5, Table 9, p. 35) defines all 32 codes: 0 is a space, 1–26
are A–Z and 27–31 are five punctuation characters. Table 2 limits the Basic
TEDS version letter to A–Z, but the J.2 example on p. 382 uses a space.
Semantic decoding keeps the five-bit code and character and sets a warning
for space or punctuation. Semantic encoding accepts A–Z only (TEDS-D030).
The raw interface preserves every in-width code.

## Record structure

The internal [framing binding](architecture.md#ieee-14514-2004-framing)
implements the ordinary sequence in both directions. The [worksheet](reports/inputs/selector-binding-v1.md)
uses mock body definitions and manufacturer widths. The separate
[runtime worksheet](reports/inputs/runtime-binding-v1.md) checks field
traversal, rollback and occurrence boundaries against independent bytes.
The [extension worksheet](reports/inputs/extensions-user-data-v1.md)
exercises pinned manufacturer definitions and an explicit user code
in synthetic records. Production files and actual node placement remain
open. A standalone Basic identity
can be read independently. An ordinary sequence needs at least one
template before closure (5.2, A.2, D077).

After the Basic TEDS, a 2-bit selector of descriptor comes before each
template, and a new one shall follow after every template (6.5 and Figure 7,
pp. 20–21). Its values (6.5.1, pp. 21–22):

- 0: an IEEE template follows. Its template ID has 8 bits (7.2.2 and the
  A.5 listings). The 2004 edition defines IDs 25–43 (Table A.1, p. 126); no
  2004 text assigns 0–24. The [tutorial examples](ieee1451-4.md#tutorial-discrepancies-resolved)
  cover only four historical IDs (Tables 20–23, pp. 18–19).
  The prefix preserves the raw ID and `StandardTemplate`
  stop, setting `templateIdOutOfRange` outside 25–43. Interpret draft 0.9 IDs only
  on a draft path with positive draft evidence (TEDS-D041).
- 1: a template of the manufacturer named by the Basic TEDS follows. That
  manufacturer's description file defines the ID width (7.2.2).
- 2: a new 14-bit manufacturer or special use selector follows, then a
  template of that owner. With 16382 the user defined the template, and the
  user-defined TEDS shall include a validation code for its description file.
  Writers emit 16382 only through an explicit user-template path (TEDS-D027).
- 3: a 1-bit extended selector follows. Value 1 means 7-bit ASCII user data
  in all remaining bits (Figure 7). Value 0 is called a free-form TEDS in
  6.5.1 but an Embedded Template in 6.5 and Figure 7; the text conflicts, and
  it gives that section no length. A reader stops at extended selector 0
  with a distinct status and keeps the remaining bits raw; writers never
  emit it (TEDS-D028).

A.2 (p. 127) makes the Basic TEDS, the selector before the template, the template
ID, the selector after it and the extended selector a required minimum. There is
no other terminator. User data after extended selector 1 has no length field and
runs to the end of the memory (Figure 7). The length in 7.4.12.1 belongs to
a separate property. Writers end every record with
selector 3 and extended selector 1, add any requested user text and fill the rest
of the memory with zero bits (TEDS-D064). A reader takes the remaining bits as
7-bit user text, drops trailing zero characters and a final zero group shorter
than 7 bits, and reports any other remainder as user data (TEDS-D029). The
standard calls a sequence of templates template concatenation (7.2.3), for example
an IEEE template, then a manufacturer template, then a user template. A parsing
error invalidates that template and all later ones; earlier templates stay valid
(7.2.4). Equally tagged properties in different concatenated templates stay
separate (7.4.13).

A property with an assigned value reads no bits, whatever its bit count
(7.4.8). Stored fields can cross byte boundaries. SelectCase reads its width
and runs the matching case (7.3.3). Some Annex A selectors leave codes
without a case, and 7.3.3 does not say what a reader does with them. An
undefined code fails that template with an explicit status, which
invalidates it and later templates while earlier ones stay valid (7.2.4).
The raw bits are preserved, and writers reject the code (TEDS-D032).

## Internal scalar limits

The [internal operations](architecture.md#internal-field-conversions) have
[synthetic mechanism tests](../tests/test_scalar.cpp). They assign no
type numbers, unit definitions, character mapping or edition semantics.
The caller selects unsigned or two's complement (1–64 bits), binary32
or an increasing scale (1–32 bits). An explicit flag excludes the maximum
raw code. Reads retain that pattern as `Excluded` and other binary32
infinities and NaNs as `NonFinite`. Only `Numeric` supplies a number.

Real conversions require IEC 60559 arithmetic with at least 53 bits of
double precision, round to nearest and gradual underflow. Linear decoding
uses a positive step and one final rounding. When the math library rounds
the product before addition, split the normalized step and index, carry
the product and addition residuals and allow cancellation before scaling
back. The [mixed-mode audit](reports/prompt_14.md) includes tests for a
finite sum with an overflowing intermediate product, near cancellation
and halfway values displaced by a subnormal.

Geometric decoding uses
a positive normal start times a power of a ratio above one. When either
the power or the scaled value approaches the upper limit of double,
use normalized products with a separate binary exponent and a rounding
residual. Recover the residual by fused multiply-add or the same split.
Correct double rounding on x87. This takes at most 32 squaring steps.
Code zero returns the geometric start.
Other powers use the host power function.
Reject non-finite endpoints, collapsed ranges and scales too fine
for reliable separation. With more than two linear codes, require a step
larger than the gap below the largest endpoint magnitude. For multiple
geometric codes require a ratio at least four double epsilons above one.
Check target math behavior before binding production parameters.

An unsupported conversion returns `UnsupportedFormat`. Non-finite
requests and scale parameters return `NonFinite`. A finite request
outside the usable interval returns `OutOfRange`. For a successful real
request, `error` is the decoded value minus the request in the supplied
unit. Check the rounding residual when computing this difference.
Use the raw code for exact export. Character access checks the full
declared extent, then the index and selected code. Enumeration lookup
returns `OutOfRange` for a missing entry and leaves the original code
available to the caller. All failures preserve outputs.

## Scalar types

Clause 7.4.5 and Table 7 (pp. 32–38) define the data types:

- UnInt is an unsigned integer. Date counts days from 1998-01-01, which is
  day 0. For both, all ones means the property is not used. The note on the
  14-bit Date range understates it; do not copy it into fixtures.
- Bit_Digit is a 2-bit code for 0, 1, x or comma (Table 8); BitBin is an
  array of them. ASCII uses 7 bits per character and Unicode 16.
- String5, String7 and String16 read a length field of the stated width,
  then that many Chr5, ASCII or Unicode characters (7.4.5.2.8).
- ConRes is start + step × code, linear over codes 0 to 2^b − 2
  (7.4.5.3.3). ConRelRes is start × (1 + 2 × tolerance)^code over the same
  codes (7.4.5.3.4). Single is the IEEE 754 single-precision value
  (7.4.5.3.5). For all three, all ones means NaN, and the property shall not
  be used (7.4.5.3).
- An enumeration stores the zero-based position in its Enumerate list
  (7.4.5.4).

The standard does not specify how an encoder rounds a physical value to a
code, or what it does with an out-of-range value. Encoders choose the code
whose decoded value is nearest the request, ties to even, and report the
quantization error (TEDS-D066). A value outside the range or requiring a
reserved code returns `OutOfRange` without clamping. For UnInt, Date,
ConRes, ConRelRes and Single, decode all ones as not used or NaN and write
that code only on explicit request (TEDS-D031, TEDS-D065). TEDS-D067
covers UnInt fields whose stated range includes that code. Interpret
enumerations, text, lengths and Bit_Digit under their own definitions.
[ScalarBinding](../src/ScalarBinding.h) applies these rules at a caller's
bit offset, low bit first. See the [independent worksheet](reports/inputs/scalar-binding-v1.md)
and [binding tests](../tests/test_scalar_binding.cpp). The
[template catalogue](templates.md) lists the Annex A templates. The
[clause map](ieee1451-4.md) records corrected tutorial ranges and the open
points in the text with their decisions.

| Internal 2004 operation | Numeric or character domain |
| --- | --- |
| UnInt and Date | Unsigned 1–64 bits, 0 through 2^b − 2. Supply exact integers or elapsed days. For b = 14 the last date is 2042-11-08. Calendar and time zone conversion stay with the caller. |
| ConRes and ConRelRes | Unsigned 1–32 bit codes. Supply a positive step or a positive fractional tolerance respectively. A geometric start must be normal and nonzero. Its sign determines the order. The endpoint is the formula at 2^b − 2. The ratio rounds once to double. Apply the [precision limits](#internal-scalar-limits) to the magnitude. |
| Single | 32 bits. Finite requests include subnormals and both zero signs. Reject magnitudes beyond binary32 maximum and non-finite requests. Use retained codes to export non-finite payloads. |
| Enumeration and Bit_Digit | Unsigned 1–64 bit zero-based list index or two-bit digit. A requested index must fit both the list and the field. A missing meaning gives `OutOfRange` on lookup. Comma is digit 3. |
| Fixed text and StringN | Unsigned codes 0 through 2^w − 1. Fixed BitBin uses w = 2. Fixed and counted characters use 5, 7 or 16. Use `encodeChr5` for new Chr5 codes. No Unicode validation or transcoding. Counted strings use 1–64 count bits including the maximum, subject to checked size and backing. |

Use `Unused` only for Date and UnInt, `ReservedNaN` only for the three real
types, and `Retained` only for the original code from the same field.
Every code still passes width and output bounds. Interpret `Excluded`
by type and keep other Single exceptions as `NonFinite`. Report rounding
in the original field units before any unit conversion.

Unit metadata has zero wire extent (7.4.7.1–2 and Table 15, pp. 42–44).
Supply the nine exponents as twice their value, −128 through 126, in
rad, sr, m, kg, s, A, K, mol, cd order. Modes 0 and 1 map a quantity or
ratio x to m × (x + b). Modes 2 and 3 first take log10 of a positive
relative quantity or ratio. The inverse uses y / m − b and then, for
logarithmic modes, raises ten to that power. Require finite operands and
nonzero m. Other modes return `UnsupportedFormat`. Overflow and a nonzero
product or quotient rounded to zero fail with `OutOfRange`. These double
operations may lose precision. Keep raw codes for unchanged export.
Check target math for each production scale and unit before registration.

## Physical image rules

A simple single-node page contains one checksum and 31 logical bytes. The
checksum makes the sum of the 32 bytes zero modulo 256 (6.2.2, p. 16). In
1451.4 the TEDS starts at the first byte of the node's data memory, the whole
data memory is split into checksummed 32-byte pages, and the first 14 logical
bits are the selector (5.1.2, 6.2.2, 6.3.1). Selecting a subset of pages, a
partition or a nonzero start page is a project profile, not 1451.4. The
1451.4 storage profile covers the whole data memory from address 0. The
[internal record writer](architecture.md#exact-record-sizing) provides
zero payload for unused pages. Raw callers supply every block to the
offline page encoder. The other profile
is separate and explicitly selected (TEDS-D036).

When a node has a one-time-programmable application register, Basic TEDS
shall occupy it, and the first page checksum covers the register and the
first page (5.1.2, 6.2.2, pp. 11 and 16). The DS2430A is the example device
5.1.2 names. The register comes first in the logical stream. 9.2.7 and the
informative Annex E list main memory before the register; follow 5.1.2. A
locked register means 1451.4 Basic TEDS and an unlocked one means data that
is not 1451.4 (5.1.2), so a conforming image needs the irreversible lock.
The fixed-array helpers check bytes only. Offline assembly uses supplied
status evidence and keys before calling them. The DS2430A status byte
distinguishes FC (locked) from FF (unlocked, volatile scratchpad).
See [Rev 3/26, Fig. 5 and pp. 5-8](https://www.analog.com/media/en/technical-documentation/data-sheets/ds2430a.pdf#page=5).
Live acquisition remains open. Any irreversible lock operation
belongs to the owner through OneWireEEPROM after image verification.
Tests never lock (TEDS-D037). These checksums are distinct from the CRC of the node's 64-bit
URN (5.4). A valid checksum is not a valid or authenticated TEDS record.

The 32-byte page helper transforms exactly one page; it does not choose which
pages are TEDS pages or identify a node. It does not strip unknown metadata,
fill memory, change protection or authorize a write.

A transducer with more than one node has exactly one Node-List, in the node
whose selector is 1; it lists the 64-bit URNs of the other nodes, whose
memory counts as contiguous in list order (4.1, 4.2.2, 6.3, Figure 5).
Assembly appends each listed node's memory, uses selectors 4 and 16383, and
ends after the last listed node; there is no terminator (6.4, Figure 6). The
Node-List count field and the position of the list node's own TEDS data are
ambiguous in the text. The count is the number of listed URNs, excluding the
list node (4.2.2), and a mismatch fails. Data after the list in the list
node is preserved and not assembled; writers put no TEDS data there
(TEDS-D035). [Offline assembly](reader-api.md#offline-node-assembly)
checks each URN and every page of the selected ordinary nodes, including
skipped data. It preserves bits above the assembled limit in the output.
The [worksheet](reports/inputs/node-list-v1.md) exercises both list
lengths and a URN crossing a page boundary. The
[capacity note](teds-memory-budget.md) records the planning budget and the
difference between logical and physical images.
