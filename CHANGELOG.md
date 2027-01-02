# Changelog

All notable changes are documented here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses
[Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

Added [ISO/IEC/IEEE 21451-4:2010](examples/README.md#selecting-the-raw-edition)
support for raw Basic reads and writes, prefix inspection and ordinary
page encoding and decoding. Capacity planning, semantic identity,
templates and special mappings remain limited to IEEE 1451.4-2004.

Corrected the offline bench plan and preflight for case 65. Saved node
assembly is available. The case stays blocked on multi-region driver
evidence, the adapter and bench integration. The [port example](examples/README.md#port-snapshots)
shows which data survives a short record and when a missing page
invalidates the entire snapshot.

The [port example](examples/README.md#port-snapshots) now retains
complete offline node sets, decodes ordinary Basic separately from raw
inspection and optionally reports a complete Template 33 bridge.
Missing pages and changed node bindings invalidate the whole port.

Added [offline node assembly](include/TEDS/NodeImage.h) for ordinary
IEEE 1451.4-2004 captures. Callers can check the plan before copying
an unaligned logical image. A separate profile selects discontiguous pages.

The [offline inspector](examples/README.md#draft-09-basic-from-a-logical-file)
now accepts `--draft 0.9` with explicit `--framing preamble` or
`--framing slice` for logical files. It leaves all bits after Basic opaque.

Added [draft 0.9 raw Basic](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#draft-09-basic)
inspection and encoding for a known slice or a logical image starting
with 64 ones. The caller supplies the revision and framing. Published
prefix inspection still stops at the first 14 ones.

Added [offline DS2430A mapping](https://github.com/janhavelka/TEDS/blob/main/docs/reader-api.md#application-register-captures).
The caller supplies two regions and the original lock evidence. Only a
confirmed lock and a valid combined checksum on one capture permit
assembly. The [saved capture example](examples/README.md#assemble-a-saved-ds2430a-capture)
shows why a matching checksum still needs a matching generation.
Offline plans preserve the eight application bytes. The register mapper
rejects draft captures. There is no device command.

Added an [internal offline editor](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#lossless-record-editing)
for a single stored occurrence in a complete IEEE 1451.4-2004 record.
Local tests cover all three bridge precisions, retained raw codes, user
tails and padding. The [location example](examples/README.md#check-a-bridge-location-change)
shows how to compare two saved images. The CLI cannot apply edits.
Physical updates and independent editor exchange remain separate.

Added [exact record sizing](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#exact-record-sizing)
for selected IEEE 1451.4-2004 records. The internal writer checks logical
bit windows and complete ordinary page images, including user text and
zero fill. Existing single-record projections share its sizing pass.
The [bridge example](examples/README.md#from-bridge-bits-to-pages)
shows how a 294-bit minimum maps to a complete 16-page image.

Added [internal extension handling](https://github.com/janhavelka/TEDS/blob/main/docs/architecture.md#extension-definitions)
for IEEE 1451.4-2004. Decoding manufacturer and user fields requires
pinned definitions. A separate known length lets the reader skip an
opaque manufacturer body. A user section requires a matching Basic
association and validation code. The [inspector example](examples/README.md#user-slices)
shows where public inspection stops. Tests use synthetic definitions.
No production extension is registered.

Added [typed calls and examples](examples/README.md#microphones) for
IEEE 1451.4-2004 microphones with built-in
preamplifiers (27), standalone preamplifiers (28) and capacitive
microphones (29). Programmable and embedded paths stop at the first
disputed property and retain the rejected section on inspection.
The [example guide](examples/README.md#microphones) shows the exact
Template 29 input limit and how to preserve an unknown polarization.

Added [typed calls and examples](examples/README.md#acceleration-and-force)
for IEEE 1451.4-2004 sensors with fixed IEPE acceleration and
force (25) and fixed charge amplifiers alone (26 and 43). Traversal
stops before disputed properties in the other arrangements.
The [example guide](examples/README.md#acceleration-and-force) now
distinguishes the typed decoder diagnostics from the inspector's
74-bit prefix limit.

Fixed the RTD and thermistor reference links in the packaged
[example guide](examples/README.md). Local checks cover IEEE 1451.4-2004
sensor Templates 30–39 in both directions. The offline inspector still
stops at the first standard template ID.

Added offline campaign planning and fixture checks in the source checkout.
The [read-only rehearsal](examples/onewire-bench/README.md) exercises the
ordinary reader on a simulated bus. Offline replay compares whole memory,
logical bytes and selected Template 33 fields against a supplied reference.
Offline frame import checks both reads and retains the original frame
and caller context for receipt verification.
The attended rehearsal asks separately before each fake observation and
saves a summary with individual receipts and skipped or blocked cases.
The new `verify-run` command checks a complete offline rehearsal against
its request and summary receipt. A fresh run ID links the summary to
its simulated captures. Version 2 requests and version 3 summaries bind
each selected case to a fixed host observer and chip profile. Retain the
original runner and builds for earlier evidence.
The runner limits each helper response during collection and stops a
stalled child. It rejects incomplete decoder results before saving a case.
Incomplete Basic identity and Chr5 fields in bridge references stop the
runner before any operator prompt or decode.
The host tests alternate independent sensors on one simulated line and
check each frame against its own ROM and reader reference.
They also exercise eight simulated failures through the fixed observers
and attended runner, checking cleanup and retention of earlier receipts.
Attended simulations can select either sensor per case, even with
identical memory images. Preflight rejects reader labels shared with
the board or owner.
The ESP-IDF observation component selects one case and chip profile and
formats a bounded capture. Target linking still needs a compatible driver.
Live operations remain disabled.

Added a [thermistor example](examples/README.md#thermistor) and
measure, encode and decode calls for IEEE 1451.4-2004 Template 38.
The application handles curve evaluation and compensation.

Added a [resistance temperature detector example](examples/README.md#rtd)
and measure, encode and decode calls for IEEE 1451.4-2004 Template 37.
Reads expose both the selected branches and the resolved reference
resistance and coefficients.

Added a [thermocouple example](examples/README.md#thermocouple) and
measure, encode and decode calls for IEEE 1451.4-2004 Template 36.
They preserve the reference choice and expose temperature in degrees
Celsius and output in volts. Application code owns compensation.

Added [transformer and strain gauge examples](examples/README.md#displacement-and-strain)
and separate read, measure and write APIs for IEEE 1451.4-2004 Templates
34 and 35. Unknown fixed-width gauge choices survive inspection and exact
export. Undefined travel selections stop decoding at the selector.

Added an optional [ordinary memory reader](https://github.com/janhavelka/TEDS/blob/main/docs/consumer-integration.md#ordinary-memory-reader)
for DS2431 and original DS24B33. The serialized owner supplies the
driver, binding and grant. [Native clients](examples/README.md#installed-ordinary-memory-reader)
can select the installed reader independently of the core. Host tests
use the driver's fake bus with DS2431 A2+ and original DS24B33.
Discard prior DS24B33 staging before attempting a read. The pinned
driver fails to compile for Arduino ESP32-S3 and the tested ESP-IDF targets.

Added separate IEEE 1451.4-2004 [resistance and divider APIs](examples/README.md#resistance-and-divider).
Template 32 supports four resistance representations. Template 39 keeps
assigned and stored V/V ranges distinct. Both measure whole logical
records and preserve the original on decode.

The [host parser](https://github.com/janhavelka/TEDS/blob/main/docs/tdl.md)
checks the original user TDL worksheets in a source checkout.
It validates file sums, identities, fields and explicit dependencies.
Schema 2 includes nested selections and arrays, omitted access levels
and named or inline units. The parser returns a tree only after all
reachable files pass. The [host compiler](https://github.com/janhavelka/TEDS/blob/main/docs/tdl.md#compiling-isolated-user-bodies)
checks selected source digests and produces bounded Descriptor v1 tables.
Owner 16382 requires caller framing for isolated tests. Full records still
require separate user association. The embedded library and archives
omit both Python tools and their generated catalogues.
Local tests cover six original sources, 42 valid isolated images and four
undefined selections. Human review of the [literal vectors](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_24.md#next-action)
is pending.

The [local audit](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_67.md)
covers raw inspection, ordinary IEEE 1451.4-2004 Basic identity, shared
record traversal, host consumers and simulated storage. The sixteen
[sensor examples](examples/README.md) measure, write and read complete
single-sensor records for selected layouts of IDs 25–39 and 43.
The [table](examples/README.md#calibration-table)
and [polynomial](examples/README.md#polynomial-calibration) examples use
isolated records. Local read and write checks passed in both electrical
and physical domains for Templates 40 and 41. The [frequency response
example](examples/README.md#frequency-response) passed local checks for
Template 42. Only the internal traversal was tested with a specific
preceding Template 30 sensor and a following Template 40 table.
All three calibration templates await publication of their handoffs.

The Template 40 writer now checks space through closure before reading
the caller's points. A limit below 64 bits or a buffer too small for
the requested limit gives `BufferTooSmall` without field coordinates.
For a valid request with sufficient workspace and both buffers covering
the limit, a short write at 64 bits or above identifies the first
incomplete field. The destination stays unchanged on failure.

Local branch evidence covers both directions for Templates 29–39.
Programmable settings and embedded or attached identities still limit
25–28 and 43 to the fixed layouts described above. Release candidate
package and target checks, remote CI, hardware tests and independent
editor exchange remain open.

### Fixed

- Correct 25 nV/V bridge rounding on x87 when the math library rounds
  the product before addition. Check the sensor examples and their
  worksheet generators for changes to reviewed evidence.

- Preserve linear and geometric results when the math library rounds
  the product to double or x87 extended precision before addition.
  Report the first invalid Basic field or reachable text character
  before later errors.

- Report an unknown enumeration when a bound property has no matching
  meaning, including an empty list. Preserve its raw index for unchanged
  export. Reject a new unmapped index before committing output.

- Preserve finite geometric field values when the unscaled power exceeds
  double range. Correct false acceptance and rejection near the largest
  finite double. Avoid double rounding on x87 in both the geometric
  endpoint and the reported quantization error. The internal scalar
  and descriptor tests use synthetic parameters.

### Added

- Measure, write and read [Template 42](examples/README.md#frequency-response)
  frequency response records for IEEE 1451.4-2004. Keep signed amplitude
  deviation, frequency and both codes in wire order. Check the full extent
  of fixed-width property arrays before traversing their elements.

- Add [Template 41](examples/README.md#polynomial-calibration) for isolated
  IEEE 1451.4-2004 polynomial records. Keep interval starts, term order and
  binary32 words. Check individual counts and total terms before publishing.
  [Local acceptance](https://github.com/janhavelka/TEDS/blob/main/docs/reports/prompt_20.md)
  passed for both domains. The four handoffs await publication.
- Measure, write and read an isolated [Template 40 table](examples/README.md#calibration-table).
  Preserve both point codes and the independent variable. Report empty tables
  without applying any calibration.
- Measure, write and read a [voltage-output sensor](examples/README.md#voltage-output-sensor)
  with IEEE 1451.4-2004 Template 30. Preserve the selected voltage precision,
  physical units, coupling, optional excitation and calibration metadata.
- Measure, write and read a [current-loop sensor](examples/README.md#current-loop-sensor)
  with IEEE 1451.4-2004 Template 31. The fixed span assigns 4 and 20 mA
  without consuming bits. The other span stores two binary32 values in A.
  Choose loop power or an external DC or bipolar DC supply. All five
  sensor codecs share physical units and framing and link independently.

- Measure, write and read a complete IEEE 1451.4-2004 [bridge load cell](examples/README.md#bridge-load-cell).
  Template 33 uses one reviewed descriptor for all three electrical precisions,
  all physical measurands and quarter, half and full bridges. The reader keeps
  the original logical image. Independent editor and bench evidence remain open.

- Internal IEEE 1451.4-2004 record operations connect Basic, selectors,
  scalar fields and the descriptor traversal. Inspection retains earlier
  valid sections on failure. Complete decode and writes are transactional.
  Tests also supply isolated definitions.

- Compare the inspector's 74-bit stop with the 173-bit synthetic record
  in the [offline example](examples/README.md#offline-inspector). The
  inspector leaves the body and closing bits untouched.

- Internal IEEE 1451.4-2004 framing reads and writes selectors, owner
  changes, template IDs and terminal ASCII. The independent worksheet
  uses bounded mock bodies. The public prefix reader still stops at the
  first special selector, Basic boundary, descriptor or IEEE ID.

- Bind internal IEEE 1451.4-2004 numeric, enumeration and text fields.
  Keep raw codes for export, report rounding in field units and convert
  quantity and ratio units explicitly.

- Classify IEEE 1451.4-2004 Basic selectors and read or write ordinary
  identities with an exact bit limit. Convert all 32 Chr5 codes. A Basic
  letter outside A–Z gives a read warning and prevents a semantic write.

- Compare three checksum-valid pages in the
  [offline inspector](examples/README.md#offline-inspector). The CLI reports
  raw Chr5 codes 18, 0 and 31. The separate identity API warns on space and @.

- Replay the firmware example's synthetic page in the offline inspector.
  Compare the 74-bit prefix with the full payload and its opaque tail.

- Compare direct and callback prefix inspection at 64, 73 and 74 bits
  in the standalone consumer. Exercise synthetic descriptor arrays and
  caller storage limits in a separate test.

- Add local port and remote display examples. Exercise replacement, late
  completion, interrupted writes and raw inspector comparisons on the host.

- Verify a host archive, relocated CMake packages and disabled, logical,
  raw and region clients. The reviewed-source example now uses a static
  library so unreferenced codec objects can stay out of the executable.

- Add `RecordProjection` for checked access to opaque originals and raw
  prefix ranges. The inspector uses it with the existing schema 1 output.

- Add the native `teds_inspect` command for raw prefix inspection,
  bit comparison and exact file export. Native command tests use Python 3.9+.

- Add explicit page selections and the optional CMake region contract
  for repeated reads and passive programming footprint checks. Host tests
  use a fake owner. No chip driver or programming command is included.

- Add host-only file capture, explicit logical or paged views and
  unchanged export to a new file. Named virtual containers remain open.
- Add bounded bit access, raw Basic TEDS encoding and decoding, additive
  checksums, page transforms, capacity planning and a snapshot reader.
- Add internal scalar conversions with retained raw codes and signed
  quantization error. Exhaustive
  `Status` switches must handle `UnsupportedFormat` and `NonFinite`.
- Add internal section inspection and preflight framing writes for
  synthetic rules. Exhaustive `Status` switches must also handle
  `UnsupportedContent`, `Malformed` and `LimitExceeded`.
- Add internal Descriptor v1 and DecodedResult v1 with bounded sizing,
  inspection, decode and body encoding. Tests cover synthetic layouts
  and the reviewed layouts of all sixteen sensor definitions.
- Use `encodeApplicationRegisterPage` and `decodeApplicationRegisterImage`
  for the register and page checksum. Reject empty checksum verification
  and overlapping multi-page transforms. Empty checksum generation returns zero.
- Run CTest and the Python checkout checks with `python scripts/test_host.py`
  after building the host tests.
- Generate `TEDS/Version.h` from `library.json`. Preserve the full prerelease
  string in `teds::VERSION` and check installed CMake version requests.
- Test four CMake consumer modes, a literal DS2430A image, metadata and
  sizing failures, strict native and 32-bit builds, Clang, sanitizers,
  API documentation, Arduino ESP32-S3 and four ESP-IDF targets.
- Link coverage, source revisions, template IDs and common-function topics
  to the [evidence register](https://github.com/janhavelka/TEDS/blob/main/data/evidence.json).
  Check stale references and unsupported claims in the source checkout.
- Record the [standards findings](https://github.com/janhavelka/TEDS/blob/main/docs/audit-2026-12-16-standards.md),
  template inventory, memory budgets and integration contracts.

### Changed

- Pass an explicit `Edition` and `Bytes`, `Buffer` or `Bits` views to format
  operations. Check `.status` on the `CodecResult` returned by Basic,
  prefix and page calls.
  Failures can identify the bit offset and field or block index. Short output
  returns `BufferTooSmall`. Short input returns `Truncated`.
- Stop at bit 14 for special first values. Both prefix inspectors preserve
  the raw template ID and flag values outside 25–43.
- Rebuild consumers together. `ReadSource` adds an optional trailing `check`
  callback. `CapacityPlan` adds `freePartialBits` and `physicalBytesRequired`.
  Check all `[[nodiscard]]` results.
- Install only exported headers. Validate the PlatformIO and ESP-IDF
  archives against the source inventory and report both SHA-256 digests.
- Complete the [preparation review](https://github.com/janhavelka/TEDS/blob/main/docs/prompts/AUDIT.md)
  and consolidate development work into one 77-stage sequence. Check
  evidence for template branches, edition parity, maintenance and CI.

[Unreleased]: https://github.com/janhavelka/TEDS/tree/main
