# Reading and maintaining the evidence register

The [register](../../data/evidence.json) records what each test can establish
and where evidence stops. For example, look up `bit-limited-prefix` in
[coverage](../../data/coverage.json). Its register row names the 2004
reader, the worked example, the stop at bit 74 and the failure at bit 73.
The high six bits are artificial. Neither full-page reading of the source
example has a valid checksum. The body of template 25 has its own gap.

## Schema 1

Use the tuple `(edition, role, direction, feature, branch)` as the key.
Row order has no meaning. Each claim names a source, locator, interpretation,
applicability and verification state. Follow `source` and `supporting` into
`references`, then follow each dependency, including excluded obligations.
The [source catalogue](../references/sources.json) identifies the external
document. `missing/` keys identify unresolved inputs with no catalogue ID.
`project` covers edition-independent operations. A companion uses its
publication name and null coverage. It has no dispatch tag.

- `gap` keeps the missing definition, test or qualification visible.
  `excluded` records a reason outside this parser's scope. Both have a
  null vector. A locator marked unresolved needs the applicable text.
- `regression` identifies an existing test expectation. `build` identifies
  a consumer or archive check. Use the actual run at the named revision
  for a pass or fail. A new register digest cannot establish a test result.
- `member` must match a verified producer handoff including the branch,
  direction, revision, fixture and file digest. Pair the directions as in
  [template evidence](../prompts/HANDOFFS.md#template-evidence).
  A verified member cannot promote the entire edition.

For `template-N` follow N to the [2004 inventory](../../data/templates-1451-4-2004.json)
for review focus, kind and sizing. An unresolved row reserves no layout.
Review the A.5 listing, all cases, access levels, exceptional values,
array limits and conflicting summaries before recording member evidence.
Keep later registrations separate. For `record-N`, N is the 2024 access
code or range. `record-envelope` describes shared framing. Follow every
`topics` entry to the [2024 review notes](../../data/records-1451-0-2024.json).
For example, code 10 links commands and text, and 2, 4, 6, 11 and 14 also
link text. This association indexes review work. It does not settle a
disputed text attribute, grant permission to execute a command or promote
a topic. Only framing carries the existing owner review (S041 and S048).
For a new topic review, link its report in the topic's `evidence` field.
Use a four-cell table row outside code fences and comments. Begin with
the exact edition, source and topic, then give a nonempty finding and
close the row with a pipe. For example, the first three cells for module
metadata are `| Ieee1451_0_2024 | IEEE1451-0 | meta |`.

## Rights and independent expectations

The [input ledger](../prompts/PROGRESS.md#external-inputs) separates exact
access, use, redistribution and fixture availability. Unknown permission in
the register leaves all unconfirmed uses open. The owner's [fact audit](../audit-2026-12-16-standards.md)
provides locators. It grants no operator access to licensed text.
The [project license](../../LICENSE) covers original notes and tests only.

| Input | Permitted evidence and limits |
| --- | --- |
| Public synthetic case | Use original data with no production identity. Record who calculated the answer, input bytes or construction, meaningful bits, expected fields or failure, negative case, code and test revision. Use independent arithmetic or literals. |
| Informative tutorial or worked prefix | Cite its source and limit the comparison to the stated fields. The 74-bit diagnostic cites the MMF digest from the [clause map](../ieee1451-4.md). MIT applies to the project's test, never to the publication. |
| Authorized text or TDL | Confirm exact edition, revision, inspection and use rights first. Keep text and restricted definitions local. Check redistribution of each descriptor, fixture and derived result separately. |
| Editor export | Require a permitted original export, named independent producer, tool version, branch, direction, extent, expected bytes, field tolerances and reproducible exchange. Two independent editors per adopted template remain outstanding. |
| Measured capture | Require owner authorization, identified setup, firmware, reader, conditions and retained raw observations. Limit conclusions to that configuration. |
| Self-roundtrip | Useful for regression only. It supplies no independent expected answer. |

No editor export, authorized text or bench capture is admitted by this
snapshot. Keep private inputs outside the checkout, packages and public
CI. Use an authorized digest reference in the [passing result format](index.md#passing-results)
when permitted. Otherwise retain the gap. A fixture path in the register
points only at reviewed public material.

## Changing a claim

Run `python scripts/check_repository.py` and `python tests/test_repository.py`.
Check each inventory path and the [access code and text routes](../ieee1451-0.md#access-codes-and-required-teds)
before updating the validator's `RECORD_TOPICS`. All branches for a code
together must cover its review topics. Only the three consumer and
distribution checks use `build`. A regression needs implementation files.
Before refreshing a digest, check the [native fixture provenance](../../tests/README.md)
and [register mapping](../format-baseline.md). The validator requires the
IEEE interface tutorial for the synthetic Basic layout, the DS2430A
reference for the synthetic register case and MMF AN11E for the worked
prefix. Keep these sources with their respective branches. Review a
replacement against the test and update `FIXTURE_SOURCES` with it.
The [validator](../../scripts/check_evidence.py) checks identities and
computes `review_sha256` for each claim from its fields except that digest,
the reachable reference graph and source and publication rows, coverage
entry, linked inventory and handoff rows, file digests and sorted sibling
keys for that feature. It uses compact JSON with sorted object keys and
ASCII escapes. File hashes include the regression's listed implementation
units and its test file. They cover exact bytes, with Git line endings
normalized to LF for `tests/consumers.cmake`.

On a change inspect the affected keys and their dependencies, repeat the
source review and tests and update the producer revision where needed.
Use `review_digests(root, docs, handoffs)` with the same parsed documents
and validated handoffs as the repository checker. It yields the five-part
key and current digest for comparison. Replace only reviewed pins. Refresh
affected reports in dependency order. A digest detects drift. Reviewers
must still check correctness, authority, independence and completeness.

## Publisher check on 21 December 2026

Compared the 15 [publication rows](../../data/standards.json) against the
publisher links in the [format](../teds-standards-catalog.md#published-format-and-interface-baselines)
and companion tables. IEEE History, the printed dates in the owner audit
and ISO events are separate observations.

| Catalogue | Observed metadata |
| --- | --- |
| [1451.4](https://standards.ieee.org/ieee/1451.4/2168/) | IEEE History gives 2004-12-06 and inactive-reserved. S062 records 2004-12-14 in print. |
| [1451.0-2007](https://standards.ieee.org/ieee/1451.0/3441/) and [2024](https://standards.ieee.org/ieee/1451.0/11001/) | 2007-09-21, inactive-reserved and superseded. 2024-06-26, active. Keep four and five identifier octets separate. |
| [1451.2](https://standards.ieee.org/ieee/1451.2/2165/), [1451.3](https://standards.ieee.org/ieee/1451.3/2167/), [1451.5](https://standards.ieee.org/ieee/1451.5/3299/) and [1451.7](https://standards.ieee.org/ieee/1451.7/4582/) | Published 1998-09-25, 2004-03-31, 2007-10-05 and 2010-06-26 respectively. Parts 2 and 5 are inactive-reserved, 3 withdrawn and 7 superseded. |
| [21450](https://www.iso.org/standard/54356.html), [21451-1](https://www.iso.org/standard/54357.html), [21451-2](https://www.iso.org/standard/54367.html) and [21451-4](https://www.iso.org/standard/54368.html) | ISO 60.60 on 2010-05-20. Confirmation on 2022-12-15 for 21450 and part 4, 2025-11-11 for parts 1 and 2. Compare the separate IEEE dates in the catalogue. |
| [21451-7](https://www.iso.org/standard/55511.html) | ISO published 2011-12-15, confirmed 2022-12-15. [IEEE](https://standards.ieee.org/ieee/21451-7/5236/) lists 2012-02-10 and inactive-reserved. Keep the redraft separate. |
| [1451.1](https://standards.ieee.org/ieee/1451.1/2164/), [1451.1.6](https://standards.ieee.org/ieee/1451.1.6/11619/) and [21451-001](https://standards.ieee.org/ieee/21451-001/7007/) | 2000-04-18 inactive-reserved, 2026-02-06 active and 2017-12-20 active. The MQTT date and status came from the indexed IEEE listing. Direct retrieval failed. |

Checked the accessible catalogue results for edition-specific correction
notices following the [IEEE errata guidance](https://standards.ieee.org/ipr/disclaimers/).
No specific correction was established from the returned listings. This
leaves amendments, corrigenda, errata and approved replacement references
unresolved. Recheck Additional Resources and IEEE Xplore or obtain publisher
confirmation, including the MQTT entry. Check ISO amendments for each
adoption. Compare each applicable revision and recursively repeat for its
cited editions. Preserve distinct UCS dates for the mixed-mode editions,
the SI supplement and the draft versus published GML references. The
[2004 conflicts](../ieee1451-4.md#open-points-in-the-normative-text)
and [common-function examples](../ieee1451-0.md#worked-examples) remain
interpretation issues pending that review.
