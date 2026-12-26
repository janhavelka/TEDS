# IEEE 1451.4-2004 logical records

This is the [stage 9](prompt_9.md) interpretation of the published 2004
text for the five `1451-4-2004-full` branches in the [register](../../data/evidence.json).
The [clause map](../ieee1451-4.md) links existing operations and conflicts.
Only the raw [Basic](../../src/BasicTEDS.cpp) and [prefix](../../src/Prefix.cpp)
observations below are available today. Full reader and writer expectations
apply to stages 10, 74–76 and 31. No template is qualified here.

## Ordinary identity or special node

Select `Ieee1451_4_2004` and an exact meaningful bit count. Reject another
edition before inspection (`UnsupportedEdition`, D050). Count from the low
bit of the first logical octet after mapping. Read and write each field low
bit first, without implicit alignment (5.1.1, Tables 2–3, pp. 10–12).
Ranges below exclude the upper bit position.

| Index | Bits | Interpretation and expected diagnostic |
| ---: | --- | --- |
| 0 | [0,14) | Dispatch by 6.3.1, Table 4 and 6.5. Only 17–16381 lead to the next four fields. |
| 1 | [14,29) | Model 0–32767. |
| 2 | [29,34) | Chr5, 7.4.5.2.5 and Table 9. Codes 1–26 give A–Z. Preserve space (0) and punctuation (27–31), warn on semantic read and reject a new nonletter at bit 29 (`OutOfRange`). Table 2 governs over the J.2 example (D030, D068). |
| 3 | [34,40) | Version number 0–63. |
| 4 | [40,64) | Serial 0–16777215. The three serial octets start at 40, 48 and 56 by width and field labels. The last two margin ranges in Table 3 are inconsistent. |

**All three numeric maxima are ordinary.** Table 2 includes each endpoint.
7.1.4 excludes Basic from template mapping, so the UnInt property exception
in 7.4.5.2.2 cannot reserve these codes (D067). B.6.1.1–2 describe separate
attached and system properties. Review their typed declarations separately
where used. The complete identity is the tuple. A numeric range check
establishes neither assignment nor authenticity.

The raw layout can pack and unpack any in-width tuple. The prefix instead
reports `SpecialManufacturer` at bit 14 for **every** nonordinary start.
Keep the original node. An ordinary writer refuses all of these at bit 0.
The error categories below are project policy (D077).

| First value | Interpretation for a complete reader or dedicated writer |
| --- | --- |
| 0, 3, 5–9, 11–13, 15–16 | Future use. Stop as unsupported at 14 and identify the reserved selector at 0. |
| 10, 14 | Prohibited beta codes. Report a malformed 2004 start at 0. Never switch dialect (Annex I, Table 5). |
| 1 | Node-List. Require the separate assembly path (4.2.2, 6.3–6.4, Figures 5–6). |
| 4, 16383 | Continuation without its selector, or skip this node's remainder. These need ordered node context. Reject as standalone ordinary starts. |
| 2 | Free-form per 6.3.1. Figure 7's embedded label supplies no safe grammar. Preserve the unsupported remainder (D026). |
| 16382 | User definition. Figures 5–7 leave manufacturer Basic placement unresolved. Stop at 14. Require explicit user context, description and validation evidence before any dedicated path (D027). |

Stage 37 needs independently associated nodes. D035 counts the other URNs
and rejects count mismatch. Preserve but exclude post-list data in the list
node. Assembly ends with the list, independently of logical termination.

## Template sequence

For an ordinary record start at bit 64. At each template boundary consume
exactly two descriptor bits (6.5–6.5.2, Figure 7, pp. 20–22). Select the
owner **before** reading an ID. The ID width is constant per owner, and
the ID is unique within that owner (7.2.1–3). An ID belongs to framing
once, even though Annex A counts it in template size.

| Value | Next operation in both directions | Failure boundary |
| --- | --- | --- |
| 0 | IEEE owner 0 in TDL. Consume 8 bits for the ID (A.1, A.2 and all 19 A.5 headers). Table A.1 lists 25–43. | First ID starts at 66, body at 74. The prefix flags IDs outside the list (D041). Even a listed ID without a definition stops full traversal at the body. |
| 1 | Look up the **original Basic manufacturer**, including after an owner change. Consume its ID width and selected body. | Without a reviewed width stop immediately after the descriptor. |
| 2 | Read a new 14-bit selector. Use an ordinary manufacturer or 16382 with its user validation code and description. | First owner starts at 66. Without a usable association stop at 80. Do not infer the code placement, ID width or length from IEEE templates. Stage 31 needs the specific file and matching image. |
| 3 | Read one extended bit. Zero has conflicting meanings in 6.5 and 6.5.1. Stop after that bit with a distinct unsupported reason and never emit zero (D028). One starts the terminal user area. | A missing extended bit is truncation. Neither 7.4.11 nor a property-specific length in 7.4.12 resolves the zero branch. |

