# Prompt 23 — Parse and validate Template Description Language on the host

| Field | Value |
| --- | --- |
| Stage | 23 |
| Status | PARTIAL |
| Revision | d5310af677a47726765597548468fdc3b917c38b |
| Outputs | `tdl-parser` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-27

The revision above is the synchronized base. The following focused
checks cover the working changes over it. Full stage acceptance remains
outstanding. The earlier wrapper run of 34 tests over `af68baee`
predates the parser.

[Host parser](../../scripts/tdl.py) schema 1 validates the
[original MIT user worksheet](inputs/tdl-user-v1.md) for IEEE
1451.4-2004. See the [API, limits and clause matrix](../tdl.md)
and [D087](../decisions.md). The caller supplies the graph of
reviewed byte strings. Each dependency is parsed once. The longest
path includes shared tails. Only a complete graph returns a result.
The [CTest registration](../../CMakeLists.txt) runs the
[Python caller](../../tests/test_tdl.py) with native tests. The
parser stays outside the core and both D055 package lists.

~~~verified-portions
{
  "tdl-files": {"result": "PASS", "path": "tests/test_tdl.py", "sha256": "93528736bdf567468f52920400edc19165edca8a9dc84461a14a080654ef67e9"}
}
~~~

### Inputs

- [Stage 9](prompt_9.md) supplies the [logical rules](mixed-mode-evidence.md).
  Its prompt, rules and inspector test match `b7ec2e8e`. The report now
  records closure. The clause map and registers gained later scalar,
  framing and template evidence. No alternative or template handoff
  applies. The [coverage entry](../../data/coverage.json) remains
  partial and the compiler language gap stays open.
- PyMuPDF 1.27.2.2 verified the base edition, 14 December 2004 imprint,
  Clause 7 pp. 22–55 and informative C.1–2 and D.1. The
  [ledger](../prompts/PROGRESS.md#external-inputs) permits internal
  review only of the standard. Rechecked the [IEEE listing](https://standards.ieee.org/ieee/1451.4/2168/)
  and [registration guidance](https://standards.ieee.org/faqs/regauth/).
  No applicable published corrections or kit reuse rights were established.
  Retained the [acquisition findings](inputs/tdl-user-v1.md#source-and-limits)
  and TEDS-S026 exclusion. No kit bytes or disputed Template 28 fields
  informed the implementation.
- Compared all 16 [snapshot paths](../prompts/SOURCE_MAP.md) and four
  licences by read-only Git against local upstream refs. AT21CS11
  `2cdf531c` and TMP1x2 `9cd8afe8` match. All four TMP11x paths at
  `892a93e6` and three OneWireEEPROM documents at `8de5e9d5` differ.
  Also checked the consumer contracts at `9c7181de` and `5152e445`.
  Only commit objects supplied comparison data. No peer supplies TDL.

### Focused checks

- Python 3.12.10 ran the [worksheet recipe](inputs/tdl-user-v1.md#reproduction)
  before implementation. The digest, 15 lengths and sums and 12 anchors
  matched. Splitting the little-endian examples at 4,5 and 4,3,2,2,2
  bits recovered (5,18) and (9,3,1,3,2). These are independent width
  checks only.
- `python -B tests/test_tdl.py -v` passed 12 tests. Compared the two
  trees alone and together, the 12 error locations and reasons, all 803
  strict prefixes and extra content. Rejected invalid widths, literals,
  assignments, symbols, formats and units. Exercised aggregate budgets,
  cycles, missing and repeated imports, shared path depth, cross-file
  ID and width conflicts and a late bad checksum with no returned tree.
- The [example](../tdl.md) printed `5 Loom 1` and `9 Reed 5`. As a
  separate robustness check, replace each byte in each accepted file
  with 0, 10, 13, 34, 37, 44, 61, 127 and 255 in turn. Skip identical
  bytes and retain the original key. All 7,057 mutations raised a
  bounded parser diagnostic. This sweep includes checksum failures.

## Review

Two independent read-only reviews ran in parallel on the working
implementation. The source review independently confirmed both trees,
the pair, all sums and rejection anchors. Reproduced its control-name
collisions and refused eight more names for types and arrays under the
project subset policy (7.2.7–8, 7.3.3, 7.4.7, 7.4.9 and informative C.1).

The caller review confirmed a collision between an array and a property
after removing the property prefix. Compare the published names without
case in both declaration orders. A closed title with an invalid octet
after 125 letters now identifies column 149 and the octet. The original
unterminated title still points to its opening quote. A fresh review
confirmed these fixes and found that the prefix had also been stripped
from type and array declarations during validation. Reproduced both
cases and restricted stripping to properties. Added regressions and
repeated the focused suite. A final independent identifier review
passed 222 reserved-name probes, six ordered cross-kind collisions
and four prefix cases with the expected reasons and coordinates.

Reread [prompt 23](../prompts/23_tdl-parser.md) against the full diff.
`python -B scripts/check_repository.py`, both Git whitespace checks and
`python -B scripts/check_promptset.py --next` passed. The candidate
remains 23. Native registration and a checked commit await the wrapper.

[Stage 67](prompt_67.md) excluded this new subject. Reopened that
review under [COMMON](../prompts/COMMON.md) and retained its previous
33 subjects and 50 handoffs at the historical revision.

## Next action

Continue phase b. Before extending the subset, use the
[input procedure](../prompts/EVIDENCE.md#preparing-missing-inputs)
to freeze and independently reproduce original selection and unit
examples, including conflicting units, invalid references, nesting,
omitted access and control failures. Check 7.3.3–4, 7.4.4 and 7.4.7
against the base edition and any applicable corrections. Extend the
ledger for the exact reviewed branches and rerun the parser tests.
The current reader rejects nonempty units and SelectCase. No wider
grammar or stage 24 handoff has passed.

Before any kit use obtain the specific revision and terms, register
its digest and resolve disputed fields. Keep independent stage review
and clean acceptance open. Remote CI is deferred by owner to promptset
end. No hardware, editor exchange, conformance or release claim.
