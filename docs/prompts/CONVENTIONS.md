# Codec conventions

Keep the existing `teds` namespace, `TEDS/TEDS.h` and `TEDS::teds` target. The
development API, including `teds::Status`, is not frozen before the first
release. Change it only through a recorded decision, and update the change log
and every consumer example in the same change. TEDS-D049 to TEDS-D051 record
the status, view and documentation shape. Apply the portable library
conventions for explicit statuses, concise Doxygen, deterministic resource
limits, examples and clean consumers. Do not create a device lifecycle
inside a stateless parser.

- Use scoped edition tags, distinct byte and bit counts, explicit span lifetimes
  and checked conversions. The runtime `Edition` tag is the only edition
  selector at an API boundary; namespaces only group code (TEDS-D050). Record
  exact consumed extent, residual capacity, stop reason and output validity.
  Preserve the numeric code of unknown values.
- Maintain direct RAM use, a bounded read source and optional file or hardware
  adapters as independent entry points. Keep chip commands out of the core.
- Use statically selectable descriptors. No hidden allocations, logging, tasks,
  exceptions, network requests or interpreter scripts in embedded code.
- Keep one portable source inventory in `cmake/TEDSSources.cmake`. Verify
  PlatformIO parity. Register every intended file in the exact `library.json`
  export list. Do not replace the list with wildcards. The package ships
  headers, sources, CMake files, manifests, licence, README, change log and
  examples. It excludes agent instructions, prompts, reports, tests and
  scripts unless P5 records a reason to keep one, and the ESP-IDF component
  uses the same filter (TEDS-D055). Until P5 applies that filter, the checker
  still requires prompts and stage reports in the list.
- Preserve explicit disabled-feature and absent-driver builds. Keep board-specific
  configuration in applications and test the shipped archive from an external client.
