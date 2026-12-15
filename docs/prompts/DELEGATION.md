# Implementation and independent review

The lead owns shared contracts, integrated changes, Git, progress and reporting.
Contributors may implement disjoint files against frozen interfaces. Keep
reviewers read-only and independent of the changes they assess. Give each
reviewer the original prompt, stage IDs, exact revision and any uncommitted
diff, relevant references, owned question, acceptance checks and exclusions.
Use separate build directories for concurrent tests.

## Audit stages

Start at least two independent reviewers in parallel. Each reads the original
prompts in scope and inspects the actual artifacts before comparing findings.

1. **Source and requirements review.** Reconstruct expected behavior from
   primary sources and derive a test expectation independently of production code.
   Check bit boundaries, selectors, units, reserved codes and permission to
   use definitions against the exact edition and applicable corrections.
2. **Implementation and consumer review.** Challenge the public API, error
   paths, negative tests, build and package boundaries from a caller's perspective.
   Check preservation of unknown content, input bounds, source replacement,
   optional storage and the separation of raw data from validated fields.

For a planning audit, apply these questions to the proposed behavior, test
coverage, handoffs and execution paths. Do not start implementation stages
to obtain evidence for a plan review.

## Reconcile and verify

- Reproduce each finding using the original evidence, diff or a focused test.
  Resolve disagreements explicitly. Fix confirmed issues at their source,
  add regression checks where applicable and repeat affected verification.
- Reread the complete prompt and integrated changes after fixes. Obtain a fresh
  independent check of material changes to previously reviewed behavior.
- Record reviewer scopes, revisions, findings, dispositions, fixes, retests and
  remaining limitations in the [stage report](../reports/index.md). Identify
  any invalidated consumer evidence and reopen it under [COMMON](COMMON.md).

If concurrent independent review is unavailable, perform separate self-review
passes and record the limitation. Keep the required audit open until independent
review is available. Continue unrelated work. A reviewer cannot substitute for
a primary source, a named external reader, an actual target build or a measurement.
