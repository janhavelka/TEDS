# Prompt 36 — Verify DS2430A application-register mapping and lock evidence

| Field | Value |
| --- | --- |
| Stage | 36 |
| Status | PARTIAL |
| Revision | 0fffabeee3eeafabc7b3ca18170eb164553901bd |
| Outputs | `legacy-storage` |
| Checks | PASS |
| Classes | source-review, host-test |

## Evidence

### Phase b, 2026-12-30

Reviewed the synchronized input commit above. The results here concern
the working changes over that base. No later acceptance or remote CI
result is implied. [Stage 8](prompt_8.md) at `25cdde35` supplies
`audit-raw-foundation`. Its register transforms, literal foundation
cases and [replay](raw-reader-replay.md) still matched at the base.
Stage 39 refreshed the boundary and reader callers. Page selection
was added to the header. No alternative or template handoff applies.

~~~verified-portions
{
  "ds2430a": {"result": "PASS", "path": "tests/test_application_register.cpp", "sha256": "b97940b64a1adf7a0d77c3c884c1c5299c0855c85dac8084c5cbb05c6188815e"}
}
~~~

### Sources and comparisons

Reopened IEEE Std 1451.4-2004, 14 December imprint, with PyMuPDF
1.27.2.2 under the owner's internal access. Verified 5.1.2 and 6.2.2
(pp. 11 and 16), 9.2.7 (p. 77) and informative Annex E (p. 328).
Apply D037 for register-first order and combined checksum. Corrections
remain unverified. Checked the DS2430A datasheet, 19-5236 Rev 3/26,
Fig. 5 and pp. 5-8, for status and the scratchpad distinction. Rechecked
the rendered AN11E rows on pp. 6-7 at the recorded digest. The final
register offset and EEPROM byte 15 disagree with the expected offset
and printed bits respectively. Retain only the 74-bit prefix.

Reproduced [both publisher observations and the independent worksheet](inputs/ds2430a-v1.md).
Verified the two manual digests in the ledger. Read EE79 p. 12 and
483C30 PDF p. 26 independently. Kept raw FC for A and decoded flag 1 for
B. The 40-byte and 39-byte hashes, field values, sums and crossed
residues D8 and 28 matched using Python 3.12.10. Repacked X and Y
from raw fields and payload formulas before implementation. Each
register sums to 373. Both crossed pairs pass the arithmetic.
Reader data and publications remain private. Synthetic keys identify
observations only. No ROM, actual generation or firmware revision is known.

Read all 16 [comparison paths](../prompts/SOURCE_MAP.md) at their four
immutable pins. Local origin/main comparisons found changes in three
AT21CS11 files (`beb82c64`), none in TMP1x2 (`04c73cd`), all four
TMP11x files (`49b8fb5`) and all three OneWireEEPROM documents
(`b7162e9`). The original TEDS API at `78737c84` lacked edition
selection. No peer implementation or driver imported.

### Delivery and focused checks

[StorageImage.h](../../include/TEDS/StorageImage.h) and
[StorageImage.cpp](../../src/StorageImage.cpp) implement the
[offline caller](../reader-api.md#application-register-captures) under
D112. The owner supplies capture keys, observations and container
provenance. Assembly accepts only the 2004 tag with no draft label,
matching keys, exact disjoint spans, confirmed lock and the combined
checksum. Plans recheck the original and refuse any register edit.
The read-only inputs remain available for unchanged opaque export.
The fixed-array operations alone still establish no lock state.

Used MinGW GCC 15.1.0 and the native workflow warnings. Compiled
[the CTest caller](../../tests/test_application_register.cpp) directly.

~~~sh
g++ -std=c++17 -O2 -DNDEBUG -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude tests/test_application_register.cpp src/StorageImage.cpp -o "$BUILD/register.exe"
"$BUILD/register.exe"
~~~

Both X and Y passed all five status cases, both encodings, mismatched and zero
keys, both crossed pairs, all 640 single-bit failures, wrong lengths,
alias rejection, register edit refusal, opaque draft export and
unsupported editions. Each failed call preserved the destinations.

A private caller linked the same source plus BasicTEDS.cpp and
BitStream.cpp. For A and B it compared all 39 mapped bytes with the
original register followed by page bytes 1-31, checked the five Basic
fields and compared each rebuilt page with all 32 original bytes.
All passed. Each of 640 single-bit flips returned ChecksumMismatch
with unchanged output. Cross-pairs returned InvalidArgument for different
keys and ChecksumMismatch when deliberately given a common key.

For the shared overlap check, compiled StorageImage.cpp with the same
flags and linked the object before the unchanged dependencies in the
wrapper's native archive from receipt `20261230-041736-native-59024`.
This was a separate focused run. Reader, boundaries, foundation, projection,
sizing (fresh `sizing_vectors.py` output), raw file, port and inspector
callers passed, including `test_port.py` and `test_inspector.py`. Repeat
the unavailable symlink cases with the raw file suite on POSIX.
Doxygen 1.13.2 passed with tests/Doxyfile redirected to build output.

Reviewed 415 claims with `review_digests` and `check_evidence`. Updated
one new claim, 15 existing storage-dependent regressions and six
documentation references. The five edition gaps and the historical
embedded build scope remain unchanged. No target build repeated.
The inventory regression initially reused the adapter case variable
for the offline test. Kept the two cases distinct and reran
`tests/test_repository.py` function `check_inventories` on a disposable
copy. It passed. Refreshed the [stage 4](prompt_4.md) test digest.
Ran `python scripts/check_repository.py`, `python scripts/check_promptset.py --next`
and `git diff --check`. All passed. Stage 36 remains the next candidate.
The wrapper owns the new native build, CTest run and Git checks.

## Review

Two concurrent read-only reviews covered the working changes over
`0fffabee`. The source reviewer reproduced both reader comparisons,
all 640 single-bit failures and the synthetic collision. Confirmed
that only X exercised wrong lengths. Extended the length, overlap
and draft cases to Y. The caller reviewer checked failure publication,
planning, package paths and API isolation. Confirmed the guide example
dropped draft provenance by hardcoding the edition. Passed the saved
edition, draft and container through instead. Compiled the revised
snippet against X and confirmed success for 2004 and refusal with the
draft label. Repeated the focused register suite and private replay.
Both passed. Reread [prompt 36](../prompts/36_legacy-storage.md) against
the integrated changes.

The core and adapter headers expose no lock command. Only the owner may
issue an irreversible command through OneWireEEPROM after verification.
Neither test accesses a device. The new test is registered in CMake.
Production paths are already in both manifests. No CLI, driver or
template support added. The new scope reopens [44](prompt_44.md) and
[67](prompt_67.md).

## Next action

Verify the wrapper's native receipt and synchronized commit. Review
the complete diff and repeat the two private comparisons in phase c.
Phase d needs acceptance on committed source. Stage 72 owns coherent
live acquisition and stage 73 owns draft interpretation. Remote CI is
deferred until the end of the promptset. No hardware, editor exchange,
conformance or release evidence.
