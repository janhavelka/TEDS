# Draft 0.9 Basic inputs v1

The [worksheet](../../../tests/fixtures/draft-records-v1.json) supplies
[stage 73](../../prompts/73_legacy-draft.md) with six independent raw
Basic samples for **IEEE P1451.4 draft 0.9**, as identified in IEEE Std
1451.4-2004 Annex I. The TEDS project produced these original
[MIT](../../../LICENSE) vectors offline before implementation, using
`5e4b926e` as the baseline. SHA-256 over UTF-8 with LF is
`7b4647554d5b1c3dc58f5929adeb14f9e89cc2b1e884675c6ad8d01ea722739b`.
Use a new version if expectations change. The ledger permits redistribution
of these original inputs only. Keep the licensed source and extracts private.

## Source and limits

On 2026-12-30 we opened the owner-authorized local IEEE base edition
with PyMuPDF 1.27.2.2 and checked the cover, 14 December 2004 imprint
and printed page numbers. Local OCR identified the draft row in the
Annex I diagram. Counting grid cells between dividers gave the widths
below. The [IEEE catalogue](https://standards.ieee.org/ieee/1451.4/2168/)
lists 6 December. [ANSI Standards Action, 5 May 2006, p. 15](https://share.ansi.org/shared%20documents/Standards%20Action/2006%20PDFs/SAV3718.pdf#page=15)
lists a Cor 1 project. Local, Drive and publisher checks did not verify
a published correction or amendment. Recheck before extending the scope.

* Clause 5.1.1, pp. 10–11, points to informative Annex I, p. 378.
  Use its 0.9 row and byte layout with eight initial FF octets. In logical
  data after removing storage overhead, the preamble occupies [0,64)
  and the draft Basic fields start immediately at bit 64. Use the
  least-significant-bit-first convention of 5.1.1 for these raw samples.
  The row starts at the first manufacturer bit when working on the
  already bounded Basic slice alone.
* Clause 7.2.6, Table 5, p. 25 assigns TDL version numbers 0, 1 and 2
  to beta, draft 0.9 and 2004 respectively. The historical comparison
  is in Annex I despite the reference to Annex J. The worksheet supplies
  revision and framing explicitly. There is no version tag to insert in
  the samples. A preamble alone cannot select a revision.
* The source here is the published comparison. No standalone draft
  manuscript, beta fixture, unlocked-register mapping, device capture
  or editor output was verified. Limit the claim to raw field placement.
  Leave letter semantics, assignments and template definitions open.
  No implementation, hardware or conformance result follows. Remote CI is deferred.

## Expected Basic fields

Use zero-based bit positions with exclusive ends. For each `raw09`
tuple the producer added the five unsigned integers shifted by 0, 12,
28, 33 and 39 bits. It appended the sum in little-endian order to
eight FF octets. Read `hex128` at 128 bits to recover the tuple. Write the tuple
and compare every byte, including the preamble for that framing.

| Raw field | In Basic slice | With preamble |
| --- | --- | --- |
| Manufacturer | [0,12) | [64,76) |
| Model | [12,28) | [76,92) |
| Letter code | [28,33) | [92,97) |
| Version number | [33,39) | [97,103) |
| Serial | [39,64) | [103,128) |

The [IEEE tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf#page=18)
Table 19 on p. 18 lists 24 serial bits but gives a maximum of 33554431.
That width would leave bit 127 out of Basic. Annex I gives 25 bits
(TEDS-S016). Only bit 127 changes from `zero` to `high_bit` and from
`old_limit` to `maximum`. A 127-bit input truncates the serial.

Compare the same bytes under **explicit** 2004 selection in two ways.

1. At bit zero of every full image, the first 14 ones give 16383.
   Expect `SpecialManufacturer` at 14 and a false range flag
   (6.3.1, Table 4, p. 19). Never retry as draft.
2. Present just the final eight bytes as a separate 64-bit Basic slice.
   Tables 2–3 of 5.1.1 give starts 0, 14, 29, 34 and 40. Expect
   `BasicOnly` and `raw2004_at64` on this slice. Compare `raw09` on
   the same slice with explicit draft provenance. For example,
   `asymmetric` gives manufacturer 15111 under 2004 and 2823 under 0.9.
   These are raw codes. In `edges` the 2004 letter code is outside A–Z.

## Failure and preservation probes

* Apply each `short_inputs` limit to `high_bit` without removing the
  backing bytes. Expect truncation in the named field. Try each value
  in `overflow09` separately in the corresponding raw field. Reject
  overflow and the 127-bit output capacity. Leave all output unchanged
  on failure, including a destination prefilled with A5.
* Clear bit 63 of `asymmetric` in the required-preamble form. Reject
  that framing. With a missing revision, beta or an unknown label,
  leave draft interpretation unsupported. Preserve the entire input.
  Neither an ordinary 2004 failure nor a low ID supplies draft evidence.
* For each `suffixes2004` row append `hex24` to the **eight-byte**
  `asymmetric` slice without draft provenance. The producer added
  four times the ID to 10597 times 1024 and emitted the three octets
  in little-endian order. At 88 bits expect selector zero at 64, the raw ID at 66,
  `StandardTemplate` at 74 and the listed `out_of_range` flag.
  Preserve the 14 remaining bits starting within the second suffix
  byte. A 73-bit limit truncates the ID. See 6.5 Figure 7, 6.5.1,
  7.2.2, Table A.1 p. 126 and [D041](../../decisions.md).
* Also append each low-ID suffix to the **full** draft sample. Keep
  all 24 trailing bits opaque on Basic-only access. Body interpretation
  remains unsupported. Export all 152 original bits unchanged. The
  available tail size supplies no template length.

## TEDS-Q014

[The question](../../open-questions.md) stays open for every ID below.
The [tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf#page=18)
identifies examples only. No draft ID semantics are claimed by the
2004 prefix probes.

| Revision | IDs | Evidence still needed |
| --- | --- | --- |
| 0.9 | 0 and 1 | Tables 20–21, p. 18 give examples only. Each needs a primary layout and independent bits. |
| 0.9 | 24 and 12 | Tables 22–23, p. 19 give examples only. Each needs a primary layout and independent bits. |
| 0.9 | 2–11 and 13–23 | Mapping, primary layout and independent bits for each ID. |

Before using any body, record the exact revision and ID, permitted
primary definition and locator, field boundaries, producer revision
and independently reproduced expected bits for both directions.

## Independent reproduction

Run this Python from the checkout root. It concatenates reversed binary
digits for writes and uses octet arithmetic for reads. Both calculations
agreed with the integer placement results for all six pairs and all
29 suffixes on 2026-12-30. Neither uses the library.

```python
import hashlib
import json
from pathlib import Path

raw = Path("tests/fixtures/draft-records-v1.json").read_bytes()
assert hashlib.sha256(raw).hexdigest() == (
    "7b4647554d5b1c3dc58f5929adeb14f9e89cc2b1e884675c6ad8d01ea722739b")
w = json.loads(raw)

def pack(values, widths):
    bits = "".join(format(x, f"0{n}b")[::-1] for x, n in zip(values, widths))
    return bytes(int(bits[i:i+8][::-1], 2) for i in range(0, len(bits), 8))

assert len(w["basic"]) == 6 and w["preamble_bits"] == w["basic_bits"] == 64
for row in w["basic"]:
    data = bytes.fromhex(row["hex128"])
    a, b, c, d, e, f, g, h = data[8:]
    assert data[:8] == bytes([255]) * 8
    assert data[8:] == pack(row["raw09"], (12, 16, 5, 6, 25))
    assert data[8:] == pack(row["raw2004_at64"], (14, 15, 5, 6, 24))
    assert row["raw09"] == [
        a + 256*(b % 16), b//16 + 16*c + 4096*(d % 16),
        d//16 + 16*(e % 2), e//2 % 64, e//128 + 2*f + 512*g + 131072*h]
    assert row["raw2004_at64"] == [
        a + 256*(b % 64), b//64 + 4*c + 1024*(d % 32),
        d//32 + 8*(e % 4), e//4, f + 256*g + 65536*h]

ends = (64, 76, 92, 97, 103, 128)
names = ["preamble"] + w["fields"]
for cut in w["short_inputs"]:
    assert cut["incomplete"] == next(k for k, n in zip(names, ends)
                                      if cut["bits"] < n)
assert w["short_output_bits"] == ends[-1] - 1
assert w["overflow09"] == [2**(b-a) for a, b in zip(ends, ends[1:])]
assert [r["id"] for r in w["suffixes2004"]] == [*range(26), 43, 44, 255]
for row in w["suffixes2004"]:
    x, y, z = bytes.fromhex(row["hex24"])
    assert pack((0, row["id"], 10597), (2, 8, 14)) == bytes((x, y, z))
    assert x % 4 == 0 and x//4 + 64*(y % 4) == row["id"]
    assert y//4 + 64*z == w["prefix2004"]["opaque_value"] == 10597
    assert row["out_of_range"] == (row["id"] not in range(25, 44))
```
