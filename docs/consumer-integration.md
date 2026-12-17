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

The optional OneWireEEPROM adapter is not implemented yet; it will be target
`TEDS::onewire` in `adapters/onewire`, namespace `teds::onewire`, selected by
`TEDS_BUILD_ONEWIRE_ADAPTER` and off by default (TEDS-D054). It requires
both reviewed interfaces. Do not invent a dependency pin before a usable
reviewed revision exists. TEDS owns the format documents and the source
register; OneWireEEPROM links to a pinned TEDS revision and keeps only chip
facts. Bench firmware for stages 62–66 lives in the TEDS examples, uses the
optional adapter and pins a OneWireEEPROM tag (TEDS-D056).

## SensorCore, FieldCore and MachineCore

- SensorCore selects a TEDS component and a concrete memory-device
  binding under its existing bus-owner model, native CMake/ESP-IDF and
  reviewed exact-source dependencies.
- FieldCore uses the source build-profile manifest and generated PlatformIO
  configuration for exact release/commit pins and selected product wrappers.
- MachineCore owns local sensor ports; a remote module remains the owner of its
  physical memory. Consume the module's validated port snapshot, identity,
  calibration generation, channel validity and health instead of treating its
  remote memory as a local device.
- Products without TEDS omit the corresponding dependencies; offline
  record decoding may omit OneWireEEPROM entirely.

