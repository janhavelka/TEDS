# Prompt 43 — Deliver an offline inspector and bounded export tool

| Field | Value |
| --- | --- |
| Stage | 43 |
| Status | PARTIAL |
| Revision | 50bb92c8a89c6a1cc44eb5dac28cf8ae69528dba |
| Outputs | `host-inspector` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase c, 2026-12-25

The wrapper verified main equal to origin/main at `50bb92c8`. Its title
and 21 changed paths match request `20261225-195204`. Native receipt
`20261225-200222-native-41860` passed 8/8 including 9/9 Release tests
on the working changes over `6bc56a9e`. It precedes the fixes below.
The first commit adding `tests/test_inspector.py` is `50bb92c8`.
Its SHA-256 was `17d476c75586c66c9360b5aac044f5f9332c6591be24d8cee0c6a2ee0a0104ea`.
Pinned that revision for the worked vector and refreshed the host
claim digest for the revised command and tests.

PASS covers focused checks on the working changes over `50bb92c8`.
Repeated the phase b commands below in `inspect43-c-200705` with
the same tool versions. Both the raw-only build and the Release
build from the 44 manifest paths passed 88 Windows invocations each.
All 580 direct comparisons matched. Short reads and writes returned
exit 6 and left no output. The stage 35 file test passed with the
same symlink exclusion. The POSIX file limit test remains unrun here.
Both manifest checks, Doxygen, `python -B tests/test_host_runner.py`
and disposable `check_inventories` passed. `check_evidence` passed
89 claims and rejected the old vector revision against the refreshed
digest. Only the inspector claim changed. Rechecked the stage 8 and
35 inputs and the 16 comparison paths and MIT notices below. The
recorded differences from local upstream refs still apply.

~~~verified-portions
{
  "local": {"result": "PASS", "path": "tests/test_inspector.py", "sha256": "b37c6c95a7ca0c827a961139fd08c20a1c701c3a702fef1fc55a398a056acea2"}
}
~~~

### Phase b, 2026-12-25

Focused checks ran on the working changes over
`6bc56a9e02d06e805608e466cc9a6f2f2c41d5bb`. The wrapper verified main
equal to origin/main. The stage 39 closure matches the three paths
and title in request `20261225-192048`.
Receipt `20261225-194127-docs-17564` passed 7/7 over `d2dc4c1d`.
Acceptance `20261225-192048-acceptance-92836` covers that earlier SHA.

[Stage 8](prompt_8.md) at `25cdde3577223568bddbb1369bcfe7d421814306`
supplies `audit-raw-foundation`. The [replay](raw-reader-replay.md),
`workedRoutes` in [boundaries](../../tests/test_boundaries.cpp) and
the Basic, Prefix, BitStream and StorageImage implementations match.
Stage 39 added page selection and updated allocation and shared reader
tests. [Stage 35](prompt_35.md) at `1ba5b793d2022ba90760295c84c6a55369ca2f2d`
supplies the verified logical and dump paths. Both RawFile sources and
[their tests](../../tests/test_raw_file.cpp) still match. No alternative,
template handoff or external input applies.

Read the 16 [comparison paths](../prompts/SOURCE_MAP.md) and four MIT
notices at the listed pins through read-only Git. AT21CS11 and TMP1x2
match their local upstream refs. TMP11x `2e9861a9` differs on all four
listed paths and OneWireEEPROM `3668f2bf` on all three documents.
Comparison only. No driver, licensed definitions or private input used.

### Delivered behavior

