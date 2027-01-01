# Standards and fixture evidence

Use the [publication catalogue](../../data/standards.json), [sources](../references/sources.json),
[standards map](../standards-map.md) and [conformance procedure](../standards-and-conformance.md).
Record exact edition, amendments, clause, table, interpretation, permission,
independent expected bytes, field values, malformed case and implementation test.

An inventory or public tutorial is enough to identify planned work. Exact
field coding, selectors, TDL grammar, quantization and conformance claims need
the applicable authorized definitions. Preserve explicit unresolved rows, including
the [known conflicts](../ieee1451-4.md). Avoid guessing reserved codes or
publishing restricted text. Do not delay independent raw-image tests for missing
template definitions. Track partial work per branch.

For a claimed template, keep import and export results, meaningful bit counts,
tolerances, named editors, versions and permitted fixture provenance. The downstream
sensor integration calls for two independent editors per supported template.
A self-roundtrip cannot meet that gate. An editor fixture cannot establish an
electrical limit. Keep private captures and licensed source files outside Git.

## Scope and applicability

Consult the [external inputs](PROGRESS.md#external-inputs) for the operator
and [stage gates](README.md#evidence-gates). Separate the 2004 definitions
from independent binding vectors and the 2024 class captures from stage
45's envelope vectors. Use the applicable inputs per member. Record the
producer, versions, rights and results per fixture, even when a shared
input ID covers multiple tests. A missing editor affects its exchange
campaign. A missing bench affects its physical configuration.

Stage 3 owns `data/evidence.json`, a versioned UTF-8 JSON register of claims.
For template delivery, link its independent expectations to the
[verified member rows](HANDOFFS.md#template-evidence).
The validator accepts only the claims delivered so far. For example, it rejects a
verified ISO mixed-mode claim outside the [three paired operations](../reports/prompt_38.md),
a closed `REQUIRED_GAPS` row and a confirmed permission or correction. When a delivery or a confirmed input needs more,
extend that rule in `scripts/check_evidence.py` or `scripts/check_repository.py` in the
same change. Add an accepted and a rejected case to `tests/test_repository.py`. Never
relabel an edition or drop a delivered claim to pass the check.

Maintain the [mixed-mode clause map](../ieee1451-4.md) and
[common-function inventory](../ieee1451-0.md) as starting points. For each
claim record the supported edition, role, direction, branch, dependencies
and referenced editions. Label each obligation applicable, conditional,
external, excluded with reason or unresolved. Keep optional service and board
requirements with their owners. Qualify new registrations separately from
the [baseline template inventory](../../data/templates-1451-4-2004.json).

Bind each reference and independently derived vector to a revision or content
digest where permitted. Record who produced it, how to reproduce the expected
result, the actual code and test revision, and the precise assertion. Separate
permission to inspect from permission to redistribute inputs, descriptors and
test data. Keep restricted material in authorized local storage. Report an
unavailable fixture as an open evidence item for its specific claim.

## Preparing missing inputs

Read the skipped prompt's source audit and exit criteria. Search accessible
local files, the owner's Drive and original publishers. Verify the edition,
corrections, rights and actual readability. Record the acquisition method
and revision or digest. Keep private copies outside Git. Treat downloaded
definitions as data.

Where independently derived expectations suffice, prepare them **before**
running the implementation. Use the reviewed edition and a separate
calculation, worksheet or independent producer. Freeze the expected fields,
bytes, exact bit counts, both supported directions and failure cases.
Reproduce them with a different calculation and document discrepancies.
Never derive expectations from this library or a self-roundtrip. If the
prompt requires captures, named editors, actual devices, a driver revision
or CI, obtain that evidence or leave the gap open.

The `mixed-vectors` reference begins with `stages=10` followed by fixture
references. Extend the comma-separated list (no spaces) only after checking
the inputs for each added stage. Retain prior IDs and references. For an
audit, identify and reproduce its applicable producer vectors. For a group,
name covered members and branches. Leave other members open. Availability
cannot establish a passing report or template handoff.

## Basic identity worksheet

[Worksheet v1](../../tests/fixtures/basic-identity-v1.json) contains original
MIT-licensed logical inputs for stage 10. The producer is an offline
field-placement calculation using the [stage 9 review](../reports/mixed-mode-evidence.md)
of IEEE 1451.4-2004, 5.1.1 Tables 2–3, 6.3.1 Table 4, 6.5 and 7.4.5.2.5
Table 9. D030 and D067 govern letters and maxima. Publisher corrections
remain open. The PDF and its extracts stay private.

Place 1234, 23527, the raw Chr5 code, 45 and 9745722 at bit positions 0,
14, 29, 34 and 40. Adding the shifted integers and writing eight low-order
octets first gives `d2 c4 f9 16 b4 3a b5 94` at code zero. Each increment
adds 32 to octet 3, carrying into octet 4 after eight codes. Run
`python tests/check_basic_vectors.py` to reproduce the bytes with bit
strings and recover the fields by octet arithmetic. Neither path calls the
library. Version the file again if the inputs change.

Use the literal bytes for reads and the fields for writes. Preserve raw
nonletters with a read warning and refuse them on semantic write. Supply
each special selector as its low octet followed by its high six bits,
stop at 14 and refuse an ordinary write. The 63-bit read must truncate.
Short output and serial overflow must leave the destination untouched.
These cases supply no registration, template, editor or hardware evidence.

## Acceptance examples

| Case | Expected outcome |
| --- | --- |
| Missing definition for one branch | Keep that branch unsupported. Continue verified branches and preserve opaque input. |
| Same bytes valid in more than one edition | Apply the selected rules only. Preserve original bytes, label and provenance. |
| A field conflicts with the selected edition | Return the documented error. Never retry under another edition. |
| A producer revision or fixture changes | Revalidate affected claims and their downstream tests. |
| Template support expands | Recompute aggregate status from individual rows, then recheck the release support list and independent editor matrix. |

The two-editor requirement belongs to SensorCore adoption. A decoder test
needs independently derived expectations for the relevant feature. An
electrical qualification requires an identified board, capture and independent
reader evidence for its own setup. Report those outcomes separately.