Only a completed body leads back to another descriptor. Concatenation is
permitted (7.2.3). Keep repeated tags scoped to their template occurrence
(7.4.13). Check sequence constraints of each selected definition before
emission. The example order in 7.2.3 supplies no universal repeat policy.
The [prefix](../reader-api.md) ends at 64 for Basic alone, 66 for a
nonzero descriptor or 74 for an IEEE ID. None verifies a complete sequence.
For a complete ordinary template sequence require at least one template
(5.2, A.2, D077). Immediately after Basic, 3 alone gives `Truncated`
at 66, 3 then 0 stops unsupported at 67 (D028) and 3 then 1 gives
`Malformed` at 64 because the sequence contains no template.
Basic alone remains independently readable (4.3.1, 5.1).

For one IEEE template of T bits including ID, A.2 (p. 127) requires
`64 + 2 + T + 2 + 1` logical bits. The A.2 example adds up with its
physical checksum, but mixes bridge and accelerometer labels and gives
a template size range matching neither summary (Tables A.2 and A.10).
Close with 3 then 1. Figure 7 assigns the remaining extent
to seven-bit ASCII without another selector or length. D029 and D064
choose zero fill after any requested text. Trim trailing zero characters
and a short all-zero final group for display. Preserve any nonzero
fragment as data. Retain the exact original tail on unrelated edits
(D057). A length-delimited %user property (7.4.12.1) is a separate case.

## Field order and diagnostics

| Locator | Rule for a reviewed definition |
| --- | --- |
| 5.3, 7.1.3, 7.2.1–2, 7.2.5–6 | Use external, versioned definitions. Check TDL version 2 and the file checksum separately from the page sum and user validation. Neither the version nor EndTemplate consumes bits. |
| 7.3.3–6, 7.4.1, 7.4.8 | Follow declaration order. Read the selector and only its matching case. Read the count before repeating its property list. Assignments and display spacing consume nothing. Align skips `word - position % word`, a whole word if aligned (D034). |
| 7.3.3–4, 7.4.1, 7.4.4, Table 6 | Preserve ID (identification), Cal (calibration), Usr (user change) or an omitted access level on each property, SelectCase selector and StructArray count. Omission is valid and grants no permission. |
| 7.4.5.1–2, Tables 7–9 | Date counts from 1998-01-01. All ones means unused for Date and UnInt properties. Bit_Digit takes two bits, including 11 for comma. BitBin groups digits. Chr5, ASCII and UCS characters use 5, 7 and 16 bits respectively. StringN's declared width counts bits in the character count. Bound the following character extent before reading. |
| 7.4.5.3–4, 7.4.7 | All ones indicates NaN for ConRes, ConRelRes and Single. Preserve other non-finite patterns. Apply the [scale and unit rules](../format-baseline.md) by type. No blanket all-ones exclusion for enums or characters. Stage 74 checks string count coding, conflicting UnInt maxima (A.18–20 and multiplexer flags in 25 and 27) and unit references before binding. |
| 7.4.9–14 | Keep control functions inert. Distinguish an unknown property with a known extent from an unknown layout. Preserve both. Never search an unknown body for a plausible next selector. |

Stage 76 must retain the distinction between an omitted level and each
named level. [Descriptor v1](../../src/Descriptor.h) only distinguishes
read-only and writable fields. That flag alone cannot represent Table 6.
Stage 33 must check explicit owner policy for every affected field,
including unlabeled controls, and refuse unauthorized edits without
output. No label authorizes a device write or calibration use.

Use the [diagnostic contract](../../include/TEDS/Status.h) and D032,
D063, D068–71. Missing required bits, including the next selector after
a body, give `Truncated` at the field start. Identify the zero-based
field or block where known. Distinguish `UnsupportedContent` at an
unresolved boundary from `Malformed` for a forbidden sequence or undefined
case. A bad template invalidates it and its successors (7.2.4).
Inspection retains only previously validated sections and marks the record
incomplete. Complete decode and writes publish nothing on failure.
Preflight widths, ordering, counts, arithmetic, work (`LimitExceeded`)
and space (`BufferTooSmall`). Reject out-of-range requests without clamping.

