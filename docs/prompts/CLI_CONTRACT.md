# Offline inspector contract

The host CLI lives outside the portable core. It takes an explicit source,
layout, edition and optional bit limit. An input may be a raw dump, a logical
image or a supported named file container. Do not infer the dialect from a suffix.
For 1451.0-family images it also takes the TEDS-D043 metadata: access code,
channel, text attribute and reported size. Report each missing item and never
derive it from the bytes. A historical draft uses stage 73's separate selector,
not an edition.

- Inspect without modifying the source. Report integrity, edition, interpreted
  extent, stop reason, identity and origin. Label synthetic and partial records.
- Expose units, precision, missing fields, unknown sections and capacity when
  supported. Never present absent values as measured zeros.
- Define stable machine-readable results and distinct exit codes for invalid
  arguments, incomplete input, unsupported content, integrity error and I/O loss.
- Validate a requested edit with a dry run and show the affected bits. Preserve
  unknown data and reject lossy or ambiguous writes. Export a separate file.
- No physical programming, sensor discovery or product calibration from the
  offline inspector. Keep real maintenance in the optional adapter and owner.
