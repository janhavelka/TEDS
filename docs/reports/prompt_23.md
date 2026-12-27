# Prompt 23 — Parse and validate Template Description Language on the host

| Field | Value |
| --- | --- |
| Stage | 23 |
| Status | COMPLETE |
| Revision | 0e509731ff5d4cdef2e3b5cd6ffac619d987cb67 |
| Outputs | `tdl-parser` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase d acceptance

On 2026-12-27 the [offline parser](../../scripts/tdl.py) passed local
acceptance for the [documented user subset](../tdl.md). The phase c
commit matches the requested title and six paths. The wrapper verified
main equal to origin/main at 07:30:44. Native receipt
`20261227-073011-native-61868` passed 8/8 on edits over `80aca1ad`,
including 35/35 CTest. Its saved inventory index matches `0e509731`.

Acceptance receipt `20261227-073046-acceptance-59348` records
`clean_source=true` on the full revision above. All nine checks passed.

- Git whitespace, Release configure and build, and 35/35 CTest
  including `teds_tdl`. The wrapper used CMake and CTest 4.0.1,
  Ninja 1.12.1, MinGW GCC 15.1.0, C++17 and the native
  [warning flags](../../.github/workflows/ci.yml). The offline Basic
  example reported 40 logical bytes and 84 free.
- CPython 3.12.10 passed `scripts/check_promptset.py --next`,
  `scripts/check_repository.py`, all 802 checks in
  `scripts/test_check_promptset.py` and `tests/test_repository.py`.