## Independent offset check

Original synthetic project data, MIT. These expectations use whole-integer
arithmetic independent of the codec. They exercise framing only. For a
minimal single-sensor example take the 104-bit minimum of ID 27
(Table A.4, p. 138). Subtract its 8-bit ID for a 96-bit body. Use zeros
as a stand-in of that exact extent. No property interpretation, assigned
identity, physical page, editor export or independent binding fixture is implied.

| Input, meaningful bits | Expected positions |
| --- | --- |
| `34 D2 FF 5F FF FF FF FF 6C`, twelve zero octets, `1C`, 173 | Synthetic 4660, 32767, Z, 63, 16777215. Descriptor 0 at 64, ID 27 at 66, body [74,170), closing 3 at 170 and extended 1 at 172. End exactly 173, no text. High three backing bits are outside the record. |
| `0A C0`, 14 | Reserved 10 at 0. Stop at 14 without reading either high bit or any Basic remainder. |
| Same 22 octets, 65 | One descriptor bit. `Truncated` at 64, index 5. No prefix published. At 73 the missing ID bit instead diagnoses 66, index 6. |
| Same 22 octets, 171 or 172 | Given the known body extent, incomplete closing selector at 170 or missing extended bit at 172. The current prefix cannot detect either. |

Run this Python 3 recipe with the path to the host `teds_inspect` executable
as its only argument. It checks the full arithmetic separately from the
observable prefix. Keep the script and temporary input under a build directory.

~~~python
import json
from pathlib import Path
import subprocess
import sys
import tempfile

record = bytes.fromhex("34 D2 FF 5F FF FF FF FF 6C") + bytes(12) + b"\x1c"
values = [4660, 32767, 26, 63, 16777215, 0, 27, 0, 3, 1]
widths = [14, 15, 5, 6, 24, 2, 8, 104 - 8, 2, 1]
starts = [sum(widths[:i]) for i in range(len(widths))]
assert starts == [0, 14, 29, 34, 40, 64, 66, 74, 170, 172]
assert sum(widths) == 173
assert sum(v << s for v, s in zip(values, starts)) == int.from_bytes(record, "little")
for limit, expected in [(65, 64), (73, 66), (171, 170), (172, 172)]:
    assert next(s for s, w in zip(starts, widths) if s + w > limit) == expected

with tempfile.TemporaryDirectory(dir=Path(__file__).parent) as work:
    source = Path(work) / "logical.bin"

    def inspect(data, bits, code, edition="Ieee1451_4_2004"):
        source.write_bytes(data)
        p = subprocess.run([sys.argv[1], "inspect", "--source", source,
                            "--layout", "logical", "--edition", edition,
                            "--bits", str(bits), "--synthetic"], capture_output=True)
        assert p.returncode == code, (bits, p.stdout, p.stderr)
        assert source.read_bytes() == data
        return json.loads(p.stdout)

    for bits in range(74):
        if bits == 64:
            assert inspect(record, bits, 0)["stop"] == "BasicOnly"
            continue
        result = inspect(record, bits, 3)
        index = max(i for i, start in enumerate(starts) if start <= bits)
        assert result["status"] == "Truncated" and "raw" not in result
        assert (result["bitOffset"], result["index"]) == (starts[index], index)
    for bits in (74, 171, 172, 173):
        result = inspect(record, bits, 0 if bits == 74 else 4)
        assert result["stop"] == "StandardTemplate" and result["consumedBits"] == 74
        assert result["uninspectedBits"] == bits - 74
        assert result["raw"] == dict(manufacturerId=4660, modelNumber=32767,
                                     versionLetterCode=26, versionNumber=63,
                                     serialNumber=16777215, selector=0,
                                     templateId=27, templateIdOutOfRange=False)
    for value in [*range(17), 16382, 16383]:
        result = inspect((value | 0xc000).to_bytes(2, "little"), 14, 4)
        assert result["stop"] == "SpecialManufacturer" and result["consumedBits"] == 14
        assert result["raw"] == {"manufacturerId": value}
    assert inspect(record, 173, 4, "Ieee1451_0_2024")["status"] == "UnsupportedEdition"
~~~
