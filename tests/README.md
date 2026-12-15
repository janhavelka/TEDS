# Native test provenance

The fixed Basic TEDS fixture uses the public bit map in
[IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf),
printed page 8. The example is synthetic; it does not claim an assigned
manufacturer identity. The raw fields 0x1234, 0x2345, 0x12, 0x2A, 0xABCDEF
produce bytes 34 52 D1 48 AA EF CD AB by direct field placement, independent
of the driver functions. This tests the raw layout, not Chr5 or semantic
validity. Raw all-ones identity is retained but is not an ordinary sensor.

For the page fixture, payload bytes 0–30 sum to 465, whose low byte is 209,
so the checksum is 47 (0x2F). The eight synthetic application bytes sum to
1200; adding 465 gives low byte 129, so the legacy checksum is 127 (0x7F).
The tests also inject a single-bit change at every byte in the physical page
and check output preservation on failure. Additive checksums have limited
error-detection capability; no authentication is implied.

Capacity cases are calculated from four or sixteen pages of 31 payload
bytes. Bit tests cover explicit expected bytes, invalid widths, overflow,
truncation, 64-bit operations and unchanged outputs. These are primitive
tests, not an external reader interoperability or a complete TEDS codec.

## Read-only integration cases

[Reader tests](test_reader.cpp) use independent arithmetic and synthetic
input. The first page contains the eight example bytes followed by 0x84
and 0xBC. The first two bits are zero and the next eight are 33. The sum
is 1520 before the 0x10 checksum. The next six bits remain unparsed.
Each subsequent page uses a last byte equal to its page index and the
corresponding additive inverse at the start.

The fake source returns at most 13 bytes per call with a four-byte offset.
It injects a short success, an impossible count, a source change and distinct
read failures. Both 128-byte and 512-byte captures are corrupted one byte at
a time. The mapping must leave the entire destination unchanged on failure.
Every first template number from 0 to 255, other selectors, early truncation,
special manufacturer patterns and all nonmatching edition tags are tested.
The [consumer](../examples/consumer/src/InspectExample.h) uses 0x94 for template 37.
These vectors exercise prefix extraction only. They are not complete sensors.

[Consumer builds](consumers.cmake) compile and run separate host projects
using a subdirectory, direct reviewed sources, an installed package and a
disabled product with an absent library path. The
[example commands](../examples/README.md) cover PlatformIO and ESP-IDF.
