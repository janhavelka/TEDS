# 37 — Implement bounded node lists and selected region mapping

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Storage and host tools**. Type: **software**.
Prerequisites: [8](8_audit-raw-foundation.md), [9](9_mixed-mode-evidence.md), [75](75_selector-binding.md).
Produces: `multi-node-mapping`.
Consumes: `audit-raw-foundation`, `mixed-mode-evidence`, `selector-binding`.

## Objective and boundaries

Make a logical capture spanning nodes trustworthy and reproducible.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R005, TEDS-R007, TEDS-R013, TEDS-R017, TEDS-R022, TEDS-R023

## Source audit

Use docs/ieee1451-4.md as a source map. IEEE 1451.4-2004 defines the node rules in 4.1,
4.2.2, 6.2–6.4 and Figures 5–6 (TEDS-S032). A first value of 1 marks the one Node-List
node; the list holds the 64-bit URNs of the other nodes, one fewer than the node count. The
first listed node is the next TEDS node and listed memory is contiguous in list order. A
first value of 4 continues the previous node without its selector; 16383 skips the rest of
a node. There is no terminator. [Logical assembly](../format-baseline.md#physical-image-rules)
ends after the last listed node. The count field and
the position of the list node's own data are ambiguous. The count is the number of listed
URNs, excluding the list node (4.2.2), and a mismatch fails; data after the list in the
list node is preserved and not assembled, and writers put no TEDS data in the list node
(TEDS-D035). Require an independently assembled multi-node fixture. Check the current page
primitive.

## Complete implementation work

- Use 8's page baseline, 9's source and role matrix for the separate node clauses
  and 75's reviewed selector dispatch. Stage 12 supplies no selector meanings.
- Validate topology, mapping and exact logical bit requirements before copying data.
  Check these against caller-supplied spans offline. Stage 68 supplies and compares
  the available mapped bits on a device.
  Carry the original node order, source generations, region identities and integrity evidence.
- Cap node count and traversal length. Detect a missing or duplicate device, loops, overlap,
  out-of-range links and replacement. Validate the entire selected set before publishing or
  planning edits.
- Own the offline assembly plan used by 68. Take immutable captures and association
  evidence without driver or bus types. Use the existing page mapper for ordinary
  regions. Preserve exact bit extents through unaligned continuation. Bind each span to
  node identity, physical offset and length, generation, logical order and checksum
  scope. Validate list overhead and excluded regions. Select the profile through the
  [shared value](HANDOFFS.md#conditional-paths) or add it to the core. Under TEDS-D036
  check the whole data memory of each 1451.4 node from address 0, including checksums on
  every 32-byte page, even where logical assembly skips data. Keep ordinary multidrop
  discovery separate from the topology of one logical transducer.
- Provide independent fixture tests using this plan without the hardware driver. Include a
  crossed ROM association, overlapping metadata, a duplicate logical extent and two unrelated
  sensors sharing a bus. Distinguish identical numeric offsets in different node regions from
  actual overlap.

## Verification and exit criteria

Test discontiguous page subsets only under an explicitly selected non-1451.4 profile.
Test a bad final checksum, stale node, truncated Node-List, overflow and insufficient
capacity. Put distinguishable data after the list and at the end of the last
listed node. Verify only the latter enters the logical payload. Preserve both
physical captures. Reject an incomplete capture without publishing a shorter
record. Stage 60 checks the port snapshot when available.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Check the integrated diff against this prompt. Update affected API documentation, tests,
coverage and packaging. Delegate disjoint reviews where available. Keep shared interfaces and
Git with the lead.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_37.md` with the tested revision, source references,
delivered `multi-node-mapping` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Reread this prompt and follow [COMMON.md](COMMON.md) for the commit and sync checkpoint.