Separately, `python -B tests/test_host_runner.py` and all 21 tests in
`python -B tests/test_tdl.py -v` passed. Reproduced the [user worksheet](inputs/tdl-user-v1.md#reproduction),
[control worksheet](inputs/tdl-controls-v1.md#failures-and-reproduction)
and [example](../tdl.md). Both fixture digests, all 28 rejection anchors
and all seven bit counts matched. The example
printed `5 Loom 1` and `9 Reed 5`. The [stage 9](prompt_9.md) rules
still match their verified digest at `b7ec2e8e`.

~~~verified-portions
{
  "tdl-files": {"result": "PASS", "path": "tests/test_tdl.py", "sha256": "0979ff4d51030b957e7939d1c3689cdcba5f1d18c651b188bcc716ff39dc80eb"}
}
~~~

### Phase c checkpoint, 2026-12-27

Reviewed all 14 paths from `d5310af677a47726765597548468fdc3b917c38b`
through `80aca1ad72abbc43b39c595cc7e5bf3cbd01a55f`. The second commit
matches the requested title and 12 paths. The wrapper verified main equal to origin/main at
07:16:06. Native receipt `20261227-071531-native-56636` passed eight
checks on edits over `3dd6537e`. Its saved inventory index matches
`80aca1ad`. Release CTest passed 35/35 including `teds_tdl`.
That run predates the [review fixes](#phase-c-independent-review).
Clean acceptance of the repaired parser was pending at this checkpoint.

Rechecked [stage 9](prompt_9.md) against `b7ec2e8e` and repeated the
read-only [peer comparisons](../prompts/SOURCE_MAP.md). The paths and
differences listed [below](#inputs) still apply. No alternative or
template handoff is needed. PyMuPDF 1.27.2.2 confirmed the 2004 base
edition, Clause 7 pp. 22–55 and the A.5 cases and arrays cited in
[D085 and D088](../decisions.md). C.1–2 and D.1 remain informative.
The [source and rights limits](inputs/tdl-user-v1.md#source-and-limits)
still apply to both worksheets.

CPython 3.12.10 reproduced the [user](inputs/tdl-user-v1.md#reproduction)
and [controls](inputs/tdl-controls-v1.md#failures-and-reproduction)
recipes and the [guide example](../tdl.md). The following focused
checks passed on the working changes over `80aca1ad`.

- `python -B tests/test_tdl.py -v` passed 21 tests, including the
  six positive inputs and all 28 worksheet failures. The phase b
  sweeps again rejected 2,337 cuts and 20,547 byte mutations.
  All 96 selector and 521 power checks matched.
- Tested each maximum and one beyond it. Pad before the header to
  reach 1 MiB. Use 8,191 labels plus one enumeration for symbols,
  or 4,095 properties plus one template for declarations. For 65,536
  tokens use 13 framing tokens and 1,820 properties with inline
  units at 36 tokens each, adding three explicit access levels.
  A chain of 32 edges passed and 33 failed.
- For each of 39 reserved names in lower, upper and title case,
  rejected both declaration kinds at their name tokens and accepted
  the prefixed property. All 351 outcomes matched.
- Both Git whitespace checks, `python -B scripts/check_repository.py`
  and `python -B scripts/check_promptset.py --next` passed. The
  candidate remains 23. The wrapper owns the new native run, commit
  and synchronization.

### Phase b controls and units, 2026-12-27

Commit `3dd6537e` matches the first request's title and 12 paths.
The wrapper verified main equal to origin/main. Native receipt
`20261227-070245-native-55152` passed eight checks including 35/35
CTest on edits over `d5310af6`. The original 12 Python tests also
passed directly at `3dd6537e`. Clean acceptance remains outstanding.

The working diff over `3dd6537e` extends the [parser](../../scripts/tdl.py)
to schema 2. See [D088](../decisions.md) and the [clause matrix](../tdl.md#checked-subset-and-exclusions).
It preserves omitted access, nested arrays, sparse selections and
explicit empty cases. Named units resolve within a template. Inline
and named tuples retain exact powers and rational coefficients.
The [caller](../../tests/test_tdl.py) checks both worksheets in the
existing native-only test. No portable source, dependency or
manifest change. The compiler gap and [local audit](prompt_67.md)
remain open.

- The stage 9 inputs and comparison results below remain unchanged.
  Verified the base edition, imprint, Clause 7 pp. 22–55 and informative
  C.1–2 and D.1 with PyMuPDF 1.27.2.2. Rechecked A.5 for zero, empty and
  nested cases. Extended the [ledger](../prompts/PROGRESS.md#external-inputs)
  only for the original MIT [controls worksheet](inputs/tdl-controls-v1.md).
  No kit material or disputed field was used.
- Before extending the parser, reproduced the worksheet by byte
  frequency and independent low-bit splits. The five paths took
  6, 12, 7, 29 and 32 bits including ID. Reran both worksheet recipes
  and the guide example on the working diff.
- Python 3.12.10 passed `python -B tests/test_tdl.py -v` (20 tests).
  All six positive inputs and 28 worksheet rejections matched.
  Checked both nesting ceilings together and one beyond each, aggregate
  counts, exact decimals, template and import scope. The byte sweep
  described below rejected 20,547 mutations across the six inputs.
  All 2,337 strict prefixes failed, including the 524 cuts of the empty
  variant checked separately.
- With recomputed keys, tried Route widths 1–32 with second codes
  1, maximum and maximum plus one. All 96 outcomes matched. Swept
  Dye's time power in quarter steps from −65 through 65. All 521
  outcomes matched the half-step and range checks. Python 3.9 syntax
  parsing passed on the current interpreter.

### Phase b initial subset, 2026-12-27

The first focused checks covered the working changes over
`d5310af677a47726765597548468fdc3b917c38b`.
The earlier wrapper run of 34 tests over `af68baee`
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

### Phase d verification

Reread [prompt 23](../prompts/23_tdl-parser.md) and checked the committed
repair against the parallel reviews and fresh retest below. PyMuPDF
1.27.2.2 confirmed the IEEE 1451.4-2004 cover and imprint, Clause 7
pp. 22–55 including 7.3.1 and Table 16, and the A.5 nesting and empty
cases cited by D085 and D088. C.1–2 and D.1 remain informative.

All 1,152 checks across every capitalization of Abstract and Default
passed for type, array and prefixed property names. Repeated the phase c
sweeps on the accepted revision. All 2,337 cuts and 20,547 byte mutations
raised bounded diagnostics. All 96 selector and 521 power checks matched.
Closure changes only this report, its index and the progress ledger.

### Phase c independent review

Two independent read-only reviews ran in parallel on `d5310af6..80aca1ad`.
Both reproduced the worksheets, guide example and 20 original tests.

- The source reviewer checked controls, units and access against the
  base edition. Reproduced the reported spacing ambiguity for
  Physical_Unit, SelectCase and Case. The [guide](../tdl.md) now
  explains that a quote delimits its argument. A regression checks
  adjacent and tab-separated arguments against the original tree.
- The caller reviewer checked immutability, failed imports, limits,
  diagnostics, CMake and packaging. All 7,040 ordering and budget
  checks across 1,024 five-vertex graphs passed. No caller defect
  was found. The parser stays in the source checkout.

The integrated review found that both enumeration and array names
could shadow Abstract and Default. Reproduced all four failures with
valid file sums. Reserved both names under the existing project rule
(7.3.1 p. 27, 7.4.9.2 Table 16 p. 48 and informative C.1 p. 287).
The [tests](../../tests/test_tdl.py) check the construct and exact
coordinates. Keeping each exception check inside its subtest also
prevents a secondary missing-exception error on unexpected success.

A fresh independent review of the working repair passed 21 tests,
1,194 name probes, 64 spacing combinations and 64 diagnostic checks.
Whole-name comparison preserves `%MDEF_Default`. In `%MDEF_7` the
suffix after `%MDEF` starts with an underscore (7.1.6 and 7.4.10.1).
Reread [prompt 23](../prompts/23_tdl-parser.md) against the integrated
changes. [Stage 67](prompt_67.md) remains open for this subject.

### Phase b control and unit reviews

Two independent read-only reviewers checked the original control
and unit inputs in parallel before implementation. The unit review
confirmed the two scopes, exponent order, coefficients and error
anchors. The control review found the initial empty-case rejection
contradicted A.5 pp. 176, 180 and 182. Reproduced that finding and
changed the example to an accepted six-bit path. A fresh reviewer
confirmed the revised worksheet, all 16 failure anchors, the empty
array policy and all five extents independently of the parser.

Two further read-only reviews ran in parallel on the implementation.
Reproduced both findings on the working diff. Inserting a limit before
the old import arguments allowed a previously forbidden import. Moved
the selection limit to the end and added positional regressions.
Two unit declarations differing only in case could publish conflicting
scales. Reject that ambiguity and keep exact quoted references.
The full focused suite passed again. A fresh independent retest passed
32 positional checks, four graph boundaries, 100 nesting combinations
and 256 alias and scope cases. Reread [prompt 23](../prompts/23_tdl-parser.md)
against the integrated diff. Both Git whitespace checks and
`python -B scripts/check_repository.py` passed. The candidate from
`python -B scripts/check_promptset.py --next` remains 23. The wrapper
owns the new native checks, commit and sync.

### Phase b initial subset review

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

The next local [stage 67 review](prompt_67.md) must include this parser.
The [stage 24 compiler](../prompts/24_tdl-compiler.md) can consume
[schema 2](../tdl.md#contract) after whole-graph validation. Its
`mixed-vectors` gate still needs independent branch expectations.
Verify the permitted definitions and output rights separately for that stage.

Only the documented user subset has evidence. Other scalar types,
alignment, display formats, executable control functions and third-party
definitions have no support claim. Before extending the subset, follow
the [input procedure](../prompts/EVIDENCE.md#preparing-missing-inputs).

Before any kit use obtain the specific revision and terms, register
its digest and resolve disputed fields. The owner deferred remote CI
until the promptset ends. No hardware, editor exchange, conformance
or release claim.
