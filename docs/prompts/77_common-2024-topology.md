# 77 — Implement IEEE 1451.0-2024 class framing and module topology

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Additional editions**. Type: **software**.
Prerequisites: [45](45_common-envelope.md).
Produces: `common-2024-topology`.
Consumes: `common-envelope`.

## Objective and boundaries

Decode and encode offline common-function records under `Ieee1451_0_2024`. Keep record
integrity separate from module consistency.

[Requirements](FULL_COVERAGE.md) · TEDS-R001, TEDS-R007, TEDS-R009, TEDS-R011, TEDS-R019, TEDS-R022, TEDS-R026, TEDS-R027

## Source audit

Read `docs/ieee1451-0.md` and `data/records-1451-0-2024.json`. Confirm framing, meta and
channel rules against authorized 2024 clauses and corrections. Check the Playground version
before using its examples as comparisons.

IEEE 1451.0-2024 settles the framing facts. An image starts at the 4-octet length field and
ends with a 2-octet checksum; the channel number and the text flag of a manufacturer TEDS
come from the access, not the bytes (TEDS-S048). The access code, channel, text attribute and
reported size travel beside the image in a caller-filled structure; missing metadata is
reported, never inferred (TEDS-D043). The TEDS identifier is 5 octets (6.3, Table 11),
against 4 in 2007 (TEDS-S041). The envelope module owned by stage 45 handles length,
checksum, tuple iteration and both identifier shapes; the caller's edition selects the shape,
never the content, and stages 77, 46–49 and 52 use it (TEDS-D042). Text-based TEDS hold a
language directory and untagged blocks located by offset (6.9.2, Table 40); the User's
Transducer Name TEDS can hold raw text (6.11.2). Keep manufacturer-defined content opaque
here. Stage 47 reviews the text-based exception in 6.12
([class boundaries](../ieee1451-0.md#envelope), TEDS-S040). Meta, TransducerChannel, User's
Transducer Name and PHY TEDS are required (5.6); the tables also mark the EUAS TEDS required
while its clause calls it optional (TEDS-S044). A missing EUAS TEDS is reported, not fatal
(TEDS-D044). Where table and subclause widths differ (TEDS-S050), write the subclause width
and read any documented width by its tuple length, reporting the other form. Write SubSum as
type 12 and read 14 only when 12 is absent, reporting it; count text offsets from the first
length octet and check every extent and checksum (TEDS-D046). Stage 47 owns the Name TEDS
fields. Here check that the record is present and preserve its bytes. The Annex Q images mix
2007 fields and cannot count as a 2024 pass; 2024 needs independently produced vectors
(TEDS-S047, TEDS-D047).

## Complete implementation work

- Use 45's `common-envelope` with the five-octet shape. Supply 2024 class
  dispatch, binary and text framing, inventory and topology here. Stages 46
  and 47 extend those classes. Do not fork the cursor or checksum.
- Use the shared cursor only inside declared tuple spans. Frame text-based
  TEDS by their directory and offsets. Report each block's Compress code. Never
  expand Zip or GZip content in the portable codec: keep the block opaque, check
  its checksums and report its text as unsupported. Preserve raw names and opaque data. Check
  identifier, version, byte order, extent, tuple length width, nesting, counts and checksum
  before publishing fields. Preserve ordered unknown tuples with known extents.
- For [text-based TEDS](../ieee1451-0.md#text-based-teds), include the
  terminating null in the 2024 string length. Accept either form on input
  and report an edition mismatch when the null is missing (TEDS-D046).
- Resolve module UUID, channel groups, directions, ranges, uncertainty, sample representation
  and timing in one capture. Expose unresolved links. Preflight all output lengths without
  assuming an EEPROM size.
- Inventory mandatory, conditional and optional records from the actual publication.
  Cross-reference the [topic inventory](../../data/records-1451-0-2024.json) and any
  additional record classes. Table 72 (p. 239) defines access codes 1–17 and manufacturer
  codes 128–255. Map code 11 to `location-title` separately from geographic `location`
  (TEDS-S042). Verify the identifier table against the selected edition. Preserve unknown
  tuple headers, order and values. Keep physical page transforms and common record
  integrity separate.

## Verification and exit criteria

Use independent captures with two inputs and one output. Test truncated headers, length
overflow, duplicate singletons, bad checksums, missing channels, replacement during capture
and unchanged output on failure.
Check the directory checksum, individual block checksums and whole-image
checksum independently. Test out-of-range offsets, a declared block shorter
than its checksum, both SubSum types, and text with and without a final null.
Verify that an absent EUAS record is reported without failing the module.
Decode a valid 2007 image under `Ieee1451_0_2024` and require an explicit identifier
mismatch, unchanged output and no call into the 2007 codec. Test each Compress code.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_77.md` with the tested revision, source references,
delivered `common-2024-topology` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
