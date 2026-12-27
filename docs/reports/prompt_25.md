# Prompt 25 — Implement resistance and divider templates 32 and 39

| Field | Value |
| --- | --- |
| Stage | 25 |
| Status | PARTIAL |
| Revision | 3d2ffbe906d4b2c61e2b2825b7ed4e8e64479318 |
| Outputs | `resistance-divider-32-39` |
| Checks | NOT RUN |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-27

Focused checks passed on the working changes over
`1c636cb3696cf8f3360fa577403967c38fc076c1`. The wrapper confirmed
main and origin/main at this input commit at 12:46:46.
The preceding native receipt `20261227-124539-native-57964` covers the
input change over `a9e27a1c` only. Both repository and prompt checks
passed on the synchronized base and selected 25.

Rechecked the [stage 14 prompt](../prompts/14_audit-mixed-mode-core.md),
[verdict](prompt_14.md#schema-and-runtime-verdict),
[combined caller](../../tests/test_mixed_audit.cpp) and
[record interface](../../src/RuntimeBinding.h) at `f019370f` against
the base. Since that review the descriptor supports array limits,
array preflight and isolated user keys. Neither new body contains an
array or user key. The IEEE framing and sensor helpers are unchanged.
No alternative prerequisite or prior template handoff is needed.
All four [comparison pins](../prompts/SOURCE_MAP.md) were readable.
No sibling implementation was adopted.

### Edition and independent inputs

PyMuPDF 1.27.2.2 verified the authorized IEEE Std 1451.4-2004 base
edition and 14 December imprint for internal review. Checked Tables
A.9 pp. 151–152, A.17 p. 164, A.22 p. 170 and A.5 pp. 207–215 and
233–240. Rechecked the 184 physical endpoint declarations against
the pinned unit index. At code 28 both pairs use kg/m³. Apply A.2
and D026 to the nominal excitation current in 32. The listing on
p. 215 gives CAL where A.9 says ID. The maximum stays ID.
Corrections remain unverified. Recheck any applicable issued correction
before extending the edition claim. No ISO dispatch or redistribution
of the publication.

Before implementation CPython 3.12.10 repeated the
[worksheet calculation](inputs/resistance-divider-v1.md#reproduction)
at the input commit. Both LF digests matched. Inverse values, absolute
positions, bit lengths, closure and cuts agreed for 2,162 ordinary,
46 retained and four invalid images. These are original MIT calculations
and fixtures. No device or editor generated them.

### Implementation and branch coverage

The [resistance](../../src/Resistance32.h) and [divider](../../src/Divider39.h)
bodies each supply one reviewed Descriptor v1 with owner 0, eight-bit
ID and revision 1. SHA-256 over LF bytes of
[SensorFields.h](../../src/SensorFields.h), [PassiveFields.h](../../src/PassiveFields.h)
and the respective internal header in order identifies each definition.

| ID | Digest |
| --- | --- |
| 32 | `08deb8029a37dfb5cdc02f12a57b5bc6e598031fd4179d55db106686f7fcd2b6` |
| 39 | `da75d6c339ed0b0c17da3601c05f79c4f247a50a71b1616bd36918234a1c8c6f` |

The [resistance](../../src/Resistance32.cpp) and divider calls use the
[single-record binding](../../src/SensorRecord.h) and project DecodedResult
v1. The [divider](../../src/Divider39.cpp) uses integral nV/V internally
and compares rounding distances in V/V (D066, D090). The framing loop
consumes the selector at 64 and ID at 66. Both bodies start at 74.
Assignments consume no bits. Stored CAL and USR properties carry writable
metadata. ID and assigned values are read-only. No property grants access.

| ID | Branches tested locally, both decode and encode | Body and whole record bits |
| --- | --- | --- |
| 32 | [OhmRange](../../include/TEDS/Resistance32.h) precisions 0–3 each with mappings 0–3, physical 0–45 | 164/241, 170/247, 182/259, 214/291 |
| 39 | [FullDivider and DividerRatio](../../include/TEDS/Divider39.h) each with excitation 0–2, physical 0–45 | 172/249, 212/289 |

The [layout notes](inputs/resistance-divider-v1.md#logical-images)
specify roles, units, widths, tolerances and exclusions. Retain the
unknown excitation type 3 on read and exact export only. Unknown physical
choices 46–63 fail at 74. No mapping evaluation or calibration admission.
The [manifest](../../data/templates-1451-4-2004.json) and
[register](../../data/evidence.json) keep both IDs pending committed
acceptance. No machine-readable handoffs yet.

### Focused checks

- `python -B tests/check_resistance_divider_vectors.py BUILD/passive_vectors.inc`
  checked both digests and 48 placements. The [caller](../../tests/test_resistance_divider.cpp)
  used the worksheet values for fresh writes and compared every byte.
  It tested each definition alone, both, the opposite only and neither.
  Missing definitions stop at 74 with the complete original. Retained
  export reproduced all 2,208 images. Tests cover assigned versus stored
  0–1 pairs, signed zero, exclusions, unit types, access, unsupported
  edition, invalid selections, rounding and 6,055 shorter lengths each
  for read and write at physical code 12.
- Compile the caller with `-std=c++17 -O2 -DNDEBUG -Iinclude -Isrc -IBUILD`
  and the [workflow warning flags](../../.github/workflows/ci.yml)
  including disabled exceptions and RTTI. Link Resistance32, Divider39,
  BasicTEDS, BasicIdentity, BitStream, Scalar, ScalarBinding, Descriptor,
  Sections and SelectorBinding from src. Run each executable. All five
  passed on Windows with MinGW GCC 15.1.0 default and `-mfpmath=387`,
  LLVM-MinGW 23.1.8 x86-64, i686 and x86-64 at `-O1` with the workflow
  ASan and UBSan flags.
- Built the two new objects with GCC and archived together with `ar rcs`.
  Linked [resistance](../../examples/host/resistance.cpp) and
  [divider](../../examples/host/divider.cpp) separately with that archive
  and the shared sources above. Both ran, reporting 241 and 289 bits.
  GNU link maps and `nm -C --defined-only` showed only the requested
  member. Both package lists include the nine new distribution paths.
  [Installed clients](../../tests/consumers.cmake) now check both cases
  and forbid both members in unrelated clients. The historical host
  build entry still covers thirteen clients at `6e87af23`.
- Doxygen 1.13.2 passed with `tests/Doxyfile` and output redirected to
  the build directory.
- The expanded `check_inventories` in [test_repository.py](../../tests/test_repository.py)
  passed on a disposable copy of tracked and new source files. It checks
  both clients and verifies that changing the shared caller, generator
  or voltage unit worksheet invalidates both synthetic member claims.
  Refreshed the [stage 4 test digest](prompt_4.md) after the retest.
  Both manifests matched the 93 expected distribution files. Refreshed
  ten register digests for the mixed-mode clause map, template gaps,
  verification notes and host clients. Historical build results keep
  their original revisions.
- `python -B scripts/check_repository.py` passed on a disposable copy
  with the new files, 4,135 local links and zero errors. Both Git
  whitespace checks passed with the wrapper index untouched.
  `python -B scripts/check_promptset.py --next` passed and selected 25.

### Phase c verification, 2026-12-27

The wrapper confirmed main and origin/main at `3d2ffbe9` at 13:09:41.
The commit title and all 36 paths match the request. The saved inventory
index matches the commit. Native receipt `20261227-130815-native-29336`
passed 8/8 on working changes over `1c636cb3`, including Release CTest
43/43 and repository validation with 4,135 local links. This precommit
run covered the mixed audit, shared caller, examples and 15 consumer
builds. The consumer log confirms that both installed probes ran.
[Selection checks](../../tests/consumers.cmake) used MinGW maps and
defined symbols to require each chosen member and exclude the other.

At the reviewed revision, rechecked all 16 paths at the four comparison
pins and compared the stage 14 binding and combined caller with
`f019370f`. Neither changed. The descriptor changes since then concern
arrays and user keys outside these two bodies. Repeated the edition
and locator checks above with PyMuPDF 1.27.2.2. The [IEEE catalogue](https://standards.ieee.org/sitemap/)
search did not establish an applicable correction. Both descriptor
digests matched. CPython 3.12.10 repeated the independent inverse and
placement calculations for 2,162 ordinary, 46 retained and four invalid
images. Both fixture digests matched.

Repeated the generator and linked the caller and each example separately
with the wrapper Release archive using the phase b GCC flags and
`-Wl,-Map,CLIENT.map`. All three ran. Maps and `nm -C --defined-only`
showed both definitions in the caller and only the requested one in
each example. The examples reported 241 and 289 bits.

Two additional disposable probes passed with MinGW GCC 15.1.0.

- Join each ID 32 worksheet row to each ID 39 row, including retained
  type 3, in both orders. Drop the first closure and the second Basic.
  Adapt the [sensor chain checks](../../tests/test_sensor_chain.cpp)
  to 37 fields and four paths. All 1,024 ordered pairs measured,
  decoded and re-encoded exactly. Omitting the second definition
  preserved the image and stopped at its body in every pair.
- Compare [projected and subunits](../../src/SensorRecord.h) with
  CPython binary64 values k / 1000000 for k = 0–1048574 and k / 10
  for k = 1–511. For each adjacent pair compare the distances at its
  rounded midpoint and both binary64 neighbours before and after scaling.
  With each of `-mfpmath=sse` and `-mfpmath=387`, all 1,049,086 endpoints
  and 3,147,252 distance comparisons agreed, including ties.

~~~verified-portions
{
  "mixed-vectors": {"result": "PASS", "path": "tests/test_resistance_divider.cpp", "sha256": "16dfb867c95744218b4de920578020aa20a4a0fda2e36b46ecb472abdf20e13f"}
}
~~~

## Review

### Phase b review

Reread [25](../prompts/25_resistance-divider-32-39.md) against the
integrated diff. Two independent read-only reviews ran in parallel on
the change over `1c636cb3`. The source review matched all 184 units,
six lengths, access categories and 48 records. The caller review
checked validation, arithmetic, omission, aliasing and negative tests.
Confirmed two test gaps. Short writes could reproduce the existing
prefix unnoticed, and retained type 3 skipped the fresh write sweep.
Changed the sweep to start with inverted bytes and checked retained
export one bit short on every row. All five caller builds passed after these changes.
The expanded evidence requires a new [local subset review](prompt_67.md).

### Phase c independent review

Reread [25](../prompts/25_resistance-divider-32-39.md) against both
commits since `a9e27a1c`. Two fresh read-only reviews ran in parallel
at `3d2ffbe9`. The source reviewer checked the six layouts, 184 endpoint
declarations, roles, selectors and exclusions. Tables B.6 and B.19
support all four mappings and three defined excitation types. Independent
encoding matched all 2,208 images and the four invalid cases. The
consumer reviewer checked API boundaries, aliases, rollback, omission,
packaging and 6,055 shorter lengths. The rounding model agreed with
the direct probes above. Neither review found a codec or fixture defect.

Updated the README to distinguish review from acceptance. Two comments
in the shared headers describe the original three sensors and the
19-bit bridge case. Kept the pinned headers unchanged and documented
the shared 20-bit projection in the [architecture](../architecture.md#internal-descriptor-runtime).

## Next action

In phase d verify synchronization and clean wrapper acceptance on the
exact committed revision. Repeat the worksheet checks and confirm that
the wrapper can include both JSON files with the report at closure
given the [stage 21 limitation](prompt_21.md#next-action).
Publish paired branch rows and matching manifest and register claims
together only when verified. Retest the catalogue in 30, sizing and
editing in 32–33 and editor exchange in 59. Target builds, hardware,
independent interoperability and conformance remain unclaimed.
Remote CI is deferred to promptset end. Release gates remain open.
