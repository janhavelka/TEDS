# Consumer integration

TEDS and [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM) are
independently versioned libraries. TEDS owns the format; the memory library
owns chip commands. ADC libraries and complete firmware applications are not
dependencies of either portable core.

## Binding and storage adapter

A firmware port service binds one or more sensor identities to its board
resources and measurement channels. It supplies explicit standard/edition,
memory profile, read-only or maintenance permissions and a bounded storage
adapter. That adapter translates TEDS logical image and region requests into
exact memory operations and returns precise errors. The chip driver owns
programming row geometry; the TEDS codec owns format placement and checksums.
A file/RAM adapter uses the same logical interface without hardware.

The optional OneWireEEPROM adapter is not implemented yet; it will be an
explicit target here, requiring both reviewed interfaces. Do not invent a
dependency pin before a usable reviewed revision exists.

## SensorCore, FieldCore and MachineCore

- SensorCore selects a descriptor component and a concrete memory-device
  binding under its existing bus-owner model, native CMake/ESP-IDF and
  reviewed exact-source dependencies.
- FieldCore uses the source build-profile manifest and generated PlatformIO
  configuration for exact release/commit pins and selected product wrappers.
- MachineCore owns local sensor ports; a remote module remains the owner of its
  physical memory. Consume the module's validated descriptor, identity,
  calibration generation, channel validity and health instead of treating its
  remote memory as a local device.
- Products without TEDS omit the corresponding dependencies; offline
  descriptor decoding may omit OneWireEEPROM entirely.

These are planned integrations. The chip library's public
[consumer contract](https://github.com/janhavelka/OneWireEEPROM/blob/main/docs/consumer-integration.md)
contains its ownership and write requirements. The TEDS core never schedules
bus work, supplies pins, changes excitation or admits calibration.

## Identity and write safety

Discovery is read-only. Distinguish no device, transport or checksum failure,
unsupported profile or template, corrupt data, invalid calibration and valid
descriptor. ROM ID, TEDS identity, port identity and channel identity remain
distinct. Bind results to the connection/configuration generation and reject
stale results after replacement.

Validate encoded size, layout, permissions and target identity before an
authorized maintenance write; preserve raw backup and recovery status.
Do not write third-party sensors during discovery. Chip-specific programming
and readback are handled by OneWireEEPROM. Once programming starts, a caller
timeout or cancellation must not prematurely release programming power or
bus ownership; uncertain completion is not a verified update. The consumer
applies a descriptor only at a safe configuration boundary after checking
the actual measurement path. Keep memory traffic out of acquisition and
machine-control deadlines.

No physical port, chip driver, firmware binding or complete TEDS codec is
qualified by the current primitive implementation.
