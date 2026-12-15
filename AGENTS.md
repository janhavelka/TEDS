# TEDS engineering instructions

Read README.md, docs/decisions.md, docs/requirements.md and the relevant
format/architecture documents before making changes. Current user instructions
take precedence. Record significant design choices with stable decision IDs.

- TEDS is a portable data-format library. Keep memory commands in OneWireEEPROM,
  physical ownership in consumers and application calibration admission outside
  the codec. The optional storage adapter must not be a dependency of the core.
- Use explicit standard and edition selection. A ROM family, EEPROM capacity
  or a plausible field value cannot determine a TEDS edition. Preserve raw
  unknown records; never guess the length of an unsupported template.
- Use bounded C++17 operations with caller-owned buffers, checked arithmetic,
  explicit statuses, no required heap, exceptions, RTOS, GPIO or SDK types.
  Validate all input and capacity before modifying an output. Document output
  validity, truncation, precision loss, non-finite fields and cancellation.
- No arbitrary scripting or unbounded TDL interpretation on embedded targets.
  A host compiler for reviewed TDL definitions may produce bounded descriptors.
- Separate a mathematically valid checksum, structural validity, semantic
  validity, identity authentication, calibration suitability and conformance.
  Never imply one proves the others.
- Public tutorials are useful but not normative. For every codec feature record
  exact edition, clause/table, interpretation, tests and independent fixture.
  No invented normative statements or unlicensed template copying.
- Original code and notes use MIT. External publications and schema files
  retain their terms. Do not copy private firmware or restricted standards to
  this public repo. Pin reviewed dependencies and preserve notices.
- Run the repository checker, native tests and relevant consumer builds;
  distinguish actual checks, target builds, physical tests and independent
  interoperability. Do not create dummy tests or count self-roundtrip as
  independent evidence. No hardware claim from a host build.
- Inspect branch/upstream before edits, preserve concurrent work, commit scoped
  changes and sync when authorized. Never force-push or tag/publish releases
  without explicit authorization. Credit human contributors; omit AI trailers.

## Numbered implementation work

Use [START_HERE.md](docs/prompts/START_HERE.md) and [COMMON.md](docs/prompts/COMMON.md)
for numbered stages. Check real evidence before resuming. Run
`python3 scripts/check_promptset.py` and `python3 scripts/test_check_promptset.py`
when changing the plan. Review or preparation alone does not start implementation.
