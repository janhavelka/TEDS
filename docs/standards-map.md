# Which TEDS format do I have?

A Transducer Electronic Data Sheet describes a transducer, module, channel or
interface. A load cell on an analog input is one case. A multichannel digital
instrument, an actuator output, a wireless node and an RFID tag need different
metadata and can have different encodings.

Start with the publication and edition specified by the producer. Then identify
the record, how it was stored or transported, and what the application intends
to do with it. Keep the unmodified input and the evidence for each choice.
An unexplained byte array remains unclassified. Neither a plausible serial
number nor a valid checksum establishes its format.

## Publication to data model

Each row identifies a separate review target. The
[publication catalogue](teds-standards-catalog.md) carries official links,
publication status, adoptions, drafts and historical gaps.
[Indexed publications](../data/standards.json) link each published entry to a
[source](references/sources.json) and each format to its [coverage](../data/coverage.json).
The reprints 21451-4, 21450 and 21451-2 retain distinct edition tags.
Each can use the corresponding IEEE codec after tests show identical
results under both tags. 21451-1 and 1451.1 describe an information model
without codec IDs or tags. The redraft 21451-7 keeps its own codec
(TEDS-D039, TEDS-D059).

| Publication or family | Unit to interpret | Implementation boundary and useful test |
| --- | --- | --- |
| [IEEE 1451.4-2004](https://standards.ieee.org/ieee/1451.4/2168/) and [21451-4:2010](https://www.iso.org/standard/54368.html) | Compact transducer identity and a bit stream of template sections | The 2004 API supports raw prefix inspection, selected image operations, [ordinary Basic identity and Chr5](reader-api.md#ordinary-basic-identity). The [voltage](templates.md#voltage-output-sensor), [current-loop](templates.md#current-loop-sensor) and [bridge](templates.md#bridge-sensor) codecs cover Templates 30, 31 and 33. [Resistance and divider](templates.md#resistance-and-divider) cover 32 and 39. [Displacement and strain](templates.md#displacement-and-strain) cover 34 and 35. The [thermocouple](templates.md#thermocouple), [RTD](templates.md#rtd) and [thermistor](templates.md#thermistor) APIs have focused local checks for 36, 37 and 38. [Template 40](templates.md#calibration-table) preserves calibration points in both domains. [Template 41](templates.md#polynomial-calibration) preserves polynomial segments, powers and coefficient words in both domains. [Template 42](templates.md#frequency-response) records frequency and signed deviation. [Microphones](templates.md#microphones) cover fixed sensitivity on 27, a fixed preamplifier alone on 28 and capacitive 29. The [ISO tag](reader-api.md#iso-mixed-mode-raw-operations) supports only raw Basic, prefix inspection and ordinary pages. Compare logical bytes, a paged dump, a separate application register and virtual containers. Test a microphone, an RTD and a bridge. |
| [IEEE 1451.0-2024](https://standards.ieee.org/ieee/1451.0/11001/) | A collection of TEDS for modules, individual channels and interfaces, selected by access code (11.2.2.1, Table 72) | Preserve the access code and the 5-octet identifier: family, submember, class, version and tuple length (6.3, Table 11). Exercise a module with two input channels and an actuator output, including different units, timing and calibration direction. [Record map](ieee1451-0.md). |
| [IEEE 1451.0-2007](https://standards.ieee.org/ieee/1451.0/3441/) and [21450:2010](https://www.iso.org/standard/54356.html) | Earlier common functions and TIM records. 21450:2010 was prepared as 1451.0-2007, adopted by fast track and reprints its pages without a byte-level change. | Capture the exact revision and interface. The length and checksum envelope matches 2024. The 4-octet identifier (8.3, Table 41), 10-octet UUID, 8-octet time values and access codes 1–15 differ. Reject automatic upgrades. |
| [IEEE 1451.2-1997](https://standards.ieee.org/ieee/1451.2/2165/) and [21451-2:2010](https://www.iso.org/standard/54367.html) | Digital transducer module, channel, calibration and related identification blocks | Test text identification, application-specific and extension blocks independently. Keep the transducer interface and its addressing outside the block codec. |
| [IEEE 1451.3-2003](https://standards.ieee.org/ieee/1451.3/2167/) | Distributed, multidrop digital channels | Historical, withdrawn. Preserve endpoint and channel association. Verify record boundaries separately from synchronization or link timing. |
| [IEEE 1451.5-2007](https://standards.ieee.org/ieee/1451.5/3299/) | Wireless interface and radio-specific data on the 1451.0-2007 envelope | Its PHY TEDS has a 4-octet identifier with family 5 and class 13 (5.3.1, Table 3) and four radio types: 802.11, Bluetooth, ZigBee and 6LoWPAN (Table 5). Pair a captured PHY record with the actual radio profile and its common records. Do not select a radio from a sensor template. |
| [IEEE 1451.7-2010](https://standards.ieee.org/ieee/1451.7/4582/) and [21451-7:2011](https://www.iso.org/standard/55511.html) | RFID tags with integrated sensors or actuators | Map tag regions and identifiers separately from the reader commands. Test restricted and short reads with a known tag profile. |

The [NIST workshop diagram](https://nvlpubs.nist.gov/nistpubs/Legacy/IR/nistir6930.pdf#page=42)
identifies the legacy digital block groups. A [2008 NIST-hosted paper](https://tsapps.nist.gov/publication/get_pdf.cfm?pub_id=824642)
distinguishes the original digital interface from proposed integrations with
the common model. Similar field names cannot justify a shared binary parser.

## What belongs to another layer?

| Question | Owner |
| --- | --- |
| What does a record mean? | Edition-specific codec, including units, ranges, selectors, identifiers and extensions |
| Which bytes belong to that record? | Explicit storage mapping or container reader, with checksum and region evidence |
| How do I acquire the bytes? | Local owner and selected adapter, file tool, tag reader or protocol client |
| How does a processor present devices? | Application model or gateway. See IEEE 1451.1-1999 and ISO/IEC/IEEE 21451-1:2010. |
| How are messages delivered? | Network services and transports. [IEEE 1451.1.6-2025](https://standards.ieee.org/ieee/1451.1.6/11619/) specifies MQTT carriers. Receiving arbitrary MQTT or CAN payloads supplies no edition evidence. |
| What happens to a signal? | Measurement or control application. See IEEE 21451-001-2017 for signal treatment. |
| Is the result trustworthy and applicable? | Consumer checks identity, source, permissions, calibration domain, freshness and physical limits. |

No transport or recommended practice is registered as an EEPROM dialect.
Drafts, legacy 1451.4 D0.9x images and vendor containers need specific provenance
and separate handling. A project authorization alone creates no stable codec tag.

## Mixed-mode coverage

The [mixed-mode clause map](ieee1451-4.md) links the interface, storage,
language and service requirements to current evidence and unresolved issues.
The [template inventory](templates.md) gives individual IDs, branch research and
source gaps. These groups describe the scope of the catalogue, independent of
implementation order.

| Group | IDs or format element | Review focus |
| --- | --- | --- |
| Identity and topology | Basic, special IDs, node lists | Distinguish ordinary raw fields, alternate layouts, memory identity and associations |
| Dynamic and acoustic | 25–29, 43 | Acceleration, force, microphones, charge and preamplifier combinations |
| Electrical and mechanical | 30–35, 39 | Voltage, current loop, resistance, bridges, differential transformers, strain and dividers |
| Temperature | 36–38 | Thermocouples, resistance thermometers, thermistors and their individual conversion domains |
| Calibration | 40–42 | Point tables, segmented polynomial curves and frequency response |
| Extensions | Manufacturer definitions, user data, TDL | Determine version, selector, bounds and access semantics before traversal or modification |
| Placement | Class 1, Class 2, single or multiple nodes, virtual files | Qualify the electrical interface independently from the image and file layout |

A raw template number only identifies where further interpretation must start.
The prefix reader stops there even for a listed ID. Unknown-length content
prevents subsequent traversal. Preserve the entire source, including padding,
checksums, unused pages and opaque bits, for exact export.

## Cross-format projection

A presentation layer may expose common views. Keep source record identifiers,
edition, units and transformation history next to each projected value. Never
write a converted record back through a view that lost information.

| Concept | Mixed mode | Common-function review target | Loss to prevent |
| --- | --- | --- | --- |
| Identity | Basic manufacturer, model, revision and serial | Module UUID, channel association and identification text | Substituting a chip ROM, network address, label or generated serial |
| Quantity | Template-specific measurand, electrical and physical range | Channel type, units, range and unit extensions | Assuming equal dimensions mean identical measurands or that input and output directions match |
| Calibration | Table, polynomial or response template | Calibration model, identity and response records | Dropping validity intervals, frequency axes, units, provenance or dependency on another channel |
| Access | Physical placement or virtual file | Record class and service context | Removing permissions or turning a description into an executable command |
| Missing information | Unknown template, special identity, unresolved text | Unknown tuple, version or reference | Using zero for absent fields, inventing conversions or skipping an unbounded region |

## Evidence still needed

For each codec, obtain the authorized publication, referenced editions and
corrections. Trace every applicable clause and variant to a fixture, its origin,
expected decoded value or error and an implementation test. Include malformed
inputs and unsupported editions. Publish only supported subsets and missing
evidence. The [verification plan](verification.md) separates software tests,
independent tools, actual hardware and conformance.
