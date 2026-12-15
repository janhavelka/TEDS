# Codec invariants

1. Bind source, edition, bit limit, layout and identity generation explicitly.
   Check bounds before I/O, each transfer and final owner validity. Scratch
   bytes may be dirty on failure. Publish a usable view only after completion.
2. Keep raw storage, logical payload and semantic fields distinct. Check all
   selected page checksums before exposing payload. Preserve originals, unused
   bits, record order, units, exceptional values, raw codes and unknown content.
3. Validate lengths, counts, scales, conversions, recursion, overlap and capacity
   before changing encoded outputs. Bound worst-case work and storage. Handle
   unknown lengths by stopping at the known boundary. Reject unsafe edits.
4. Distinguish partial inspection, valid structure, meaningful fields, verified
   provenance, registration, authentication and calibration admission. The codec
   cannot apply calibration or change a sensor’s excitation.
5. Keep IEEE 1451.4 packed templates separate from 1451.0 tuple framing.
   Select an exact edition. Verify each ISO adoption independently. Keep companion
   network services outside byte parsing. Host TDL processing emits reviewed,
   bounded descriptors for the embedded reader.
6. Keep the optional memory adapter outside `include/` and `src/`. Accept a
   bound driver from a caller. Preflight backups, identity, generation, permissions
   and capacity before maintenance. Preserve failed, partial and uncertain results.

See [reader API](../reader-api.md), [format baseline](../format-baseline.md)
and [consumer boundaries](../consumer-integration.md).