The [native command](../../examples/host/inspect.cpp) follows the
[CLI contract](../prompts/CLI_CONTRACT.md) and [D074](../decisions.md).
See [usage and exits](../../examples/README.md#offline-inspector).
Like [basic.cpp](../../examples/host/basic.cpp), it publishes raw fields
only after successful interpretation. It uses `RawFile::logical`, one
`inspectPrefixBits` call and, for whole paged input, `planPagedStorage`.
The 1 MiB ceiling applies to each original file. Diff and exclusive
export preserve the entire original independently of logical extent.
Native CMake registers [command tests](../../tests/test_inspector.py).
Both package lists include the executable source outside the core.

The [coverage entry](../../data/coverage.json) and
[register](../../data/evidence.json) pin the host regression. The
[validator](../../scripts/check_evidence.py) and [negative tests](../../tests/test_repository.py)
check the raw scope, references and implementation paths. The initial
vector revision names the inspected base pending the first fixture commit.
Refreshed the shared regression digest in [stage 4](prompt_4.md).
The [fixture notes](../../tests/README.md#host-files) and [raw layout](../format-baseline.md)
supply the field offsets, page sums and limits. MIT covers the original
tests. The MMF comparison supplies only reconstructed prefix values.
No new publication rights or normative interpretation are claimed.

### Phase b focused checks

Windows, MinGW GCC 15.1.0, Python 3.12.10, CMake 4.0.1 and Ninja 1.12.1.
Used `inspect43-b-195204` under the assigned build directory for `$work`.
From the checkout, build with only the four raw implementation files
and the stage 35 helper. MinGW needs `-municode` for the wide entry point.

~~~powershell
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude -Iexamples/host -municode examples/host/inspect.cpp examples/host/RawFile.cpp src/BasicTEDS.cpp src/Prefix.cpp src/BitStream.cpp src/StorageImage.cpp -o "$work/teds_inspect.exe"
$test = (Resolve-Path tests/test_inspector.py).Path
Push-Location $work
python -B $test ./teds_inspect.exe
Pop-Location
~~~

- PASS 83 command invocations. The two layouts gave `BasicOnly` at
  64, `Truncated` at bit 66 index 6 for 73 and `StandardTemplate` ID 25
  at 74, exits 0, 3 and 0. ID 255 stopped at 74 with 14 opaque bits
  and exit 4. All ten other publication tags returned exit 4 in each
  layout. Second-page damage failed at physical bit 256 index 1 with
  exit 5, even at 74 logical bits.
- PASS five byte-exact exports including padding, damaged pages and
  opaque control bytes. Bit 79 differed alone and an added zero byte
  differed at bit 80 in either order. Hard links, alternate spellings,
  existing and occupied staging names, invalid arguments, excessive
  extents and unsupported edits preserved the inputs.
- PASS 580 direct comparisons. Packed values 61, 70, 1, 2, 514, 0,
  25 and 63 at bits 0, 14, 29, 34, 40, 64, 66 and 74 in Python.
  Recomputed page checksums 01 and FF. Compared CLI edition, status,
  consumed bits, diagnostics and exit policy with a separate C++ caller
  looping through 0–81 logical and 0–497 paged bits inclusive. It
  called `RawFile::logical` then `inspectPrefixBits` on success using
  the wrapper's Release archive. The stage 35 file test also passed.
- PASS temporary fault build. In a separate copy of `RawFile.cpp` reduce
  the read request by one for nine-byte input and the write request by
  one for ten-byte input, retaining both original count checks. Run export
  with bytes zero through eight and zero through nine. Both exited 6
  (`ReadError` and `WriteError`), preserving sources with no output or
  staging file. Windows did not run the POSIX two-byte file limit test.
  MinGW could not create symbolic links in the file test. Repeat
  `teds_inspector` and `teds_raw_file` on a POSIX host with symlink support.
- PASS `validate_exports` for 44 paths with the new files, `check_evidence`
  for 89 claims and `check_inventories` on a disposable copy. Built
  `teds_inspect` using the documented Release commands from a copy of
  just the manifest files, with CI warning flags. Help and the command
  suite passed. No adapter, SDK, network, editor or container required.
  Doxygen 1.13.2 passed with `tests/Doxyfile` redirected to `$work/api`.
  `python -B tests/test_host_runner.py` and `git diff --check` passed.

## Review

### Phase c, 2026-12-25

Two independent read-only reviews ran in parallel on `6bc56a9e..50bb92c8`.
The raw reviewer checked arguments, prefix output, exits and comparison,
including all 256 template IDs in 371 probes. The file reviewer checked
publication, aliases, build registration and package isolation. Both
found that unpaired UTF-16 surrogates aborted the MinGW command.
Reproduced exit `0xc0000409` with empty stdout for malformed command,
source and destination arguments. The command now rejects malformed
text before UTF-8 conversion with JSON `InvalidArgument` and exit 2.

Also reproduced MinGW expanding `work*` and `work?d` to `worked` before
parsing. Disabled startup globbing for this executable. Added regressions
for literal paths, malformed text, supplementary characters and the
exported path. A fresh independent review passed 60 Windows probes
on the working fix, including adjacent surrogate pairs and literal
wildcards. Reread stage 43 against the integrated diff. No changes
to the shared file helper, raw codecs or prior consumer evidence.

### Phase b, 2026-12-25

Reread stage 43 against the integrated changes. Two independent read-only
reviews ran in parallel on the implementation and command tests over
`6bc56a9e`. The prefix reviewer rederived the bytes and capacity, checked
82 logical extents and the ten unsupported publication tags. Documented
why `Ok` can coexist with exit 4 and what the synthetic flag establishes.
The file reviewer checked comparison, path handling, exclusive publication,
package isolation and registration. Confirmed the source snapshots were
taken after rejected edits. The test now retains the original fixture data
before every operation. Extended edition, Unicode and size coverage and
reran the suite in both builds. Neither review found a production defect.

## Next action

The wrapper owns native checks, commit and sync of the phase c fixes.
Phase d must verify that commit and its clean acceptance receipt before
closing the stage. Remote CI is
deferred by owner until promptset end. Actual archive packing and SDK
checks remain with 71 and 61. All 65 product gaps and release gates remain open.

Stages 11–13 provide synthetic mechanisms only. Enable semantic identity
with 10, template bodies with 14 and verified decode rows through 13,
and common fields with 54. Named containers still need stage 35's permitted
specification and independent sample. Edits and dry runs need stage 33's
verified branch. Add D043 metadata and a separate draft selector with the
respective common-function and stage 73 readers. Rerun the CLI tests
with independent valid and malformed cases for each new capability.
No complete record, device, interoperability or calibration claim.
