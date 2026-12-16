# Codec conventions

Keep the existing `teds` namespace, `TEDS/TEDS.h` and `TEDS::teds` target. The
development API, including `teds::Status`, is not frozen before the first
release. Change it only through a recorded decision, and update the change log
and every consumer example in the same change. Apply the portable library
conventions for explicit statuses, concise Doxygen, deterministic resource limits, examples and
clean consumers. Do not create a device lifecycle inside a stateless parser.

- Use scoped edition tags, distinct byte and bit counts, explicit span lifetimes
  and checked conversions. Record exact consumed extent, residual capacity,
  stop reason and output validity. Preserve the numeric code of unknown values.
- Maintain direct RAM use, a bounded read source and optional file or hardware
  adapters as independent entry points. Keep chip commands out of the core.
- Use statically selectable descriptors. No hidden allocations, logging, tasks,
  exceptions, network requests or interpreter scripts in embedded code.
- Keep one portable source inventory in `cmake/TEDSSources.cmake`. Verify
  PlatformIO parity. Register every intended file in the exact `library.json`
  export list, including stage reports. Do not replace the list with wildcards.
- Preserve explicit disabled-feature and absent-driver builds. Keep board-specific
  configuration in applications and test the shipped archive from an external client.
