# Paired raw inputs for IEEE 1451.4 and ISO/IEC/IEEE 21451-4

The [worksheet](../../../tests/fixtures/iso-mixed-v1.json) supplies
[stage 38](../../prompts/38_iso-mixed-mode.md) with two independently
produced synthetic inputs. Its SHA-256 over UTF-8 with LF is
`df85d61dec79474ec25bc90fbabb46f4caa9f0d63ebf84165598b46ca34b4b94`.
The TEDS project supplies the original examples under [MIT](../../../LICENSE).
They cover raw Basic read and write, prefix inspection and ordinary page
packing and verification. No template body, registration, device capture,
editor exchange or codec result is claimed.

## Editions and scope

On 2027-01-01 PyMuPDF 1.27.2.2 opened both authorized local base editions.
The [IEEE edition](https://standards.ieee.org/ieee/1451.4/2168/) has a
14 December 2004 imprint. The [ISO edition](https://www.iso.org/standard/54368.html)
is the first edition dated 2010-05-15. Local, Drive and publisher checks
did not establish an applicable published amendment or correction.
Keep the [Cor 1 question](tdl-user-v1.md#source-and-limits) open.
The publications and their extracts remain private.

For each edition use 5.1.1–5.1.2, Tables 2–3 (printed pp. 11–12),
6.2.2 (p. 16), 6.3.1 Table 4 (p. 19), 6.5 Figure 7 and 6.5.1–2
(pp. 21–22), 7.2.1–2 and A.1 Table A.1 (p. 126). The project
[reader contract](../../reader-api.md#meaning-of-a-successful-inspection)
defines the stops and error coordinates. Under TEDS-D039 and D059,
retain each input's origin and compare it under both explicit tags.
The [stage 8 report](../prompt_8.md) records `25cdde35`. Its current
SHA-256 at `f909b4dc` is
`fbec9f6d8f78f23baa3a1df4748da54e3dcd2af87864fc1ce5c6a550b1afa5b0`.
All three referenced check digests matched. Recheck them when using
these inputs. Leave unpaired operations disabled.

## Independent reproduction

The IEEE calculation used 8426, 25936, 12, 22 and 4875770 followed
by selector 0 and ID 30. Sum the seven values multiplied by powers
of two with exponents 0, 14, 29, 34, 40, 64 and 66. Emit the low
octet first. The ten octets sum to 1137.

The separate ISO calculation used only the ISO publication and
5771, 14567, 19, 37 and 9136421 followed by selector 0 and ID 31.
Concatenate each value's binary digits low bit first in widths
14, 15, 5, 6, 24, 2 and 8. Append six zero backing bits and reverse
each group of eight digits before reading it as an octet. The sum
is 1075. Neither calculation used the library.

Both calculations reproduced both literals with Python 3.12.10.
For each page, prepend the negative sum modulo 256 (`8f` or `cd`)
and append 21 zero octets. Strip the first byte, read bit j from
octet floor(j/8) at weight 2^(j mod 8), and restore each field by
its local bit weights. All seven values matched on each page.
Reversing any one of the 256 bits on either page broke the zero sum.

## Expected results

- Decode the first eight octets to the five raw fields. Encoding the
  same fields writes exactly those octets and leaves any tail intact.
  A serial of 16777216 fails with `OutOfRange` at bit 40, index 4.
  Seven destination octets give `BufferTooSmall` with no coordinates.
- With ten backing octets, inspect at 64 bits for `BasicOnly` and
  at 74 for `StandardTemplate` with the stated ID. Set bit 64 and
  inspect at 66 for `OtherSelector` with selector 1. In each case
  the stop consumes exactly that limit. The six other limits in
  `truncated_prefix` give `Truncated` at the specified field start
  and index on the original input. With only nine backing octets,
  declaring 73 bits fails before inspection with no coordinates.
- Replace only the low 14 bits with 16, 17, 16381 or 16382. At 14
  bits the two outer values stop at `SpecialManufacturer`. The two
  inner values need a model and give `Truncated` at bit 14, index 1.
- Packing the 31 payload octets must reproduce the whole page and
  decoding must return those same 31 octets. Flip bit zero of the
  final octet. Expect `ChecksumMismatch` at bit 0, page 0. Prepend
  a valid page and expect bit 256, page 1. Preserve every output
  on failure, including the first payload of the two-page case.
