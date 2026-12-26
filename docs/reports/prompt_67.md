# Prompt 67 — Review the tested subset and outstanding evidence

| Field | Value |
| --- | --- |
| Stage | 67 |
| Status | COMPLETE |
| Revision | 490abad3b6098306fffa23f4aaf9e0bc2b22b4c4 |
| Outputs | `tested-subset-review` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Local acceptance, phase d, 2026-12-26

**The tested subset passed on `490abad3`.** The reader preserves the
original capture and reports raw IEEE 1451.4-2004 fields through the
first standard template ID. The [claim boundaries](#claim-boundaries)
apply with two additions since the earlier audit. Stage 9 reviewed the
[grammar](mixed-mode-evidence.md) and stage 57 measured
[standalone firmware links](embedded-resources.md). No template body,
physical interface or product is qualified. Remote CI remains deferred.

The wrapper verified main equal to origin/main. The parent, title and
three paths agree with the phase c handoff and request `20261226-105204`.
Documentation receipt `20261226-105810-docs-7132` passed 7/7 over
`2bc3e78b`. Clean acceptance `20261226-110133-acceptance-100000` passed
9/9 on `490abad3`. These results precede the closure edits.

- Release CTest passed 14/14. The offline example reported model 9029,
  serial 11259375, Chr5 code 18 and 84 free bytes. Git whitespace,
  prompt and repository validation, 795 prompt checks, package inventory
  negatives and repository regressions passed.
- Repeated all four [focused checks](#focused-retest) and the
  [page sweep](#expanded-local-audit-phase-c-2026-12-26) in
  `audit67-d-110133` with the same tools. All 50 host archive files
  and 14 map selections matched phase c. This host archive has SHA-256
  `56d985b93487b581e693488010985d055a6b1b330df362e9a9825cb6ea9ec1d1`.
  Hard-link checks passed. MinGW could not exercise symbolic links.
- The grammar replay, both math modes, version check, host runner and
  Doxygen passed. Rechecked the two retained ESP-IDF packages, eight
  links and both S2 repeats, Arduino S3 symbols and the native client
  at the [stage 57 inputs](prompt_57.md). No new SDK or bench run.
- Rechecked [source access and pins](#scope-and-source-checks).
  The local OneWireEEPROM upstream at `c4678cdd` adds transport failure
  positions and timing checks since `93f1d90d`. The sibling's local
  HEAD differed from its upstream, with identical production files.
  Neither supplies reviewed chip access. The other peer comparisons
  still match phase b. No driver or product dependency changed.
- Recomputed the scope from committed files after the checks. Verified
  21 report digests, their tested revisions and clean receipts, 28
  passing results and all four checks below. Both file portions of
  [35](prompt_35.md) count. The other 55 subjects have no reports.
  No template handoff or alternative prerequisite applies.

~~~audit-scope
{
  "subjects": {
    "1": {"revision": "43c9ecb4aae3a82c8ff156cfe1fffc19ea99149c", "sha256": "3acf95ed448733dceb43e348f4ff0ca2088d76233e1e9452583a420f10a916bc"},
    "2": {"revision": "faa5b0433e747bd1b918038ccecd66e8b688bc6e", "sha256": "d323fcadc11283236ec612590dd6203dc2ac8a5ebae31aac5c78300fe884bd33"},
    "3": {"revision": "03248c50503e7fdcc37ec21ff9fd3a7130ae5a90", "sha256": "2967680c2103021f4b77aa5612b25376e20d50692ed0ba95e219be8115661544"},
    "4": {"revision": "ca4226398ea55d58f9e62c7fd49552a1b41b08a0", "sha256": "62654161a6f6af8d3dbd4bfc1179f2b775db3e6a8a1738628cc2caee3b6a3eee"},
    "5": {"revision": "9bbbb8b5a89c194839db5f7c5e790b5371d7e74f", "sha256": "84c539973bd306362a1b5e74401f3f35ff3c17fedf81603dc14b2b241acbf2a4"},
    "6": {"revision": "ce504f3c2614547c4c56709e74949be760b5f055", "sha256": "ed3776adc80d6f346eddfd027566be8fb1f05ce1df94d2edae27968a7e2aa300"},
    "7": {"revision": "1aaf6465743465ef625c8bed8f3bd88098bad867", "sha256": "a8dbd9280e6a4fa71d1fc38a104fb241406e3b6a552578e633271afabf3b5731"},
    "8": {"revision": "25cdde3577223568bddbb1369bcfe7d421814306", "sha256": "fbec9f6d8f78f23baa3a1df4748da54e3dcd2af87864fc1ce5c6a550b1afa5b0"},
    "11": {"revision": "3e16eecf38ced5568fe38dcab712eaf8e301596c", "sha256": "634d75fae1e7b5aedb270ad25a85d589a01bf985d078902d15d6a795dda5aba0"},
    "12": {"revision": "5ff91d9e6cffa29f19b19f741927468f212c1d4e", "sha256": "6048c2c05fd87289b6329029e2c5fe9dff319adcee6b1a3af184b0ee9be9f130"},
    "13": {"revision": "a289d809552f5a7c82b806ece52d6a90da6d841c", "sha256": "bc4a1774dab259880122bbf149de48c6d17876e43f4406fad45929b0c15231dc"},
    "9": {"revision": "b7ec2e8e35f50af5ba331e073cb5b722f4f0e6cf", "sha256": "5569b6e55a0aa1f10c55e4e0884f025d9d97a8265342caa44ec81b66a3b9dc63"},
    "35": {"revision": "1ba5b793d2022ba90760295c84c6a55369ca2f2d", "sha256": "e7789698e7548d21574701e854301e8bcc8bd817cb2d8be766efb648487fd29d"},
    "39": {"revision": "d2dc4c1d03f92b7d894a1d5b2f7c5d8fed86e972", "sha256": "0a5683b94183b3382d41112242d2710e8526e87fd4da5c4ba54b44263aa63c74"},
    "43": {"revision": "7603b20da165f0a40ee17f3271726a1514db81c6", "sha256": "216741e234f8c1b55cc8414a0f2e1d465b7ed144c4962082b8e8879a04ee0b24"},
    "44": {"revision": "834d1554de5f81d8674433c4ce06957cfd087ac0", "sha256": "293332a4b60f0a0782a7fda04a93583a1d623dcf18fd84c30926181774c71101"},
    "54": {"revision": "b39628a6870fa996b576ea50ea86b68f84476ad3", "sha256": "d578d35ae43dd474a25859fa17018cc0583c417c703604050647999d8368eec0"},
    "55": {"revision": "06515c7982a19e913a119ab12218edc0d99bffb8", "sha256": "a14ecbe5d36c65e22970fd2c155dc90960305754bc33f559f91c3f7ecf088059"},
    "56": {"revision": "b286b7b8e6a58cb14f62384a13e4da4089e02a75", "sha256": "44f46ed4a821baa3bfe66bef1ecccdba26d9405a8f2aa8a44feea2537c8b5578"},
    "57": {"revision": "217d92293087380a9bca42382d512fe2739b0cd0", "sha256": "7386615c3bdc9c3da29487cff3fed87f53933fe9feb9bf172350d7de8754fd70"},
    "60": {"revision": "f95408aa67227c0acd143eba0afba801e37e09d9", "sha256": "96f19ec76b0cfc4890e59368f3392efb9ec6685711c561d9c5cc2132caacfe01"}
  },
  "checks": {
    "storage-verdict": {"result": "PASS", "path": "tests/test_storage_routes.cpp", "sha256": "174087a38e2738cd6c7f374ac5485d2fc3e6aa96ec506491d7a8073138957250"},
    "edition-verdict": {"result": "PASS", "path": "tests/test_projection.cpp", "sha256": "4725501d0f90df9a421e7a98258e9e4cca7c12924557daefac0ccc69870eae62"},
    "packaging": {"result": "PASS", "path": "tests/test_distribution.py", "sha256": "163efaf20609850e1e482856df05d5d07f0b92c2b6637707249b251435653249"},
    "consumer-handoff": {"result": "PASS", "path": "tests/test_port.cpp", "sha256": "ca55f598a7a1ee4d91e48e4bab620198230062e0d8ec234f96186698bc5dfc07"}
  },
  "exclusions": [10, 74, 75, 76, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 36, 73, 37, 38, 40, 68, 72, 41, 42, 69, 70, 45, 77, 46, 47, 48, 49, 50, 51, 52, 53, 71, 58, 59, 61, 62, 63, 64, 65, 66],
  "gaps": [
    "Stage 35 covers raw dumps and logical images only. Named containers lack a permitted specification and independent sample.",
    "No verified template branch, semantic binding, full edition codec, TDL compiler, calibration or whole-record editor. Independent vectors and permitted definitions remain outstanding.",
    "No reviewed chip driver, device lock and pairing evidence, multi-node assembly, maintenance or recovery. Draft and ISO paths remain unverified.",
    "Stage 57 supplies local standalone links only. No product adoption, target execution, independent editor exchange or physical campaign. No candidate distribution or integrated CI verdict."
  ]
}
~~~

### Expanded local audit, phase c, 2026-12-26

The four [focused checks](#focused-retest) passed on `2bc3e78b`.
The 2004 reader reports the raw prefix and preserves the original
capture. Full template decoding, independent exchange and physical
operation remain unverified. Phase c covered focused checks only.

The wrapper synchronized main and origin/main at this revision.
The title and five paths match request `20261226-103703`.
Native receipt `20261226-104647-native-97656` passed 8/8, including
Release CTest 14/14, on the phase b edits over `2cde782d`.

- Rebuilt the proposed scope and checked it against committed files.
  All 21 report digests, 28 passing results including both portions of
  35, four review checks and 55 exclusions match phase b. No template
  handoff applies. Rechecked the [source comparisons](#scope-and-source-checks)
  and access to all 11 base editions. Corrections remain unverified.
- Repeated the [host recipe](#focused-checks-and-consumer-substitutions)
  with the phase b tools in `audit67-c-105204`. The 50-member host
  archive passed with SHA-256
  `0461c66b6e487029916ad123f4d18be8f3692f8ef4b10ea91843e22e897c9216`.
  All 14 link maps matched. Storage faults, damaged exports, edition
  refusals, port comparisons and the 98 grammar calls passed. MinGW
  reported symbolic links unavailable. Hard-link checks passed.
- Used the [firmware page](../../examples/README.md#offline-inspector)
  with every `--bits` limit from 0 through 249. At limits 74–248
  the reader retained ID 37 and reported exactly `limit - 74` opaque bits.
  Limit 249 exceeded capacity and returned exit 2 at mapping with no
  field coordinates. At 74 bits, flipping each of the 256 page bits
  separately gave exit 5 and no raw fields. Changing bytes 0 and 9
  from `04` and `94` to `00` and `98` kept the sum and changed the
  observed ID to 38. A matching checksum cannot authenticate the data.
- Repeated the numeric sweeps below with zero mismatches. The version
  check, host runner regression and Doxygen passed. Recomputed sizes
  and frame bounds for eight retained ESP-IDF links and both S2 repeats,
  checked the Arduino S3 symbols and ran the retained PlatformIO native
  client. These measurements cover only the [stage 57 inputs](prompt_57.md).

### Expanded local audit, phase b, 2026-12-26

**Local verdict.** The tested reader preserves the capture and reports
raw IEEE 1451.4-2004 fields through the first standard ID. The new
[grammar review](prompt_9.md) explains what would follow that ID.
The [firmware builds](prompt_57.md) show which objects and buffers the
standalone clients use. Neither adds a body decoder, authenticated
identity, calibration admission or evidence of physical operation.

The wrapper verified main equal to origin/main at `2cde782d`. The title
and three paths match request `20261226-101734`. Documentation receipt
`20261226-102547-docs-85008` passed 7/7 on closure edits over `217d9229`.
Clean acceptance `20261226-101734-acceptance-106980` passed 9/9 at `217d9229`,
including Release CTest 14/14 and 795 prompt checks. Neither receipt
covers this phase. The focused checks below used the inspected base
with the [example](../../examples/README.md#offline-inspector) and
[changelog](../../CHANGELOG.md) edits. No executable source changed.

#### Scope and source checks

Rebuilt the scope from the 76 subjects in [sequence order](../prompts/SEQUENCE.json).
The [19 earlier subjects](#reviewed-inputs) retain their reports.
The additions are 9 at `b7ec2e8e` and 57 at `217d9229`. All 21 tested commits are
ancestors with passing clean acceptance receipts. Verified the 28 current
result hashes and earlier audit references, including **both** `logical-image`
and `raw-dump` of blocked [35](prompt_35.md). Compared result files with
their tested commits. Later changes cover repository negatives, allocation
profiles, the shared reader fake and scalar regressions. The four required
producers are 44, 55, 56 and 60. No alternative or template row applies.
The other 55 subjects have no reports, including all of 68–77. Validated
the reconstructed subjects, exclusions, gaps and four checks with
`check_promptset.check_audit` outside the report pending acceptance.

- Reconciled all 28 requirements with the [claim matrix](#claim-boundaries)
  and the updates here. Checked 15 publications, 11 edition tags, 20
  common-function topics and 41 coverage entries. The [stage 55 matrix](prompt_55.md#edition-and-profile-exclusions)
  still describes the missing codecs in both directions. Its statement
  about unknown access is historical. Reopened the 11 base publications in the
  [input ledger](../prompts/PROGRESS.md#external-inputs) for internal
  review. No redistribution or additional fixture rights established.
- Checked IEEE 1451.4-2004 with PyMuPDF 1.27.2.2. The printed publication
  date is 14 December 2004. [IEEE History](https://standards.ieee.org/ieee/1451.4/2168/)
  lists 6 December, as [previously recorded](../teds-standards-catalog.md#published-format-and-interface-baselines).
  Applicable corrections and superseding references remain unverified.
  Rechecked 5.1.1–2, 6.2.2, 6.3.1, 6.5, 7.2.4 and Tables 2–4, 6 and 9.
  Basic model, version number and serial maxima remain ordinary. The
  prefix preserves raw Chr5 and stops at the [documented boundaries](mixed-mode-evidence.md).
  No semantic writer, access enforcement, service or tier follows.
- Replayed the [stage 9 recipe](mixed-mode-evidence.md#independent-offset-check)
  against the unpacked inspector. All 98 calls passed. A.2 and Table A.4
  (pp. 127 and 138) give 173 bits with a 104-bit template including ID 27.
  The closing positions 170 and 172 are arithmetic checks. The reader
  stopped at 74 with 99 bits uninspected. All five `1451-4-2004-full`
  claims remain gaps. Rechecked 19 planned ranges and 16 sensor budgets.
- Compared all 16 [peer paths](../prompts/SOURCE_MAP.md) and four MIT
  notices at the pins. AT21CS11 and TMP1x2 still match their local
  upstream files. All four TMP11x files differ at `7dc47471` and all
  three OneWireEEPROM documents at `93f1d90d`. The transport addition
  supplies no tested chip provider. Rechecked the [product handoffs](../consumer-integration.md#port-snapshot-readiness)
  against the stage 60 comparison snapshots. No adoption result.

#### Focused retest

Windows, Python 3.12.10 and MinGW GCC 15.1.0. Repeated the
[host recipe](#focused-checks-and-consumer-substitutions) in a fresh
`audit67-b-103703` directory. All four checks passed.

| Required check | Reproduction and observation |
| --- | --- |
| storage-verdict | [Route replay](../../tests/test_storage_routes.cpp), region faults and raw file tests passed for both simulated geometries and both file portions. A bad last page prevented logical output. The original remained exportable. A source change prevented publication of a new capture. Hard-link checks passed. MinGW could not exercise symbolic links. |
| edition-verdict | [Projection](../../tests/test_projection.cpp), inspector tests and independent CLI replay passed for 75 bit limits, 256 IDs, three other selectors, 19 nonordinary starts, 40 edition refusals, 20 damaged pages and two exact damaged exports. |
| packaging | [Host archive](../../tests/test_distribution.py) passed inventory, byte and negative checks on 50 files. SHA-256 `979e0a1d3deaa411c85a6aac251ce93dc2cac27ff5a4ee6cbbec6fa9a3a74055` identifies this run only. |
| consumer-handoff | [Port test](../../tests/test_port.cpp), local and isolated remote examples passed. The CLI comparison matched four prefixes and four mapping diagnostics. Stale input on one port left the other usable. |

The original 12 link maps reproduced the [substitutions](#focused-checks-and-consumer-substitutions).
Added two host maps by linking the unpacked consumer main and
[array test](../../tests/test_embedded.cpp) separately with the same flags
and `-Iexamples/consumer/src`. Both ran successfully. Raw selected
BasicTEDS, BitStream, Prefix, ReadSource and StorageImage. Only Array
added Descriptor, Scalar and Sections. The shared example calls
`RecordProjection::inspectPrefix` for direct and mapped bytes. Found
one Basic layout, no copied parser, production table or implicit driver.

Independently unpacked the new CLI page. Its sum is 1536. At 64, 73
and 74 bits the results were Basic only, truncation at 66/index 6 and
ID 37. Selecting all 248 payload bits left 174 opaque and returned 4.
Export and diff preserved all 32 bytes. Recomputed the synthetic
declaration digest and array byte `6D`. The test rejected short slots
and scratch and retained seven opaque bits with the definition omitted.
Foundation, reader, boundary and section tests passed.
Repeated the [endpoint](#phase-c-endpoint-review) and [signed error](#phase-d-signed-error-review)
probes, including the 1,408 and 5,632 sweeps and 12,096, 15,123,
30,014 and 13,590 cases in each math mode. No mismatches. The version
check, host runner regression, evidence validator and Doxygen 1.13.2 passed.

For R001, R013 and R024, rechecked [stage 57's retained artifacts](embedded-resources.md)
at their original inputs. Both 50-file ESP-IDF archives matched their
digests and the accepted component inputs after line-ending and YAML
normalization. Recomputed map selection, ELF sizes and frame bounds for
Raw and Array on S2, S3, P4 and S31 plus both S2 repeats. Array added
400 static bytes per target. The two Arduino S3 links retained only
raw operations. The instrumented frame sum was 2096 bytes. The retained
PlatformIO native program exited zero. No new SDK pack, target execution,
runtime high-water mark, independent exchange or bench observation.

### Historical scope at b1859bed

The original 19-subject verdict and its access and target exclusions below
apply to `b1859bedab3b1ac4f9b39ec20bb5c241b7143975` and earlier checks.
The stage 9 and 57 deliveries prompted the expanded review above.

**Historical local verdict, 2026-12-26.** The offline reader can preserve an entire
capture and inspect a raw IEEE 1451.4-2004 prefix. Even a matching page
checksum and an in-range template number supply no decoded body, verified
identity, calibration or permission to operate a device. Host consumers,
simulated region access and synthetic conversion mechanisms passed the
focused checks below. The geometric endpoint and signed error repairs
passed local acceptance.

### Phase d, final local acceptance, 2026-12-26

The wrapper verified main equal to origin/main at `b1859bed`. The
title and nine paths match request `20261226-034623`. Native receipt
`20261226-035853-native-107836` passed 8/8 on edits over `b90767d0`.
Clean acceptance `20261226-035929-acceptance-78904` passed 9/9 on
`b1859bed`, including the signed error fix. The acceptance receipt
covers that revision only.

- Release CTest passed 13/13, including seven isolated clients. The
  offline example reported model 9029, serial 11259375, Chr5 code 18
  and 84 free bytes. Whitespace, prompt validation, repository checks,
  795 prompt regressions, package inventory negatives and repository
  regressions passed. MinGW could not run the symbolic link tests.
- Recomputed the historical scope from 19 reports and 26 passing result
  hashes, including both portions of 35. Verified the ancestor commits,
  their acceptance receipts and earlier audit references. The other
  57 subjects have no reports. No verified template rows exist.
  Rechecked the [source comparisons](#reviewed-inputs), 19 planned
  template ranges and 16 sensor budgets. No new external inputs.
- Repeated the four [focused checks](#focused-checks-and-consumer-substitutions)
  under `audit67-d-035929` with the same tools. All 50 archive members,
  12 link maps, storage faults, edition refusals, port comparisons and
  the full CLI sweep passed. The host tarball SHA-256 for this run was
  `03444a290c5da4450df7d4028a035444455654a1f1acabf97143a412e7ae1438`.
  Doxygen 1.13.2, the version check, host runner and `check_evidence`
  passed.
- Repeated the [endpoint checks](#phase-c-endpoint-review) and
  [signed error checks](#phase-d-signed-error-review). The scalar and
  descriptor tests, six-bit probe, 1,408 and 5,632 endpoint sweeps
  and the sets of 12,096, 15,123, 30,014 and 13,590 cases passed in
  their respective modes. For the 30,014 pairs use Python `float.hex()`
  for both inputs. In a decimal replay MinGW `scanf` changed six pairs.
  Printing the parsed values with `%a` and recomputing the exact cubed
  products confirmed all six had left the expected rounding interval.
  The hexadecimal replay passed in both SSE and x87.

The [original scope and result digests](https://github.com/janhavelka/TEDS/blob/0b3628a0a6abf2d174c7d703ee384c92607f4f06/docs/reports/prompt_67.md#phase-d-final-local-acceptance-2026-12-26)
cover storage, edition isolation, packaging and consumer handoff. The
[reviewed inputs](#reviewed-inputs) and gaps below retain that history.

### Phase d, signed error repair, 2026-12-26

The wrapper verified main equal to origin/main at `b90767d0`. The title
and nine paths match request `20261226-033704`. Native receipt
`20261226-034547-native-98072` passed 8/8 on edits over `688025b3`.
Clean acceptance `20261226-034623-acceptance-14476` passed 9/9 at
`b90767d0`. The [signed error repair](#phase-d-signed-error-review)
below followed that run.

- Release CTest passed 13/13, including the 50-file host archive and
  seven external clients. The offline example reported model 9029,
  serial 11259375, Chr5 code 18 and 84 free bytes. Whitespace, repository
  validation, 795 prompt checks, package inventory negatives and repository
  regressions passed. MinGW reported symbolic links unavailable.
- Rechecked 19 predecessor revisions and their acceptance receipts,
  26 result hashes including both portions of 35, the earlier audit
  references, 16 peer paths and four licences. The [comparisons](#reviewed-inputs)
  still apply. The 19 template ranges and 16 sensor budgets agree.
  No new template handoff, external permission or driver evidence.
- Repeated the [focused checks](#focused-checks-and-consumer-substitutions)
  with the same tools under `audit67-d-034623` at `b90767d0` and under
  `repair` with the working changes. Both passed the four review checks,
  including the archive and link maps, simulated storage failures, CLI
  sweep, edition refusals, exact exports and port comparisons. The
  repaired host tarball SHA-256 was
  `4986b0020ed6663c6a8a9eb0eb4ecff542bb4954ccb7cbc1b6138c5137635bd2`.
- Both runs passed the [phase c](#phase-c-endpoint-review) scalar and
  descriptor suites, six-bit probe, 1,408 and 5,632 endpoint sweeps,
  and 30,014, 12,096 and 15,123 cases per math mode. Doxygen 1.13.2,
  the version check, host runner regression and `check_evidence` passed.

### Phase c, 2026-12-26

The wrapper verified main equal to origin/main at `688025b3`. Its title
and 15 paths match request `20261226-030705`. Native receipt
`20261226-032158-native-88884` passed 8/8 including Release CTest 13/13
on the working changes over `05ee1e3e`. That receipt predates the
[endpoint repairs](#phase-c-endpoint-review).

Rechecked all 19 predecessor revisions and their acceptance receipts,
26 passing result references and the earlier audit subject hashes.
Both portions of 35 remain valid. The other 57 possible subjects have
no reports. No verified template rows exist. Rechecked the 16 comparison
paths, four notices, local upstream differences and catalogue and
capacity arithmetic below. No new external input or permission applies.

Repeated the [focused checks](#focused-checks-and-consumer-substitutions)
with the same tools under `audit67-c-033704`. The archive, maps, raw
reader, simulated storage, edition refusal, port and package checks
passed at `688025b3` and again with the working repairs. Both archives
had 50 members. The second tarball SHA-256 was
`1d56f6d98c87eb10ffb243c1ea0902ffc7ed999e8afeca7ec6e56c560a5065ab`.
On that build the independent CLI sweep passed all 75 bit limits,
256 IDs, three other selectors, 19 special or reserved values, 40
edition refusals, 20 corruptions and two damaged exports. Doxygen,
the version check, host runner regression and `check_evidence` passed.

### Phase b, 2026-12-26

Phase b covers `05ee1e3ee40e1b47e258fc86fed619e2b3cb5936` and the
working changes described below.
The wrapper verified main equal to origin/main at that base. Its three
paths match request `20261226-024550`. Documentation receipt
`20261226-025431-docs-109804` passed 7/7 over `f95408aa`. Acceptance
`20261226-024550-acceptance-29260` passed 9/9 on clean `f95408aa`,
including 13/13 native tests, seven clients and the offline example.
Only the stage 60 report, index and progress changed between those commits.
Neither receipt covers this repair.

### Reviewed inputs

Checked the [sequence](../prompts/SEQUENCE.json), original prompts,
[handoffs](../prompts/HANDOFFS.md) and [requirements](../requirements.md).
All 19 earlier reports with evidence have an ancestor revision and a
matching successful local acceptance receipt. Checked their result files,
including both verified portions of blocked 35, and the earlier audit
references. No alternative prerequisite or template selection applies.
The [index](index.md) gives full tested revisions.

| Subjects and tested commits | Scope carried forward and changes checked |
| --- | --- |
| [1](prompt_1.md) `43c9ecb4`, [2](prompt_2.md) `faa5b043`, [3](prompt_3.md) `03248c50`, [4](prompt_4.md) `ca422639` | Replayed the [caller](reader-walkthrough.md). Checked the host runner, evolving repository tests and [register](evidence-register.md). The original API at `78737c84` predates the current borrowed views. |
| [5](prompt_5.md) `9bbbb8b5`, [6](prompt_6.md) `ce504f3c`, [7](prompt_7.md) `1aaf6465`, [8](prompt_8.md) `25cdde35` | The five raw implementations and [fault replay](raw-reader-replay.md) match 8. Later boundary and reader tests include allocation profiles and the shared fake from 39. |
| [11](prompt_11.md) `3e16eecf`, [12](prompt_12.md) `5ff91d9e`, [13](prompt_13.md) `a289d809` | 13 extracted scalar validation and interpretation. Retested the conversion repair with Descriptor v1 and DecodedResult v1. Synthetic framing and definitions only. |
| [35](prompt_35.md) `1ba5b793`, [39](prompt_39.md) `d2dc4c1d`, [43](prompt_43.md) `7603b20d`, [44](prompt_44.md) `834d1554` | `audit-storage` covers raw-dump and logical-image, the fake and CLI. File helper, fake, region implementation and replay match 44. The region header gained a namespace comment. The CLI now consumes 54. |
| [54](prompt_54.md) `b39628a6`, [55](prompt_55.md) `06515c79` | `audit-editions` covers raw projection, expiry, export and refusal. Projection, inspector and both refusal tests match 55. |
| [56](prompt_56.md) `b286b7b8`, [60](prompt_60.md) `f95408aa` | `consumer-packaging` gained five port files and the seventh client for `port-snapshot`. The selection probe is unchanged. The two-file remote receiver is independent of the local owner. |

Read the 16 paths and four licences at the immutable [source map](../prompts/SOURCE_MAP.md)
pins using read-only Git. MIT permits comparison of those original files
with notices. AT21CS11 and TMP1x2 match local upstream refs. All four
TMP11x paths differ at `7ca35e4d` and all three OneWireEEPROM documents
at `cd2e0489`. The latter has CRC, ROM and types in production. Its
local HEAD differs. Neither is a reviewed provider. The historical
`27713de`, `9c7181d`, `5152e44` and `5bdcab4` comparisons confer no
driver capability. No sibling code or private input was imported.

### Claim boundaries

Used the [recorded clause interpretations](../format-baseline.md),
[fixture provenance](../../tests/README.md) and [source records](../references/sources.json).
The owner's [standards review](../audit-2026-12-16-standards.md) supplies
locators. No new licensed access, permission, corrections review or
independent full record was established. The MMF example supports only
the first 74 bits. Other replay bytes are synthetic.

| Requirements | Operation and limit |
| --- | --- |
| R002, R003, R014 | LSB-first read/write, widths 1–64. Both raw Basic directions preserve manufacturer, model, letter code, version and serial at offsets 0/14/29/34/40 with widths 14/15/5/6/24 (5.1.1, Tables 2–3). Raw patterns include reserved values. No Chr5 conversion or registration check. |
| R007, R018, R020 | Inspection only (6.3.1 Table 4, 6.5, 7.2.2, Table A.1). Outside 17–16381 stop after 14 bits. Ordinary Basic alone stops at 64. Selectors 1–3 stop at 66. Selector 0 retains all first IDs at 74 and flags those outside 25–43. No scan into a body. Truncation leaves outputs unchanged. |
| R004, R005, R017, R021, R023 | Simple 32/31 mapping in both directions. Check every page before extraction. Encode complete caller blocks. Plan rounded bytes, residual bits and fit separately. Subsets need a separate non-1451.4 profile. The 8-byte register plus 32-byte page helper covers the combined sum and 39 logical bytes (5.1.2, 6.2.2). No lock detection, automatic fill, device pairing or node assembly. Balanced corruption can pass the sum. |
| R011, R012, R016, R022 | Single bounded read with optional owner checks. Scratch can change on failure. The optional region contract needs two fresh equal captures under one lease, successful cleanup and final checks. Passive footprint and protection checks plus synthetic interruption states only. No programming, durable backup or recovery implementation. |
| R025, R028 | Host files and CLI preserve complete originals through opaque input or failed inspection. Comparison and new-file export include padding and checksums. Projection requires a live owner key. No reduced-view writeback. The port example separates manual declarations, imports, raw observations and copied display facts. |
| R006, R008, R010 | Internal signed, unsigned, binary32, linear and geometric conversions, section traversal and descriptor sizing, inspection, decode and body write use invented fields. Inspection retains validated sections. Failed complete decode publishes none. No normative types, units, TDL compiler, calibration or whole-record editing. |
| R009, R015, R019, R026, R027 | Of 15 publications, four companions have no edition tag. Only the 2004 mixed-mode tag enables format operations. The [edition matrix](prompt_55.md#edition-and-profile-exclusions) applies in both directions to each missing codec. All 20 [2024 topics](prompt_55.md#2024-topic-reconciliation) lack codecs, including the separately inventoried location fields. Only framing has source review. |
| R001, R024, R013 | C++17 host archive and consumer selection, including adapter omission. No current SDK archive, target link, board measurement, physical reader or interoperability verdict. |

All 19 [templates](../templates.md) remain planned. No branch has
either a decode or encode handoff. This includes 33/31/30, calibration
40–42 and groups 32/39, 34–35, 36–38, 25/26/43 and 27–29. The register
has 91 claims across 41 coverage entries, with 19 regressions, three
build records, four exclusions and 65 gaps. Build records and older CI
in reports 2–8 and the [foundation](../verification.md#standalone-build-evidence)
apply only to their tested commits. No current target evidence follows.

### Focused checks and consumer substitutions

Windows, Python 3.12.10, MinGW GCC 15.1.0, CMake 4.0.1 and Ninja 1.12.1.
Used a fresh `audit67-b-030705` in the assigned build directory. PASS
below applies to the focused host checks, including a second archive
after the repair and public example changes.

- **packaging**. Ran `python -B tests/test_distribution.py --host DIR`
  with a fresh directory per run. Both manifests matched the tracked
  inventory. All 50 files matched byte for byte. All 27 archive rejection
  cases passed.
  Final local tarball SHA-256
  `85b2cb678f598a99fd758ee1acb4e8563da9daca9010c8780ad18121ccf2f33a`
  identifies this run only. The [matrix](../../tests/consumers.cmake)
  also checks dirty and relocated installs and version selection via
  the wrapper's native test. The installed region client exercises
  capacity and invalid preflight. Repeated reads require the test fake.
- **storage-verdict**. Ran [region failures](../../tests/test_region.cpp)
  and [route replay](../../tests/test_storage_routes.cpp) against the
  unpacked code. The same 64/73/74 limits gave Basic only, truncation
  at bit 66/index 6 and ID 25 from RAM, file and both simulated chips.
  DS2431 and original DS24B33 preserved separate bindings, 20/80 reads
  and 992/3968 available bits. Unequal repeats, changed epochs and failed
  cleanup withheld publication. A bad last page prevented logical output.
- **edition-verdict**. Ran [projection](../../tests/test_projection.cpp)
  and `python -B tests/test_inspector.py INSPECTOR`. Expired handles
  returned no view. All ten other tags and Unspecified refused prefix
  inspection. Bound opaque originals remained exportable while live.
  Host mapping refused the ten unsupported publication tags without
  publishing decoded fields.
- **consumer-handoff**. Ran both port examples and
  `python -B tests/test_port.py PORT_TEST INSPECTOR`. Four prefix
  comparisons and four mapping diagnostics passed. Late completion,
  replacement, pending, unreadable or missing expected owner records and
  stale remote updates withheld use. Port 2 stayed usable. No measurement
  control or calibration followed.

To reproduce the link checks, compile each unpacked `src/*.cpp` separately
with the [stage 60 flags](prompt_60.md#focused-checks) and unpacked
include root. Use `ar rcs libcore.a` with those eight objects and a
separate archive for Region. Link each caller below with
`-Wl,-Map,client.map` in its own output directory and inspect that map
and `nm -C --defined-only`. Use the adapter include root for region tests,
`-municode` for the MinGW inspector and `-Isrc` for internal tests.
Link RawFile.cpp with the inspector and route replay, and Owner.cpp
with the local port and port test. The [CMake registrations](../../CMakeLists.txt)
give the corresponding test files and include paths.

| Substitution | Calls and actual archive members |
| --- | --- |
| Logical bytes | [Minimal selection](../../tests/selection.cpp) with `EXPECTED_VERSION` set to the package string. Projection calls `inspectPrefixBits`. Prefix, BasicTEDS and BitStream only. |
| File or paged dump | Inspector and projection test added StorageImage. `RawFile::logical` uses `decodePagedImage` for pages. Changing the edition requires no new capture. |
| Callback or local port | [Stage 1 replay](reader-walkthrough.md#replay) and local owner added ReadSource to those four. Replacing the source at the final transfer withheld the new view. The walkthrough's first ID is 33. |
| Simulated chip | Region and storage route tests added Region to those five. Change the binding and capacity. Both use `readSnapshot` and the offline mapper. |
| Template selection | Synthetic descriptor test linked Descriptor, Sections, Scalar and BitStream. Omitting its table left 40 bits opaque from bit 2. None of the raw callers pulled in these three internal mechanisms. |
| Disabled or remote | Consumer main with `READER_DISABLED` and receiver built from just Remote.h and remote.cpp each linked neither library. |

The CLI and port owner call the same projection. Basic owns one field
layout for both directions. Prefix delegates to it. The simulated adapter
does no template dispatch. Found no duplicate parser, production template
table, driver or SDK dependency in these paths.

Independently packed 61, 70, 1, 2, 514, 0, 25 and 63 by shifting
to bits 0, 14, 29, 34, 40, 64, 66 and 74. Replayed the
[example](../../examples/README.md#offline-inspector) and swept 0–74
meaningful bits, 256 IDs, three other selectors and 19 nonordinary first
values. All matched. Added 20 zero bytes and A5 to the ten-byte payload.
Checksum 01, zero middle pages and a last page of FF, 30 zeros and 01
gave four and sixteen pages. All 40 alternate edition/layout/size checks
refused interpretation. Flipping bit zero of byte 31 on each page in
turn caused 20 mapping failures even at 64 bits. Both damaged final-page
exports matched exactly. Ordinary MinGW paths worked. Extended drive
paths and stream names returned exit 2.

## Review

### Expanded review, phase d, 2026-12-26

Two fresh read-only reviewers worked in parallel on
`2cde782d..490abad3`. The source reviewer checked the 2004 edition,
reserved starts, selector and ID boundaries, the 173-bit construction,
permissions and the subject hashes. The consumer reviewer checked
publication after capture, mapping failures, port freshness, opaque
export, package contents, link maps and retained target sizes.

Both reproduced the example limits. The source reviewer also confirmed
40 edition refusals. The consumer reviewer confirmed exit 2 at 249 bits
and exact export of the 32-byte page. Repeated these cases on the
accepted revision and checked the capture and mapping code. No defect
or stale consumer result was found. The [remaining work](#next-action)
still needs its own evidence.

### Expanded review, phase c, 2026-12-26

Two independent read-only reviewers worked in parallel on the full
`2cde782d..2bc3e78b` diff. The source reviewer checked the 2004 base
edition, reserved starts, raw maxima, selectors, permissions and
the 173-bit construction. The closing offsets were 170 and 172.
All 40 cross-edition refusals preserved the input. The consumer
reviewer checked the CLI example, capture and port failures, host
archive, link maps and retained firmware sizes.

The consumer reviewer found ambiguous wording about failed storage
operations. Replayed [damaged pages](../../tests/test_storage_routes.cpp)
and [source changes](../../tests/test_region.cpp) and clarified which
outputs remain available above. The first limit sweep expected exit 3
at 249 bits. The [CLI contract](../../examples/README.md#results-and-exit-codes)
and [existing test](../../tests/test_inspector.py) specify exit 2 for
an excessive limit. Corrected the probe and repeated the full sweep.
No implementation defect or invalidated consumer evidence was found.

### Expanded review, phase b, 2026-12-26

Two independent read-only reviews ran in parallel on `2cde782d`.
The source reviewer checked the 2004 grammar, page and register sums,
synthetic framing, permissions and both file portions. The consumer
reviewer traced capture, projection, file, region and port failures,
package isolation and the retained firmware measurements. Neither
found an implementation defect. Both identified obsolete exclusions.

Confirmed the access change against the ledger and the new subjects
against the reports, source, tests and retained links. Kept the earlier
verdict at its tested revision. Updated the current exclusions, example
and changelog. Reread the [original prompt](../prompts/67_final-independent-audit.md)
against the five-file diff. Stage 61 has no run to refresh. Recheck the
changed package documents on the next candidate.

### Final independent review

Two fresh read-only reviews ran in parallel on `05ee1e3e..b1859bed`.
Neither found a remaining defect in the tested subset.

- The source reviewer checked D066 and D069, the raw prefix and page
  arithmetic, source permissions, result hashes and audit references.
  Exact Python `Fraction` comparisons covered exponents −965 through 963,
  both sides of linear midpoints and 250 neighboring starts on each
  side of four overflow vectors. The x87 replay found 4,851 signed
  error mismatches on `b90767d0`. All 28,131 requests passed on
  `b1859bed` in each math mode.
- The consumer reviewer checked the host package, maps, opaque exports,
  damaged captures and both stage 35 portions. A two-field descriptor
  retained an excluded code at offsets 0–15 and preserved neighboring
  bits. Five short writes and an invalid second request left both
  output bytes and error slots unchanged. All 6,576 cases passed in
  each mode.

Replayed both probes, including the two-field test with assertions
enabled at `-O3`. Checked the full diff against the [original prompt](../prompts/67_final-independent-audit.md).
The scalar and descriptor retests cover the changed mechanisms from
11 and 13. Stage 61 has no existing run to refresh. After the report
update, `python scripts/check_promptset.py --next` validated all 77
stages and found no eligible candidate.

### Phase d signed error review

Two fresh read-only reviews ran in parallel on `05ee1e3e..b90767d0`.
The consumer reviewer confirmed package isolation, opaque exports and
failure behavior, including 56 descriptor and bit-offset pairs per math
mode. The source reviewer checked the evidence, raw field boundaries,
selectors and exact overflow vectors and found a second rounding of
the signed error on x87.

Reproduced the error for a one-bit geometric field on both revisions
with start `0x1.0001p-54`, ratio 2¹⁰²³ and request 1. Also reproduced
it on the newly accepted [two-bit field](../../tests/README.md#synthetic-scalar-fields)
with ratio 2³⁵⁰. Both scalar and descriptor callers chose code 0 but
reported −1 instead of −1 + 2⁻⁵³. The expanded scalar test exited 1
with `-mfpmath=387` and 0 with `-mfpmath=sse` before the repair.
[encodeReal](../../src/Scalar.cpp) now uses a fused operation for the
D069 subtraction. The code choice and serialized bits are unchanged.
Refreshed the scalar test hash in 11 and the scalar and descriptor
review digests. Earlier fixture pins still identify their original tests.

Compared both error outputs with the exact Python Fraction difference
rounded to double. For requests x = 2ᵏ, k from −900 to 900, set the
start to (1 + u × 2⁻¹⁶) × 2ᵏ⁻⁵⁴ for u in −1, 0, 1. Test one-bit linear
steps of 4x and geometric ratios of 2⁶⁰. Through k = 27 also test the
two-bit ratio of 2³⁵⁰. All 13,590 requests must select code 0 and
write `F7` or `E7` at bit 3 over `FF`. On this 64-bit host x87 went
from 4,530 mismatches to zero. SSE passed both times.

A fresh independent review reproduced the original failure and verified
the repair in both modes, including both signs, even-code ties, negative
zero and the descriptor error output. Reread the [prompt](../prompts/67_final-independent-audit.md)
against the integrated diff. No public API or edition binding changed.

### Phase c endpoint review

Two independent read-only reviews ran in parallel on
`05ee1e3e..688025b3`. The source review checked field limits, selectors,
units, permissions and producer evidence. The consumer review checked
descriptor admission, unchanged outputs, opaque data, storage and link
isolation. Both found that x87 could round the corrected product twice
and reject a finite endpoint. The source review also found both false
acceptance and false rejection when a start above one multiplied a
rounded seventh power.

Reproduced both findings with MinGW GCC 15.1.0 and exact Python
fractions. The expanded [test](../../tests/test_scalar.cpp) exited 1
on the reviewed source in both math modes. The [fixture notes](../../tests/README.md#synthetic-scalar-fields)
give the expected rounding for all three cases.
The normalized path now covers either a large power or a large final
product. It adds the residual with `std::fma` to round once. Code zero
returns the start. D066, the 32-iteration bound and the descriptor
interface are unchanged. Refreshed the test hash in 11 and only the
scalar and descriptor review digests. The original fixture revisions
and earlier acceptance results keep their historical scope.

- PASS with the working repair. Repeated the scalar and descriptor
  commands and six-bit descriptor probe below with `-mfpmath=sse`
  and `-mfpmath=387` on this 64-bit host. The original 1,408 endpoint
  comparisons passed. With 64 draws per width and exclusion, x87 gave
  three discrepancies in 5,632 cases before repair and zero afterward.
- PASS in both modes for 30,014 descriptor encodes at bit 5 over
  `9A`, each producing `FA`. With Python Random(67), draw 60,000
  ratios `ldexp(uniform(1,2),450)`. Divide the exact overflow midpoint
  by each exact cubed ratio and round the start to binary64. Keep only
  pairs whose exact product rounds to the largest finite double.
- PASS in both modes for 12,096 endpoint comparisons. For widths 1–32
  with and without exclusion, skip last usable code n = 0. Use Random(67)
  and 64 draws of `2**(uniform(1,2045)/n)` per pair, limiting the upper
  bound to 1023 for n = 1. Divide the largest double by the nth power,
  test the rounded start and both neighbors using 100-digit decimal
  arithmetic, and check overflow or the decoded endpoint and zero error.
- A fresh independent review reproduced the three regression cases
  before repair. After repair, 15,123 cases per mode passed scalar read,
  descriptor encoding at bit 3 and preservation on rejection. The reviewer
  used the three fixed inputs plus 80 draws per pair as above with seed
  274, upper bound `min(1023*n,2044)`, exact fractions through width 9
  and 90-digit decimals above it. The scalar suite also passed at `-O3`.

These are synthetic host results. No public API, edition rule, template
or driver changed. Reread [67](../prompts/67_final-independent-audit.md)
against the integrated diff. `git diff --check 05ee1e3e` passed and
`python scripts/check_promptset.py --next` selected 67. Stage 61 has
no run to refresh.

### Phase b review

Two independent read-only reviews ran concurrently at `05ee1e3e`.
The source reviewer reconstructed the prefix and page arithmetic and
identified the [geometric overflow](../functional-audit-2026-12-25.md).
The consumer reviewer checked failures, maps and packaging. Confirmed
the outdated tooling inventory and ambiguous SDK, lock and fill claims
against the manifests, CMake registration, Region and StorageImage.
Updated the [tooling plan](../tooling-plan.md), architecture, format and
consumer guides, README, example and changelog. Reread the complete
[prompt](../prompts/67_final-independent-audit.md) against the working
diff. `git diff --check` passed. `python scripts/check_promptset.py --next`
validated 77 stages and selected 67.

### Geometric conversion

The extended [scalar test](../../tests/test_scalar.cpp) failed on the
base. A temporary single stored field using the descriptor test's
dispatch decoded `3D` at six bits as `OutOfRange` before the repair.
The two-bit code 3 should give 2²⁰⁰ for start 2⁻¹⁰⁰⁰ and ratio 2⁴⁰⁰.
An intermediate power of 2¹²⁰⁰ overflowed. A first split-power fix
passed that case but a fresh numeric reviewer found a rounded overflow
at the largest double. Confirmed with exact Python fractions and GCC.

[Scalar.cpp](../../src/Scalar.cpp) now normalizes factors, carries the
product residual through at most 32 iterations and applies the binary
exponent at the end for large powers with small starts. The logarithm
only selects the evaluation path. D066 still compares distances in
field units. A further independent review checked bounds and the revised
products. This supplies no general correctly rounded math guarantee.

Repeated the [scalar](prompt_11.md#focused-checks) and
[descriptor](prompt_13.md#behavior-and-checks) GCC tests with default math and
`-mfpmath=387` on this 64-bit host. All four runs passed. The descriptor
probe decoded the expected value, encoded it over `31` at bit 2 to
recover `3D` and preserved `31` on genuine overflow with ratio 2⁷⁰⁰.
The [fixed vectors](../../tests/README.md#synthetic-scalar-fields)
include both exponent parities, the adjacent overflow and all 511
usable powers from the [structure audit](../audit-2026-12-25-structure.md).

Separately, 1,408 endpoint comparisons passed. Use Python Random(67),
widths 2–12, each with and without the maximum code excluded. For each
last usable code n, draw 16 ratios `2**(uniform(1030,2020)/n)`. Use
the largest double divided by the exact rational power, rounded to
double, both neighbors and `2**randint(-1022,-1000)` as starts per draw.
Compared the exact Fraction product rounded once with the decoded
endpoint or overflow rejection. Each accepted endpoint encoded back
to n with zero error.

Refreshed the scalar test pin in 11 and only the scalar and descriptor
review digests in [evidence.json](../../data/evidence.json). Original
fixture revisions remain historical. `check_evidence`,
`python -B scripts/generate_version.py --check`,
`python -B tests/test_host_runner.py` and Doxygen 1.13.2 with
`tests/Doxyfile` and temporary output passed.

The structure audit also identifies limits in automatic drift detection.
Compared BasicTEDS.h with stage 8 and RegionOwner.h, ReaderDevice.h and
Region.cpp with 39 directly. They match. Checked all 19 catalogue ranges
against the inventory and all 16 sensor maxima plus 69 framing bits,
rounded bytes and free bytes against the sizing tables. No mismatch.
Repeat these comparisons on change. The digest and budget checkers alone
do not cover every such input.

## Next action

Repeat this local review when a delivery or its evidence changes.
Recheck affected consumers in producer order and rebuild the
[audit scope](index.md#audit-scope). Use
`python scripts/check_promptset.py --next` after updating inputs.

- **Codec and file gaps.** Follow the [input table](../prompts/PROGRESS.md#external-inputs)
  and [edition matrix](prompt_55.md#edition-and-profile-exclusions).
  Recheck [corrections](../ieee1451-4.md#referenced-editions-and-corrections)
  and supply independent mixed vectors for 10, 74–76 and 14. Test each
  definition alone and omitted, both directions per branch. Include
  reviewed TDL files for 23–24.
  Recheck 18, 22, 30 and 31–34. For 35 supply the named specification
  and independent sample. Repeat truncation, conflict and export tests.
  Retest POSIX aliases and interrupted output on Linux.
- **Storage and interfaces.** Use the [storage prerequisites](prompt_44.md#next-action)
  for 36–38, 40–42, 68–69 and 72–73. No reviewed chip access pin
  exists. After transport tests on one driver commit, repeat 56 and
  run 70 including the port cases. No driver-only, register pairing,
  multi-node, maintenance, recovery or draft verdict exists.
- **Independent exchange and products.** No reports for 58–59 or 62–66.
  Repeat [57](prompt_57.md#next-action) on changed clients or new
  verified template and driver paths, including omitted builds and maps.
  Require two named independent editors and permitted branch fixtures
  for bridge 58 and each exchange in 59. Require the exact stage 33 edit
  evidence for edited re-import. Follow the [product matrix](../consumer-integration.md#port-snapshot-readiness)
  for SensorCore 142–145, regenerated FieldCore profiles and local and
  remote MachineCore separately. All remain unmet. For each authorized
  Class 2, maintenance, Class 1 or multi-node campaign require its own
  [tag, target, setup, reader and measurements](index.md#physical-campaigns).
  No product, hardware or independent editor was operated.
- **Distribution and release.** Remote CI deferred by owner to promptset
  end. No reports for 71 or 61. After restoration on synchronized main,
  use the [workflow](../../.github/workflows/ci.yml) and
  [verification procedure](../prompts/VERIFICATION.md) on a reviewed
  candidate. Verify PlatformIO 6.1.19 and ESP-IDF 6.1.1 packages, both
  digests, isolated clients, Arduino S3 and IDF S2/S3/P4/S31 builds.
  Run 71 before 61 with current report references, native, sanitizer,
  32-bit, Clang and documentation jobs. Repeat on changed inputs.
  The separate D053 release check needs 34, 61, 70 and 71 at that
  revision plus 66 for physical claims. No release or adoption approval.
