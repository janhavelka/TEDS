# Architecture

**The common input to a decoder is an immutable logical image.** A PC and
an MCU can call the same function on the same bytes. The caller chooses how
to obtain them, which mapping applies and which edition to interpret.
The decoder cannot open a file, operate a chip or fetch more bytes.

The [`TEDS::teds` source list](../cmake/TEDSSources.cmake) includes the
[internal scalar binding](#internal-field-conversions),
[selector binding](#ieee-14514-2004-framing) and
[record traversal](#bound-records). Raw prefix callers
can link without those bindings or the ordinary identity codec.
The core supports bounded transfer, bit access, raw and ordinary Basic fields, page transforms,
capacity and [partial prefix inspection](reader-api.md). The [paired raw operations](reader-api.md#iso-mixed-mode-raw-operations)
accept the ISO 2010 tag alongside IEEE 2004. Semantic dispatch and
projection check the edition before calling shared raw readers. The optional [draft 0.9 Basic](reader-api.md#draft-09-basic)
object uses bit I/O directly. It shares a provenance tag with saved captures
and has no dependency on the register mapper or prefix reader.
The development API can change
by [decision](decisions.md). [Host file operations](reader-api.md#host-files)
live under `examples/host`. The [offline inspector](../examples/README.md#offline-inspector)
uses the same file helper for inspection, comparison and unchanged export.
The optional region adapter has a simulated owner. The [sensor codecs](templates.md)
accept complete single-sensor records for IDs 25–39 and 43. Only fixed
layouts are available for 25–28 and 43. The optional reader has passed
simulated bus tests. Physical reads and product bindings remain open.

## Read paths

Arrows show data flow. Enter at the first step needed for the input.

```mermaid
flowchart TD
  chip["OneWireEEPROM + owner"] --> adapter["Optional TEDS::onewire"]
  adapter --> read["Bounded capture"]
  source["Other bound region"] --> read
  read --> map["Selected mapping"]
  dump["Saved physical dump"] --> map
  map --> logical["Logical input + edition"]
  ram["Logical buffer or file payload"] --> logical
  logical --> family["Selected family reader"]
  family --> facts["Fields and diagnostics"]
  facts --> tool["PC inspection"]
  facts --> owner["Local application"]
  owner -->|Copied port facts| remote["Remote consumer"]
```

The adapter contract uses the public TEDS API. Stage 40 adds a driver
provider. Neither core links the adapter. A remote consumer can use the owner's published facts
without either library. A manual profile enters the application directly.
See [consumer paths](consumer-integration.md#build-and-ownership-audit).

## Firmware example

Consider a load cell with a separate memory line. A local application
such as FieldCore, SensorCore or MachineCore has two jobs. It reads the
sensor's description on connection or a configuration change. It also
samples the bridge signal on its own schedule.

```mermaid
flowchart TD
  cell["Load cell"] --> memory["Stored data sheet"]
  cell --> voltage["Live bridge signal"]
  memory --> binding["1-Wire driver and optional reader · simulated bus tested"]
  binding --> pages["TEDS today · check pages and extract bytes"]
  pages --> raw["Inspection today · raw identity and first template ID"]
  pages --> full["decodeBridge33 · range, units and excitation limits"]
  full --> owner["Firmware checks the sensor, port and limits"]
  voltage --> adc["Board driver and analog-to-digital converter"]
  owner -->|Approved settings| app["Local measurement application"]
  adc -->|Samples| app
  app -->|Reading, identity and health| remote["Optional remote MachineCore"]
```

The raw inspection and full decoder can each start from the same logical
bytes. A PC or standalone MCU can supply them directly. The current
[example](../examples/consumer/src/InspectExample.h) uses a simulated
page and stops at the first template ID. It cannot supply settings.
The [host bridge example](../examples/host/bridge.cpp) reads the sensor
record including calibration date and interval. The separate
[calibration example](../examples/host/calibration.cpp) reads and writes
an isolated Template 40 table. Neither example associates a table with
a bridge or applies a correction. The [polynomial example](../examples/host/polynomial.cpp)
preserves segment and term order. The [frequency response example](../examples/host/frequency.cpp)
measures, writes and reads an isolated Template 42 record. The application
decides which sensor a calibration belongs to and whether to apply it.

In the [host example](../examples/README.md#port-snapshots), the application
checks a manual declaration against the actual channel before using it.
Raw prefixes remain diagnostic, even with matching page checksums.
On replacement it discards the old settings for that port. A remote
consumer can check the freshness and validity of copied results without
linking the chip driver or the TEDS library. The product owns communication.

## What changes together

| Change | Where it belongs | What the next caller receives |
| --- | --- | --- |
| File, RAM, callback or different bus | Pass a buffer directly or bind one region to [`ReadSource`](../include/TEDS/ReadSource.h). Host code owns file I/O. | Complete borrowed bytes, with transfer status separate from interpretation |
| Chip or board | The owner binds transport, route, identity and generations and supplies power control. The driver owns commands, programming units, required holds and cleanup. The adapter translates region capabilities and outcomes. | The same capture path for a compatible region, with its own capacity and provenance |
| Page layout, application register, node list or file wrapper | The corresponding mapper checks placement, extents and integrity. Preserve the source. | Bounded logical bytes and any supplied bit limit. Capacity alone cannot establish record length. |
| Published format or edition | Call the family operation with an explicit [`Edition`](../include/TEDS/Image.h) and required metadata. Reject unsupported operations. | Family-specific fields, extents, stop reason and diagnostics |
| Historical draft | Pass the known revision and framing to [`inspectDraftBasic`](../include/TEDS/DraftBasic.h) on logical bytes. Never retry a published prefix as a draft. | Raw 0.9 Basic codes, 64 or 128 consumed bits and the status of the opaque remainder |
| Mixed-mode template | Select a reviewed definition by edition, owner and ID after reading its framing. | The same bounded field result for every enabled definition |
| Display, firmware channel or remote use | Project only evidenced fields. The owner adds port identity, freshness, health and application decisions. | Read-only observations with provenance and explicit gaps |

These are responsibilities within ordinary calls (TEDS-D060). Add a new
mapping only when layout changes. A different capacity alone changes the
input to the existing mapper. A new sensor definition can reuse the same
capture, mapper and reader. Neither choice implies a new product wrapper.
See the [implementation owners and tests](prompts/ENGINEERING.md#where-to-extend-the-code).

For example, a device on a different bus can supply a completed dump or
one bounded region callback. Keep its addressing, identity and integrity
checks in that binding. Reuse an existing mapper only for a matching
layout. There is no need to emulate a 1-Wire ROM or expose a write path.

For whole logical bytes use `LogicalImage`. For packed input ending inside
a byte keep `Edition` and `Bits` together through inspection. With the
[worked prefix](../tests/test_boundaries.cpp), the same ten bytes yield
`BasicOnly` at 64 bits, `Truncated` at 73 and `StandardTemplate` at 74.
Rounding the input up to bytes would hide a missing ID bit.

## Physical mapping

For IEEE 1451.4-2004 use the whole data memory from address 0. Verify every
32-byte page before extracting payload, including unused pages. The
[internal record writer](#exact-record-sizing) fills unused payload
with zeros. Raw callers supply all 31-byte blocks themselves. Page
subsets, partitions and nonzero origins require explicit selection of a
non-1451.4 profile (5.1.2, 6.2.2, 6.3.1, TEDS-D036). Keep raw capture and unchanged
export independent of writer policy.

[NodeImage](../include/TEDS/NodeImage.h) takes immutable captures and an
independently selected set. It verifies pages with `decodePagedImage` and
classifies physical node starts with `inspectBasicSelector`. The list
provides a permutation of the other bindings. A second walk publishes
the checked spans into caller storage. Assembly repeats validation and
compares every supplied span before the first write. Keep the
[request and originals](reader-api.md#offline-node-assembly) for provenance,
including devices with no logical contribution. Live generation checks
and transfer diagnostics belong to the adapter and owner.

If a node has a one-time-programmable application register, Basic TEDS
occupies it and precedes main memory in the logical image. The first page checksum
covers both (5.1.2, 6.2.2). Require confirmed lock for 1451.4 and report
unlocked data as outside 1451.4. The codec handles register images offline.
The [capture mapper](reader-api.md#application-register-captures) checks
the keys of both regions and each observation before conversion (D112).
The optional adapter carries caller-supplied lock state. Reading device
status and binding the live regions remain open. Neither target exposes
a lock operation. Only the owner issues the irreversible OneWireEEPROM
command after image verification. Tests never lock (TEDS-D037).

## Internal field conversions

[Scalar.h](../src/Scalar.h) separates conversion from the packed write.
`readScalar` keeps the original code and unit ID. The caller checks the
state before using a number. For an edit, prepare the requested code with
`encodeUnsigned`, `encodeSigned` or `encodeReal`. For unchanged export,
pass the retained code directly to `writeCode` with the validated width
and exact output bit limit. The caller keeps the original padding and
unknown spans. Each write changes one field. A future record writer must
preflight the entire record separately.

The [implementation](../src/Scalar.cpp) uses constant space. It checks
integer requests without going through floating point. For binary32 it
works with magnitude codes and restores the sign, including negative zero.
For scales it searches increasing decoded values in at most 32 bisections
and compares the final distances in field units (D066). See the
[conversion limits](format-baseline.md#internal-scalar-limits).
Stage 13 supplies synthetic descriptors.

[ScalarBinding.h](../src/ScalarBinding.h) selects IEEE 1451.4-2004 field
rules for the descriptor traversal. It maps negative geometric scales
to positive magnitudes for the same search, then restores the signs of
the value and error. The caller retains the field definition alongside
the stage 11 result. Its unit ID indexes caller-owned metadata. Conversion
is explicit and independent of packing. Read enumeration indices first,
then use `scalar::lookup` so missing meanings leave raw indices available.
Read text as a validated span over the original bits. Writes preflight the
count and every supplied code before changing a byte. The raw prefix and
ordinary identity readers never call the binding.

## Internal section traversal

[`sections::inspect`](../src/Sections.h) starts at a caller-selected bit in
one immutable `Bits` view. The framing rule reads complete fields through
`Framing` and returns a kind and action. The [loop](../src/Sections.cpp)
checks each next state before handing off a body or skipping a known
opaque span. The handler starts after dispatch and returns an absolute
next position and a body length. Both must agree within the view.

The optional acceptance callback sees only complete sections. It can
retain their start, body and exclusive end positions while the caller
keeps the original bytes alive. An opaque body occupies `[body, next)`.
If the next width is unknown, the loop stops there. The caller retains
`[last.next, validBits)` without searching for another marker. The returned
count excludes a failed section. Its diagnostic can identify a field
inside a body even though the entire body remains uncommitted (D063).

The caller supplies two limits (D070). One section slot covers one
dispatch, including an opaque span or the exact ending. Charge one work
unit before each dispatch, framing field read (1–64 bits) and body call.
Even an empty body needs framing progress. No section can trigger more
than one acceptance callback. The loop needs constant space. Callbacks
are trusted synchronous code and must bound their own work and storage.
Stage 13 owns the descriptor budget and complete decode transaction.

`writeFraming` checks the entire ordered field list before writing any
bits. The list must stay readable, stable and disjoint from the destination.
Each field costs at most 64 bit writes. Bodies, gaps and padding stay
intact. The [synthetic rules](../tests/test_sections.cpp) exercise this
mechanism independently of the [2004 binding](../src/SelectorBinding.h).

### IEEE 1451.4-2004 framing

For [ordinary identity](reader-api.md#ordinary-basic-identity),
`selectors::inspect` uses indices 0–4 for Basic and starts the loop
at bit 64. An [explicit user slice](#extension-definitions) starts the
loop at bit 0 with the 14-bit owner at index 0. Each header retains the
selector and `descriptor::Key` with edition, owner and ID. Supply bounded rules for
manufacturer widths, per-occurrence order, definition lookup and body
handling. The body starts at the first bit after the ID. The public
prefix reader uses no callbacks and cannot authorize that handoff.

`walk.result` reports status even before the loop starts. For a truncated
ordinary Basic within the backing bytes, `tail` points to the first
incomplete field. For example, at 63 bits the serial number is incomplete
and `tail` is 40. A complete ordinary Basic, an unresolved special
start and an admitted user slice all publish `first`. An unresolved
special start sets `tail` to 14.

On each call use fresh callback state. The order check must work without
an acceptance callback. Inspection publishes completed body or opaque
extents through that callback. A known opaque extent permits another
selector but establishes no property validity. Without a proven extent
or ID width the loop stops before the unknown bits. On a forbidden repeat
or a body failure, `tail` points back to the rejected descriptor. The
diagnostic still identifies the failing field. Keep the whole original
image. After a complete ordinary Basic or explicit user slice start,
`walk.last.next` identifies the first bit the loop did not consume.

`selectors::decode` publishes a framing summary only on a complete pass.
The closing selector and extended bit occupy the final section together
with the remaining user area. Keep the raw range from `text.offset` to
the input limit. The display count omits trailing NULs. A nonzero
fragment starts at `fragment` and occupies `fragmentBits` bits.

`selectors::encode` stages Basic, each header, its checked body, closure,
ASCII and fill in a disjoint caller buffer before copying meaningful bits
to the destination (D079). A fresh write refuses an opaque definition.
Both directions charge the D070 budget after Basic or from the first
dispatch of a user slice, including one field for its owner. Charge one
additional work unit per whole or partial seven-bit group, including fill. Body
handlers bound their own work. The [tests](../tests/test_selector_binding.cpp)
use mock definitions. Stage 76 connects the descriptor runtime.

## Internal descriptor runtime

[Descriptor v1](../src/Descriptor.h) and [its traversal](../src/Descriptor.cpp)
are the internal body interface. The [generic](../tests/test_descriptor.cpp)
and [bound](../tests/test_runtime_binding.cpp) catalogues are test inputs.
[Template 30](templates.md#voltage-output-sensor),
[Template 33](templates.md#bridge-sensor), [Template 31](templates.md#current-loop-sensor),
[Templates 32 and 39](templates.md#resistance-and-divider),
[Templates 34 and 35](templates.md#displacement-and-strain),
[Template 36](templates.md#thermocouple), [Template 37](templates.md#rtd)
and [Template 38](templates.md#thermistor)
supply independent production bodies. Their public calls each project
one complete record through [the same binding](../src/SensorRecord.h).
They reuse [sensor field definitions](../src/SensorFields.h).

[Templates 25, 26 and 43](templates.md#acceleration-and-force) use
that binding for sizing and encoding the fixed cases. Their
[decoder](../src/DynamicRecord.h) projects the same runtime occurrences
without looking up a physical range unit. The selected sensor determines
sensitivity units. Each amplifier selects its own gain scale. A disputed
case stops at the first unresolved property before publication (D105).

The [microphone bodies](templates.md#microphones) share the same
case stop. The [typed API](../include/TEDS/Acoustic.h) uses SingleRecord
for measurement and encoding and the [dynamic decoder](../src/DynamicRecord.h)
to project occurrences without a physical range selector. Each call
selects a single definition. The 27 and 29 calls share capsule values.
The 28 and 29 calls share reference conditions.

Select one definition from [AcousticFields](../src/AcousticFields.h)
or copy distinct entries into an immutable catalogue. The optional
test and transfer groups of 27 are independent. The identity selection
of 28 only occurs inside the combined arrangement. Template 29 has no
selection or signal assignments.

Templates 34 and 35 share [response, excitation and calibration fields](../src/MotionFields.h).
The travel selector belongs to 34. Gauge and bridge choices belong to 35.
For the 19-bit bridge and 20-bit divider ranges, the binding converts
integral nV/V to V/V before comparing rounding distances. On x87 it
checks the division residual to avoid rounding the quotient twice.
The [response and metadata fields](../src/PassiveFields.h) are shared by
32 and 39. Each archive member references only its own definition. The
[combined test](../tests/test_sensor_chain.cpp) exercises 31 and 33
in both orders and inserts 30 between them. Omitting the middle
definition leaves the tail opaque even with the last definition present.
[Template 40](templates.md#calibration-table) uses the same traversal
with a seven-bit raw array count. Its public functions use caller storage
for variable-length requests or decoded occurrences and paths. The
[paired test](../tests/test_calibration_table_40.cpp) selects 30 and 40,
then omits each in turn. [Template 41](templates.md#polynomial-calibration)
adds one path per segment and one child path per term. The specific A.5
layout contains two array levels (D085). [Template 42](templates.md#frequency-response)
pairs a geometric frequency with a linear percentage. The [chain test](../tests/test_frequency_42.cpp)
adds a following table at bit 381.

The [host TDL parser](tdl.md) validates a separate subset of original
user definitions. It checks the selected root and every source reachable
through its explicit imports. Unused sources stay unchecked. Only a
successful parse returns an immutable schema 2 tree. Cases and nested
array bodies retain source order. A unit reference resolves within one
template. The portable definitions above are independent of this tree.
The [host compiler](tdl.md#compiling-isolated-user-bodies) emits selected
Descriptor v1 tables for isolated user bodies. The generic caller supplies
the user key and framing. These isolated files lack the reviewed user
validation field required for [record use](#extension-definitions).

### Bound records

The [stage 14 verdict](reports/prompt_14.md#schema-and-runtime-verdict)
defines the reviewed subset for template authors and the host compiler.
Check the source grammar before emitting a descriptor. In particular,
7.3.4 allows properties and nested StructArrays in a repeated list.
Template 41 uses that exception for its per-segment terms.
The generic machine's nesting limit alone cannot validate a TDL file.

The [fixed acceleration and force paths](templates.md#acceleration-and-force)
share this traversal. A reviewed IEEE case may end in `Op::Unresolved`
(D105). This instruction charges one work unit, consumes no input
and returns `UnsupportedContent` at the next property. The rejected
section stays opaque from its selector. An omitted definition still
stops at body start. Validation rejects this instruction in compiled
definitions, outside a case or before another field in the same case.

Use [RuntimeBinding.h](../src/RuntimeBinding.h) for an IEEE 1451.4-2004
record with an immutable catalogue. Supply edition, catalogue, exact bits
and framing limits. Supply separate descriptor scratch and work per pass.
Use `runtime::type` with the reviewed scalar kind, width, unit index and
scale. Select `Control` only for raw counts or selections whose full code
space is defined by the control. Keep disputed UnInt ranges pending.
An explicit enumeration with no matching entry, even in an empty list,
retains its raw code with `UnknownEnum`. Only a mapped code can be
requested as a new enumeration value.
Every property carries its own access role. Treat omitted, ID, Cal and
Usr as descriptive metadata. Do not infer editing rights.

Each owner has one ID width. Owner zero takes eight bits. A manufacturer
width comes from the selected definitions. A missing width or entry
leaves the unknown suffix opaque. The optional pure `allowed` predicate
checks the zero-based template position before reading or writing a body.
Omit it for position-independent definitions. Leave definitions with
unresolved sequence rules outside the catalogue.

Call `runtime::measure` for slot counts, including the closing section.
Pass those slots, a persistent `selectors::Inspection` and a
`descriptor::DecodedResult` to `runtime::inspect` or `runtime::decode`.
The result borrows the framing object's ordinary Basic identity directly.
Basic consumes no catalogue entry or section. A special start retains its
14-bit classification in framing and leaves the root null. The complete
user area follows the closing extension. The framing object distinguishes
displayable text, zero fill and a nonzero fragment.

Read occurrences in order. Resolve each tag and role through
`definition->fields.data[field]` and group equal nonzero tags by section.
Repeated keys start a new group. A failing selection reports its source
field and bit position. Inspection publishes only the validated prefix
and retains the remaining span from the framing stop. Complete decode
preserves the framing summary, result and all slots on failure.

For `runtime::encode`, pair each selector request with its stored values.
Supply initialized staging bytes for alignment gaps, output, workspace,
text and the exact bit limit. The writer validates the current requests
on every call, even after sizing. It commits once after closure and fill.
Only staging bytes and workspace may change on failure. All input spans
must remain immutable and disjoint from writable storage.

The generic and bound entry points share the Descriptor archive member.
On a static link without section elimination, selecting the generic
traversal can also pull in the IEEE selector, identity and scalar rules.
The public prefix path needs none of those operations. Check the actual
map when budgeting a client.

### Exact record sizing

For fresh writes supply a `runtime::Write` in [RuntimeBinding.h](../src/RuntimeBinding.h).
Use one immutable catalogue, ordinary Basic, matching request and value
lists, optional ASCII codes and limits. Supply the extension inputs below
when needed. See the [complete caller](../tests/test_sizing.cpp).
Keep inputs stable and separate from workspace, scratch and destination.
Do not reuse scratch contents after an error.

1. Call `runtime::measureWrite(input, work, limit)` for the minimum logical
   size. The default ceiling is `SIZE_MAX`. Check `result.status` before
   using `bits`. The count includes closure and requested text. Neither
   the ceiling nor any later fill adds work to this pass. An unknown
   extent stops measurement. The typed `SingleRecord` projections use
   this same pass.
2. For logical output call `runtime::encode(input, work, scratch, output,
   validBits, offset)`. Scratch starts at bit zero. The destination window
   starts at `offset` (default zero) and spans `validBits`. Field alignment
   and diagnostics stay relative to the record. The writer validates the
   current values, fills to the window end and preserves both guards.
   A short window fails with `BufferTooSmall`. A changed request cannot
   reuse an earlier size as authorization.
3. For an offline page image choose `runtime::Storage` with a
   [PageSelection](../include/TEDS/StorageImage.h) and an explicit
   `runtime::ApplicationRegister::Absent`. Supply full memory and the
   selection in physical bytes. A missing or invalid range returns
   `InvalidArgument`. Register nodes, unknown register presence and
   standalone user slices are unsupported. An unrepresentable payload
   bit capacity returns `OutOfRange`.
4. Call `runtime::planRecord(input, work, storage)`. On success compare
   `requiredBits` with the [capacity result](teds-memory-budget.md#reading-the-capacity-result).
   Check `capacity.fits` even on success. For output supply initialized
   scratch of at least `capacity.payloadBytes` and a physical buffer based
   at device byte zero covering the selected interval. Call
   `runtime::encodePaged(input, work, storage, scratch, memory)`.
   It repeats sizing, stages every payload bit, then calls `encodePagedImage`.
   Only the selected interval changes. Failure preserves all of memory.

Budgets renew per pass. Include one framing work unit for each whole
or partial seven-bit group through the selected capacity during output.
An exact measurement can succeed while the fill exceeds the work limit.
Initialize alignment gaps explicitly. Use zeroed scratch for a fresh image.
The page writer has a separate archive member. The raw page helpers,
logical traversal and public prefix reader retain their link boundaries.
The optional adapter supplies available mapped bits on a device.

### Lossless record editing

Use the internal [RecordEditor](../src/RecordEditor.h) with immutable
logical bytes. For a direct copy call `editor::exportOriginal` with
edition, `Bits`, destination and result. This copies every backing byte,
even for an unknown format or truncated section. The bit count must
fit the backing. Pass the exact captured range, excluding unrelated
buffer capacity. The returned width is zero.

For a change use `editor::edit` with an ordinary 2004 `runtime::Record`.
Select one stored occurrence from a complete decode. For example, with
the [bridge definition](../src/Bridge33.h) in the first catalogue slot,
the first template's location is field 115 in revision 3. After the
owner grants this specific change the call looks like this.

~~~cpp
const editor::Change change{record.table.data, 0,
    {115, descriptor::Request::Unsigned, 613}, descriptor::Role::Usr};
editor::Result result{};
const auto outcome = editor::edit(record, change, scratch, destination, result);
~~~

The [tested caller](../tests/test_edit.cpp) supplies the buffers and
other cases. Select by catalogue entry, template occurrence, local field
ID and every path step from root to leaf. Each step names the directive
and selected raw code or zero-based iteration. Tags can repeat even
within a section. For a writable field the owner must explicitly grant
the matching role for this occurrence, Cal for calibration work or Usr
for a user edit (7.4.4 Table 6). Supply any bounded cross-section rule
through `Checks::validate`. Omit that rule only for independent sections.
Keep callbacks synchronous and inputs immutable. No physical permission,
identity assurance or calibration decision follows.

Use descriptor units. The result gives the same resolved unit ID as
the decoded occurrence. At bridge precision 1 the request 0.002000040 V/V
is 2000040 nano V/V. Approve rounding explicitly with code 342002.
The result reports +10 in those units. An unapproved loss fails with
`Reason::Precision`. Use the same scalar preparation for a preview.
The editor refuses raw replacement, branch or count changes, opaque
sections and user slices. Basic and user text are retained only.

Size both sets of slots with `runtime::measure`. Reserve one header and
body per template, one value per stored occurrence (the measured field
count suffices), descriptor workspace and staging for every backing byte.
Supply separate destination bytes and a logical capacity in bits.
Keep all writable storage disjoint from inputs and each other. On failure
read the returned reason and `CodecResult`, discard scratch and ignore
any prior result. Cancellation is polled before decode and before commit.

The editor stages at the original bit limit, checks the closure position,
restores the original tail and decodes the complete candidate again.
It compares sections, paths, offsets, widths, raw codes and every bit
outside the grant through the final backing byte. Success borrows the
original and destination separately and reports the authorized half-open
range `[offset, offset + width)` in logical bits for maintenance planning.
Retain both images unchanged through review. No page mapping is required.

### Extension definitions

For manufacturer, user or later registered definitions supply
`runtime::Extensions` in the record and as the last encode argument.
Supply one independent `Pin` per selected catalogue row in the same
order, including any IEEE rows. Only a table confined to owner zero
and IDs 25–43 can omit pins. The key and ID width must agree before
traversal. After lookup the runtime compares revision and all 32 digest
bytes. Stale rows stop as unsupported. Duplicate keys, conflicting widths
and invalid metadata fail setup. Keep pins, descriptions, associations
and source bytes immutable and disjoint from all writable buffers.

For owner 16382, name the validation field and checked file sum in the
pin. The supported form is a mandatory root ID property of type
32-bit UnInt. The unused all-ones value cannot identify a file.
Supply a `UserAssociation` with the exact key, expected code and Basic
tuple. Without a match, keep the user ID unread. A different ID of
the same width cannot borrow the association. A wrong stored or
requested code fails with `ChecksumMismatch` at that field, including
for retained writes. On inspection the entire section remains raw.

Normally request selector 2 with owner 16382. Set `atStart` only for
an explicitly identified slice with external Basic and an ID beginning
at bit 14. A different first owner returns `Malformed` at bit 0 as
soon as 14 bits are available. Inspection preserves the entire slice
and publishes no Basic or sections. Use the same first request on write
and supply the matching Basic separately. Only the owner precedes this ID. On read the root
stays null. A later selector 1 uses the external manufacturer. This
slice says nothing about physical node order or Basic placement.

For a manufacturer whose body cannot be interpreted, a separate
`Framing` row can supply the owner width and an independently reviewed
fixed body extent for one key. Omit the extent to stop after the ID.
Limit the framing table to 256 unique rows, disjoint from definitions.
With a proven extent, `Stop::Opaque` has a null definition and no fields.
Completion then describes traversal only. Fresh writes reject opaque
bodies. Export `DecodedResult::image` directly to keep every byte and
the original bit limit. See the [worksheet caller](../tests/test_extensions.cpp).

### Definition and resource limits

Select an immutable table. Lookup compares edition, owner and ID. Metadata
can distinguish the two mixed-mode edition tags. Execution accepts only
`Ieee1451_4_2004` as a key today. A key has one reviewed or compiled origin,
a nonzero revision and a borrowed 32-byte definition digest. A replacement
requires a new review. The runtime checks shape and uniqueness. It cannot
establish provenance or authenticate the digest. The version check covers
every row before any body layout is followed. Only schema 1 is supported.

Each static span has at most 256 entries. Field IDs are zero-based indices
local to that definition. A stored or assigned property indexes a scalar
type with a unit index and optional dense unsigned enum. Its access role
is metadata for the editor. An assignment has a checked raw constant and
occupies zero bits. Array and select directives refer to an earlier unsigned
property in the same scope. Child ranges follow their control and end at
exclusive indices. Cases are in increasing code order and partition the
range. Check inactive cases too. Align advances by
`word - position % word` bits for words of 1–64 bits, including a full
word at an aligned position (D034). Writers preserve the skipped bits.

The static checks compare keys pairwise and scan earlier siblings for
references. Each body lookup or branch search takes at most 256 probes.
Validation and execution allow eight nested controls below the root.
Use one caller-owned `Code` per field ID in the largest selected body,
reused across sections. Treat scratch as dirty after every call. Each pass
charges one unit of `Workspace::work` per executed directive or property
and one per array iteration. Counts also obey their structural maxima.
Optional workspace caps bound each root array and each array inside
a branch or array separately. The nested total covers all such child
arrays across the pass. Each count is checked before its first iteration.
For a bound array containing only stored properties, the traversal sums
their widths once and divides remaining bits by this stride before visiting
any element. On shortage it locates the first incomplete field in the
partial element. Nested layouts still check each child as its count arrives.
A replay starts with the original budget. All three default to SIZE_MAX.
Even a body of assignments costs work. Framing has its own limits above.

### Calls and publication

1. Supply a `Record` with the original bit view, table and a pure framing
   function. It must return identical transitions and owners on replay.
   The transition kind supplies the ID. Keep inputs stable throughout the
   call. All writable ranges including scratch must be mutually disjoint
   and separate from inputs. Provide actual arrays of the declared sizes
   on a flat address space.
2. Call `measure` without result slots. Allocate exactly the reported
   sections, fields and path nodes. Subtract the starting bit from `next`
   for the consumed bit count. On traversal failure these sizes suffice
   to inspect the accepted prefix, including a prefix of zero sections.
   The failed attempt needs no slots. Its diagnostic can point into a
   later body.
3. Call `decode` for a transaction or `inspect` to keep complete sections
   on a later failure. Both preflight the input and capacities, then replay
   only the accepted sections. If the validated prefix exceeds capacity,
   one extra bounded pass locates the first shortage before publication.
   A failed decode or setup error leaves all result storage intact. Keep
   the image, definitions and slots alive and immutable through use of
   `DecodedResult` v1. The generic calls leave root and user data empty.
4. For one body supply `Value` entries in stored traversal order. Each must
   match the expected field ID. Repeated IDs follow array order. Measure
   and encode start at the first body bit. Encode repeats preflight on the
   actual requests and destination before emitting. Pass a copy of the
   original for unchanged gaps. Framing and whole-record write admission
   remain separate. Use retained codes from validated input for unedited
   occurrences (D068). They bypass rounding, requested ranges, enum
   membership and count minima. Width, selected case, maximum count and
   capacity still apply. New numbers use the [scalar rules](format-baseline.md#internal-scalar-limits).
   Explicit not-used needs an exclusion on a non-binary32 type. Explicit
   binary32 NaN emits all ones when excluded, otherwise `0x7fc00000`.
   Optional errors are decoded minus requested in field units.

A field occurrence references the definition, section, field ID and a
parent-linked path of branch codes and array indices. Look up precision
through its scalar format, width and scale. The occurrence retains raw
code, resolved unit, numeric state, enum meaning where known and the
absolute stored extent. Inactive properties have no slot. A default
occurrence is `Absent`. Unknown enum, excluded, non-finite, outside-range
and below-minimum count flags preserve observations without admitting
them for use. Ordered opaque sections retain their exact body ranges.

| Diagnostic | Meaning |
| --- | --- |
| `UnsupportedEdition`, `UnsupportedFormat` | Unsupported execution tag, schema or conversion |
| `InvalidArgument`, `Malformed` | Invalid call or framing target, or a structural violation such as duplicate key, bad reference, excessive count or undefined case |
| `UnsupportedContent` | Unresolved boundary, including omitted definition. Keep the opaque suffix from the first unknown bit. |
| `Truncated`, `BufferTooSmall` | Short input or insufficient output bits or slots |
| `LimitExceeded` | Insufficient working scratch or exhausted processing budget |
| `NonFinite`, `OutOfRange` | Non-finite numeric request or scale, or a range or arithmetic failure |

`Body`, `Opaque`, `End`, `Unknown` and `Failed` are section stop reasons.
Only exact ending yields a complete record. Accepted sections have status
`Ok`. The last attempt and its status are in `inspection`. Body errors
name the field or control index and its start bit. Static errors have no
bit position and can identify the table row, type or field index.

## Planned format engine

For mixed mode, keep the raw Basic layout in [BasicTEDS.cpp](../src/BasicTEDS.cpp).
[BasicIdentity.cpp](../src/BasicIdentity.cpp) adds ordinary identity checks
and Chr5 in a separate archive member. The raw prefix uses only the shared
start reader and layout. The framing loop handles selectors, owner and
ID. The edition binding delegates bodies to a single bounded descriptor traversal
(TEDS-D061). Share field and branch rules across validation, measurement,
decoding and encoding. Preserve raw codes and report rounding at conversion
(TEDS-D031). The small [prefix reader](../src/Prefix.cpp) remains independently
usable. At an unknown length stop and retain the original tail.

For [1451.0](ieee1451-0.md), one byte-oriented envelope handles length,
checksum, bounded tuple spans and the identifier shape selected by edition
(four octets for 2007, 21450 and 1451.5, five for 2024). Supply access
metadata separately. Each class keeps its own grammar, including text
directories and untagged blocks (TEDS-D042, D043). Other families share
only operations with matching semantics. A read-only view over family
results gives tools common fields without requiring a universal parser.

## Embedded and host use

C++17 core with caller-owned storage, explicit limits and no required allocator,
tasks, global driver, GPIO, logging or exceptions. Host tools may allocate
outside the core and provide file I/O. Embedded products select codecs statically.
The optional [host TDL compiler](tdl.md#compiling-isolated-user-bodies) prepares
bounded descriptors. The runtime must not execute unreviewed arbitrary
code. All lengths, nested counts, bit offsets and output
capacities must be checked before processing.

In the [December review](prompts/AUDIT.md#architecture-review-20-december-2026),
a client calling only `inspectPrefixBits` linked three objects from the
Release archive on Windows with MinGW GCC 15.1. The link map showed
`Prefix`, `BasicTEDS` and `BitStream`. It omitted `ReadSource` and
`StorageImage`. The binary still contained `encodeBasicRaw` and
`writeUnsigned` because those objects also contain the readers. Check
the [target link map and memory cost](prompts/57_embedded-examples.md)
before splitting small source files solely to save flash.

## Storage adapter

The optional [region contract](consumer-integration.md#binding-and-storage-adapter)
is target `TEDS::onewire` in `adapters/onewire`,
namespace `teds::onewire`, built only with `TEDS_BUILD_ONEWIRE_ADAPTER`, which
is off by default (TEDS-D054). The [ordinary memory reader](consumer-integration.md#ordinary-memory-reader)
connects that contract to an explicitly supplied OneWireEEPROM provider.
Without that selection, the contract accepts owner callbacks alone.
Neither core imports the other. The TEDS core builds and tests without the
adapter or driver headers. The [read-only source](reader-api.md) operates on one
bound region today. The adapter owns the 8-byte ROM identity type,
driver error translation to `ReadStatus`, repeated-read comparison and the
definition of blank media per chip profile. EPROM devices are out of scope.

[Stage 39](prompts/39_storage-contract.md) supplies page size, write
granularity, physical footprint per write, erased value, OTP and lock state
to [stage 41](prompts/41_maintenance-plan.md). The codec computes required
bits. The adapter supplies the available mapped bits and compares them.

For ordinary and extension writes follow the [owner record and write order](consumer-integration.md#identity-and-write-safety)
(TEDS-D038, TEDS-D058). Preflight every operation, including both page 0
writes on a multi-page edit. Verify the planned invalid page 0 before the
other changed pages and finish with the approved page 0. A single-page
edit skips invalidation. Verify against the immutable complete approved
copy byte for byte. Never substitute a digest or recomputed image.
Before mutation the owner durably records the target, original and approved
bytes and pending work. Preserve possible driver effects across restarts.
There is no on-media commit marker. Even a checksum-valid interruption
blocks admission until explicit, freshly authorized reconciliation.
Matching bytes cannot clear driver uncertainty. Never replay automatically.

For multi-node qualification retain topology, cable length, supply or pull-up,
node count, order and each ROM. Limit claims to that setup and verify
electrical margins separately against applicable limits (TEDS-D040).

See [consumer integration](consumer-integration.md) and [format baseline](format-baseline.md).
