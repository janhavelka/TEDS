# Codec invariants

1. Bind source, edition, bit limit and layout explicitly. On a physical port
   bind its identity, ROM, exact profile and both connection and configuration
   generations. Recheck them at transfer boundaries, before publication and at
   use. Serialize source changes or detect content revisions. A failed transfer
   leaves its output view unchanged. Discard dirty scratch and never treat an
   older view as fresh. Preserve a completely captured but corrupt original
   separately for diagnosis.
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
6. Keep the optional memory adapter outside `include/` and `src/`. Use one
   reviewed driver revision shared with the caller. Run inside the single bus
   owner's serialized context or its bounded interface. Avoid recursive leases,
   waiting on the same executor and hidden retries. One deadline covers the
   operation. Keep memory work outside acquisition and control deadlines.
7. Preflight maintenance against an immutable complete backup. Merge authorized
   logical bits into the original image, update applicable checksums and verify
   the physical extent. Leave programming units and uninterrupted copy power to
   the driver. Recheck targets before every unit. Require an exact full readback
   in the same generation. Verify the format before retiring the backup for a
   formatted target. Only [explicit recovery](69_extension-recovery.md) can
   retire a verified blank preimage as restored blank. Never admit it as TEDS.
   Preserve failed, partial and uncertain outcomes without automatic replay.
   The owner supplies authorization, durable recovery and application policy.

See [reader API](../reader-api.md), [format baseline](../format-baseline.md)
and [consumer boundaries](../consumer-integration.md).
