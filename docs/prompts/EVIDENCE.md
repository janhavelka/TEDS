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
verified claim under any tag but `Ieee1451_4_2004`, a closed `REQUIRED_GAPS` row and a
confirmed permission or correction. When a delivery or a confirmed input needs more,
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