These are planned integrations. The chip library's public
[consumer contract](https://github.com/janhavelka/OneWireEEPROM/blob/main/docs/consumer-integration.md)
contains its ownership and write requirements. The TEDS core never schedules
bus work, supplies pins, changes excitation or admits calibration.

## Identity and write safety

Discovery is read-only. Distinguish no device, transport or checksum failure,
unsupported profile or template, corrupt data, invalid calibration and valid
port snapshot. ROM ID, TEDS identity, port identity and channel identity remain
distinct. Bind results to the connection/configuration generation and reject
stale results after replacement.

Before an authorized maintenance write, validate the size, layout, identity,
permissions, protection and budget for every physical operation. For a
multi-page change, write and verify page 0 with a deliberately invalid
checksum, then each other changed page, then the approved page 0. Include
both page 0 writes even when its final bytes are unchanged. A single-page
change writes and verifies just that page. There is no on-media commit
marker. A torn page can pass its checksum and the last acknowledgement can
be lost after a successful copy (TEDS-D038, TEDS-D058).

For ordinary and extension writes, the owner persists the complete original
and approved images, port, ROM, profile, connection and configuration
generations and pending state before mutation. Record each possible attempt
before issuing it and preserve unresolved driver effects across restart.
While pending, withhold normal admission even if the image decodes. After
interruption require fresh authorization, revalidation of the binding and
full readback in one stable generation. Resolve driver uncertainty separately.
Close only on the exact approved or original image with the applicable
format and integrity checks. Any restoration needs separate authorization.
Never replay automatically. Independent readers may see an intermediate image.

Locking an application register is an explicit, irreversible OneWireEEPROM command
that the owner issues after verifying the image; neither the core nor the
adapter locks, and the adapter only reports lock state (TEDS-D037).
Do not write third-party sensors during discovery. Chip-specific programming
and readback are handled by OneWireEEPROM. Once programming starts, a caller
timeout or cancellation must not prematurely release programming power or
bus ownership; uncertain completion is not a verified update. The consumer
applies a port snapshot only at a safe configuration boundary after checking
the actual measurement path. Keep memory traffic out of acquisition and
machine-control deadlines.

No physical port, chip driver, firmware binding or complete TEDS codec is
qualified by the current primitive implementation.

## Build and ownership audit

The build interfaces operate on the same core sources. Choose one provider
per final image. The [consumer examples](../examples/README.md) exercise
these paths independently of product code. The [read-only API](reader-api.md)
is available today. None of these examples binds a physical memory.

| Consumer | Integration path | Application duties |
| --- | --- | --- |
| SensorCore | Select a single TEDS component for host and ESP-IDF. Compile [the source list](../cmake/TEDSSources.cmake) once from a reviewed import, or register the root component once. Select memory hardware separately. | Bind a physical port to one or more channels. Carry acquisition source, identity state, configuration and connection generations. Invalidate affected associations on replacement. |
| MachineCore with local transducers | Use the same library in a local service. Share immutable observations rather than a mutable reader instance. | Capture outside control deadlines. Recheck generations, capability limits and calibration at application time. |
| MachineCore with remote channels | Use the remote owner's result contract. Receiving a port snapshot requires neither local chip access nor a TEDS parser. | Keep module, port and channel identities separate. Record sequence, freshness, health, calibration revision and source. Reject stale or incomplete updates. |
| FieldCore | Select the library in the product dependency manifest, regenerate PlatformIO configuration and keep the product binding (board, port and owner wrapper) inside the product. The memory adapter stays the optional target in this repository. | Pin an exact reviewed revision and verify both enabled and omitted products. Keep discovery out of periodic acquisition. |
| PC tools and other embedded projects | Link `TEDS::teds` from a subdirectory or installed package. The public header is `<TEDS/TEDS.h>`. A logical byte view requires no driver. | Identify the container and edition, preserve raw bytes, report uncertainty and apply application-specific limits. |

### Adoption status

SensorCore requires a reviewed release tag, exact normative edition and
images from at least two named independent editors for every template
listed as supported by that release. A product can enable a subset.
The broader research catalogue remains separate from the release support list. No firmware pin follows from
a successful standalone build.

Use `ReadSource::check` to test the captured connection and configuration
generations during acquisition. Recheck both before publishing a port snapshot.
A remote service may carry a port snapshot without exposing raw storage. The
owner remains responsible for integrity, provenance and freshness in either case.

### Reviewed-source component

For a project importing a reviewed snapshot under `vendor/TEDS`, retain
`cmake/TEDSSources.cmake`, `src`, `include`, the license and provenance. The
following fragment runs inside a selected component. Do not register an
additional TEDS component for that same snapshot.

```cmake
include("${CMAKE_CURRENT_LIST_DIR}/vendor/TEDS/cmake/TEDSSources.cmake")
if(COMMAND idf_component_register)
    idf_component_register(SRCS ${TEDS_SOURCES} INCLUDE_DIRS "${TEDS_INCLUDE_DIR}")
    target_compile_features(${COMPONENT_LIB} PUBLIC cxx_std_17)
else()
    add_library(teds_codec STATIC ${TEDS_SOURCES})
    target_include_directories(teds_codec PUBLIC "${TEDS_INCLUDE_DIR}")
    target_compile_features(teds_codec PUBLIC cxx_std_17)
endif()
```

### Data admission

A manual profile is a declaration and bypasses the parser. A file import
is also declared, even if its checksum passes. Physical read integrity,
device authentication, valid syntax, complete template interpretation and
usable calibration are separate facts. A prefix can provide diagnostic
fields only. Keep an unsupported template or reserved layout distinct from a
missing chip, a failed transfer and bad calibration.

Bind each observation to a stable endpoint and a single connection and
configuration generation. Carry a copy of the interpreted data or retain
immutable backing storage. Never reuse a previous sample's validity on a
new identity. One failed port must not invalidate unrelated channels.

### Adoption checklist

1. Review the release, exact edition, redistribution rights, supported template
   branches, malformed inputs and independent editor images. A product can
   select a subset while the public catalogue retains the wider scope.
2. Build the actual product with and without TEDS. Inspect linked components
   and the final link map for duplicate code and unwanted hardware drivers.
3. For physical use, qualify the separate adapter, exact chip, power, timing,
   replacement behavior and fault recovery. Keep discovery read-only.
4. Admit calibration or excitation only through the application's normal
   authorization and configuration process. A successful read never grants
   provisioning rights.
