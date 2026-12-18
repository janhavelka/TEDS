# Standards fact audit, 16 December 2026

Checked the facts in [7adfacf](https://github.com/janhavelka/TEDS/tree/7adfacf8781b) against licensed full texts held by the owner:
IEEE 1451.4-2004, ISO/IEC/IEEE 21451-4:2010, IEEE 1451.0-2007 and -2024,
ISO/IEC/IEEE 21450:2010, IEEE 1451.1-1999, 1451.1.6-2025, 1451.2-1997,
1451.3-2003, 1451.5-2007, 1451.7-2010, ISO/IEC/IEEE 21451-1, -2 and -7,
IEEE 21451-001-2017, IEEE 754-2019 and the 2004 IEEE 1451.4 TDL startup kit.
The texts stay outside the repository. This record gives locators and
paraphrases only. Printed page numbers are the same in IEEE 1451.4-2004 and
21451-4:2010.

Six parallel reviews covered the 1451.4 record format, Annex A templates,
the ISO comparison, 1451.0, the family catalogue and storage. The lead
rechecked every high-severity item against the text. The OpenAI auditor
was not used: it refuses ignored files that hold licensed material, and
that setting was left in place. The corrections were applied in a
separate change. [Status](#status) maps every open item to a decision, and
the [pre-promptset](prompts/pre/README.md) and the numbered stages implement
them.

## Summary

- The existing code computes Basic TEDS, page checksums and the
  application-register mapping correctly. One defect: the prefix inspector
  decodes Basic fields after a special node selector (TEDS-S001).
- Many documents call facts unknown, legacy or tutorial-derived when the
  normative text defines them: selector meanings, termination, Chr5, scalar
  rules, the application-register rule, every template layout.
- Five template facts in the repository are wrong or loose. They come from
  the public tutorial: Template 33 Case 0, Template 40, Template 41, the
  largest record and the calibration count minimum (S020–S024).
- ISO/IEC/IEEE 21451-4, 21450, 21451-1 and 21451-2 reprint the IEEE
  editions without a byte-level change. 21451-7 is a redraft.
- 1451.0-2007 and -2024 share the length and checksum envelope but not the
  TEDS identifier. Not every 1451.0 data block is a flat TLV run.

## Findings

Severity: **high** produces wrong bytes, wrong behaviour or a wrong
normative claim; **medium** is an unsupported or misleading claim or a
missing constraint; **low** is wording or a locator. Owner names the
[pre-promptset](prompts/pre/README.md) package or stage that should act.
[Status](#status) gives the result after the corrections.

### Code and existing behaviour

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S001 | high | [Prefix.cpp](../src/Prefix.cpp) decodes bits 14–63 as model, version and serial for every first value outside 17–16381 and reports 64 consumed bits. | The first 14 bits are a manufacturer or special use selector (6.3.1, Table 4, p. 18). 1 starts a Node-List, 2 free-form TEDS, 4 continuation of the previous node without its selector, 16383 skip the rest of the node. 10 and 14 are reserved by the beta format; 0, 3, 5–9, 11–13, 15–16 are future use. Only a manufacturer value is followed by the 50-bit Basic remainder (6.5, p. 20). | P1 |
| TEDS-S002 | medium | Prefix.cpp calls 16382 a reserved identity. | 16382 means a user-defined template added to a transducer that has a manufacturer's Basic TEDS (6.3.1). Figures 5–7 admit it as an image start. The text does not say where the Basic TEDS then is. | P1 |
| TEDS-S003 | medium | Any 8-bit ID after selector 0 is `StandardTemplate`. | Selector 0 means an IEEE template (6.5.1). Table A.1 (p. 126) defines IDs 25–43. The [tutorial](ieee1451-4.md#tutorial-discrepancies-resolved) mentions historical use of 0–24 but illustrates only 0, 1, 24 and 12 (Tables 20–23, pp. 18–19). | P1, P6 |
| TEDS-S004 | medium | The DS2430A helpers previously used draft terminology. | Normative: Basic TEDS shall occupy a one-time-programmable application register when the node has one; the first page checksum covers that register and the page (5.1.2, 6.2.2, pp. 11 and 16). A locked register means 1451.4 Basic TEDS; unlocked means not 1451.4. | P1, stage 36 |
| TEDS-S005 | low | The raw encoder accepts any 14-bit first value. | Writing 1, 2, 4 or 16383 creates a special node (Table 4). | Stage 10 |

### IEEE 1451.4 record format

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S010 | medium | [Memory budget](teds-memory-budget.md) and TEDS-A063 call the closing 2-bit selector and 1-bit extended selector an assumption. | A.2 (p. 127) makes them a required minimum, and 6.5 requires a 2-bit selector after every template. `T + 69` is normative. | P6 |
| TEDS-S011 | medium | [Baseline](format-baseline.md): selector values 1, 2 and extended selector 0 are publicly undocumented. | 6.5.1 (p. 21): 1 a template of the Basic manufacturer; 2 a new 14-bit owner selector, then that owner's template ID, with a validation code for user templates; 3 a 1-bit extended selector. Extended 1 is 7-bit ASCII user data in the remaining bits (Figure 7). Extended 0 is “free-form” in 6.5.1 and “Embedded Template” in 6.5 and Figure 7: a conflict in the text. | P6, stage 75 |
| TEDS-S012 | medium | Budgets report spare bits as free. | After extended selector 1, user data fills the remaining memory with no length or terminator (Figure 7, 6.5; 7.4.12.1). Spare bits are not free for a reader. | Stage 32 |
| TEDS-S013 | medium | Chr5 mapping pending (TEDS-Q003, Q012). | Table 9 (p. 35) defines 32 codes. Table 2 limits the Basic version letter to A–Z, but the Annex J example uses a space. | Stage 10 |
| TEDS-S014 | medium | Invalid values and endpoint rules unknown. | 7.4.5: all-ones means “not used” for UnInt and Date and NaN for ConRes, ConRelRes and Single; ConRes codes run to 2^b−2; ConRelRes is geometric; Single is IEEE 754; Date counts days from 1998-01-01; StringN and Bit_Digit are defined. Encoder rounding is not specified. | Stages 9, 74 |
| TEDS-S015 | medium | No rule for partial validity across templates. | 7.2.4: an error invalidates that template and all later ones; earlier templates stay valid. 7.4.13: equal tags in concatenated templates stay separate. | Stages 75–76 |
| TEDS-S016 | medium | Draft 0.9 serial width conflict open; detection only by provenance. | Annex I (informative, p. 378): draft 0.9 uses 12/16/5/6/25-bit fields; the tutorial's 24-bit serial is wrong. Draft and beta data are preceded by 64 ones or sit in an unlocked register; TDL version 0 is beta, 1 is 0.9, 2 is 2004 (Table 5). | Stage 73 |
| TEDS-S017 | medium | Compliance conditions open. | 4.3 defines three tiers and the designations “Uses Appended TEDS” and “Uses IEEE 1451.4 formatted data”. | Stage 9 |
| TEDS-S018 | low | “Chaining”, “successive templates”, “extended end selector”. | The standard says template concatenation (7.2.3), selector of descriptor, extended selector (6.5.1) and memory continued across nodes (Table 4). “Appended TEDS” is a TEDS not stored on the transducer (3.1). | P6 |
| TEDS-S019 | low | [Reader guide](reader-api.md) cites 6.4 for selectors; [clause map](ieee1451-4.md) maps storage helpers to 5.5–5.6. | Selectors are 6.5.1. Page and register rules are 5.1.1, 5.1.2, 6.2 and 6.2.2. The tutorial numbering is stale. | P6 |

Slips in the standard itself, present in both editions: Table 3 prints two
serial bit ranges wrongly (field labels are right); the A.2 worked example
matches no template; the Date note understates its range; Table 5 points
to Annex J instead of I; Align is ambiguous when already aligned. Do not
copy these into fixtures.

### Templates

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S020 | medium | Template 33 Case 0 range unresolved between the tutorial and FUTEK. | 11-bit ConRes from −1 in steps of 0.001 V/V (Table A.10, p. 153, and the A.5 listing), equal in 2010. FUTEK is right; the tutorial is wrong by 10³. | Stage 15 |
| TEDS-S021 | medium | Template 40 step cannot span 0–100 %. | The listing gives step 0.00153; the summary table rounds it to 0.0015 (A.18, p. 165). With the NaN code, codes 0–65534 reach 100.267 %. | Stage 19 |
| TEDS-S022 | medium | Template 41 ranges do not fit their widths. | The listing gives a 13-bit piece start in steps of 0.0123 and a 7-bit power of −32 to +31. The Annex B example prints a different tolerance and is not authoritative. | Stage 20 |
| TEDS-S023 | medium | Templates 26, 28, 29 and 43 need Annex A; 42 B is the largest record. | All four are defined (Tables A.3, A.5, A.6, A.21). Template 28 is variable-length with a String5 and an embedded 64-bit microphone identity: 116–355 bits. The largest single-sensor record is 424 bits, 53 bytes. | Stages 28–29 |
| TEDS-S024 | medium | Calibration counts 1–127, 1–255, 1–127. | The tables say “1 to N” but print minima for a count of 0, and StructArray reads any count (7.3.4). | Stages 19–21 |
| TEDS-S025 | medium | Stage 21 keeps magnitude and phase for Template 42. | Template 42 has frequency and amplitude only. Phase correction exists only in 25, 26 and 43. | Stage 21 |
| TEDS-S026 | medium | — | The kit file `Annex A Templates.tdl` adds a 15-bit field to Template 28 that neither edition has. All other templates match the 2004 listings. The kit has no licence beyond a disclaimer. | Stages 23–24 |
| TEDS-S027 | low | Stages 16, 28, 29 omit branches. | Template 31 units differ by branch (mA assigned, A stored). 26 and 43 have amplifier-only branches; 28 has a preamplifier-only branch. | Stages 16, 28–29 |
| TEDS-S028 | low | — | Undefined selector codes exist (physical measurand above 45, and others). | Stages 15–29 |

Template body lengths in bits, including the 8-bit ID and excluding Basic
TEDS and selectors, evaluated from the 2004 listings; 2010 is identical.
The repository and tutorial values match for every template they cover.

| ID | Min–max | ID | Min–max | ID | Min–max |
| --- | --- | --- | --- | --- | --- |
| 25 | 111–194 | 32 | 172–222 | 39 | 180–220 |
| 26 | 112–240 | 33 | 209–251 | 40 | 16–4715 |
| 27 | 104–193 | 34 | 217–259 | 41 | 17–1268132 |
| 28 | 116–355 | 35 | 237 | 42 | 15–4587 |
| 29 | 122 | 36 | 121 | 43 | 111–252 |
| 30 | 154–253 | 37 | 135–251 | | |
| 31 | 158–238 | 38 | 263 | | |

### Storage and nodes

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S030 | medium | Pages may be selected, partitioned or foreign; plans may start at a nonzero page. | TEDS starts at the first byte of the node's data memory, all data memory is checksummed in 32-byte pages and the remainder belongs to the TEDS (5.1.2, 6.2.2, 6.3.1). Partitions are a project profile, not 1451.4. | P4 plan, stages 32 and 39–41 |
| TEDS-S031 | medium | Stage 69 plans an on-media commit marker. | No clause permits data outside the template grammar. Page checksums cannot establish completion of a write (TEDS-D058). | P4 plan, stages 41–42 and 69 |
| TEDS-S032 | medium | Multi-node rules and a terminator are required. | Defined in 4.1, 4.2.2, 6.2–6.4 and Figures 5–6. There is no terminator; reading ends with the Node-List. The count field and the position of the list node's own data are ambiguous. | Stage 37 |
| TEDS-S033 | low | Application-register provisioning scope open. | A conforming image needs the irreversible lock (5.1.2). | P4 plan, stages 36 and 72 |
| TEDS-S034 | low | Class 1 is a shared connection; bridge fixture for Class 1. | Class 1 is sequential with reversed polarity and three topologies; Class 2 is separate with positive levels (8.1–8.5, Tables 17–20). The bridge is the Class 2 example. | Stages 62, 64 |
| TEDS-S035 | low | “URN” names a template registry identifier. | URN is the 64-bit node identity (3.1, 5.4). | P6 |
| TEDS-S036 | low | DS28E05 listed without a note. | The MMI uses standard speed only (8.5.1.3, Table 20). | P6 |
| TEDS-S037 | low | — | 9.2.7 and the informative Annex E list main memory before the application register, unlike 5.1.2. Keep the register first. | Stage 40 |

### Common functions (IEEE 1451.0)

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S040 | high | Stage 45: one bounded TLV cursor per record. | Text-based TEDS hold a directory and untagged language blocks located by offset (2024 6.9.2, Table 40; 2007 8.9.2). The Name TEDS can hold raw text. Manufacturer TEDS shall not be parsed. | P2, stages 45 and 77 |
| TEDS-S041 | high | TEDS-A007 and P2: one shared TLV framer for 45, 48 and 52. | Length, checksum and tuple rules are shared by 2007, 2024 and 1451.5. The TEDS identifier is 4 octets in 2007 (Table 41) and 1451.5, 5 octets in 2024 (Table 11). 1451.7 and 21451-7 are bit-packed. | P2 |
| TEDS-S042 | medium | 19 topics for 2024. | Table 72 (p. 239) defines access codes 1–17 and manufacturer codes 128–255. The topics lack Location and Title TEDS, code 11; “commands” is text-based. | Stage 47 |
| TEDS-S043 | medium | Edition differences described in general terms. | 2024 changes the identifier, the UUID (10 to 16 octets), TimeInstance (8 to 10 octets) and the TimeDuration encoding, and adds codes 16–17. A 2007 calibration interval is misread under 2024 without a length error. | Stages 45, 77, 46–48 |
| TEDS-S044 | medium | Required TEDS inventory left open. | Meta, TransducerChannel, Name and PHY are required (2024 5.6, 2007 5.5). The tables also mark EUAS required, while its clause calls it optional. | Stage 77 |
| TEDS-S045 | medium | Location is text with a coordinate system. | 2024 6.15 gives a binary layout without a coordinate system, while 5.6 keeps the text form. | Stage 47 |
| TEDS-S046 | medium | Security and time-sync metadata opaque. | 2024 6.14 and 6.16 define binary layouts; the informative annexes show XML. | Stage 47 |
| TEDS-S047 | medium | Independent vectors required. | The 2007 Annex O images are self-consistent, with checksum typos in the prose. The 2024 Annex Q images mix 2007 fields and cannot count as a 2024 pass. | Stages 77, 48 |
| TEDS-S048 | medium | Logical image = bytes after the container. | A 1451.0 image starts at the length field; channel number and the text flag for manufacturer TEDS come from the access, not the bytes. | P1, stage 45 |
| TEDS-S049 | medium | Stage 52 checks the common edition. | 1451.5 references only 1451.0-2007 and uses its 4-octet identifier; 2024 6.13 expects 5 octets. | Stage 52 |
| TEDS-S050 | low | Several table and subclause widths differ. | Follow the subclause types; the 2024 SubSum type and offset base also need a decision. | Stages 45, 77, 46–48 |

### Editions and catalogue

| ID | Sev | Repository | Standard | Owner |
| --- | --- | --- | --- | --- |
| TEDS-S060 | medium | ISO equivalence unverified; separate ISO codecs (stages 38, 49, 50). | 21451-4, 21450, 21451-1 and 21451-2 were prepared as the IEEE editions and adopted by fast track. Their bodies are the IEEE pages. 21451-4 only redates ISO/IEC 10646-1 (2002 to 2000) and adds a participants annex. | P2, stages 38, 49, 50 |
| TEDS-S061 | medium | Catalogue cannot list the 1451.4 references. | Clause 2 (pp. 2–3) lists ANSI X3.4-2000, IEEE 754-1985, IEEE 1451.1-1999, IEEE 1451.2-1997, ISO/IEC 10646-1 and the SI brochure, and applies approved revisions. | P6 |
| TEDS-S062 | medium | IEEE 1451.4-2004 published 2004-12-06. | The document prints approval 2004-03-25 and publication 2004-12-14. [P6](teds-standards-catalog.md#published-format-and-interface-baselines) distinguishes printed dates from IEEE History and ISO life cycle events. | P6 |
| TEDS-S063 | medium | 1451.5 PHY and radio records. | 1451.5 depends on 1451.0-2007 framing and has four radio profiles. | Stage 52 |
| TEDS-S064 | medium | Full texts not obtained (catalogue, sources, TEDS-Q008). | The owner now holds them. Record the access route without publishing the texts. | P6 |
| TEDS-S065 | low | 1451.7 superseded by 21451-7. | 21451-7 is a redraft with moved clauses and stale cross-references, not a reprint. Separate tags are justified. | Stage 53 |
| TEDS-S066 | low | Only 1451.2-1997 listed. | IEEE 21451-001 cites draft P1451.2 serial point-to-point work. | P6 |
| TEDS-S067 | low | 1451.1.6 carries TEDS; 21451-001 is signal treatment. | 1451.1.6 carries 1451.0-2024 TEDS, but its D-OP form is not a TEDS image. 21451-001 defines a TADS that is not a TEDS. | P6 |
| TEDS-S068 | low | Projects in the history table. | 1451.0-2024 calls several projects “IEEE Std”; that is not evidence of publication. | P6 |

## Status

Fixed means the code follows the standard, or the documents and stage
prompts now state the normative fact with its locator. A recorded fact is
source evidence, not an implemented codec or a passing test.

P2 assigned S040–S041 to the shared envelope in 45 and class-specific
work starting in 77. Stages 38, 49 and 50 require S060 paired vectors
under D059. Codec implementations and parity results remain pending.

[P4](reports/pre/P4.md) aligned the whole-memory profile (S030), recovery
without a marker (S031) and read-only register evidence (S004, S033, S037).
The numbered stages still own zero fill, driver integration and recovery
tests. Neither the core nor the adapter may expose a lock operation.

The [pre-promptset recheck](audit-2026-12-16.md#recheck-of-the-pre-promptset)
refines S031 with D058 and S060 with D059. A checksum cannot prove transaction
completion, and 21451-1 has no codec. For S042 the [2024 inventory](../data/records-1451-0-2024.json)
and checker now distinguish Location and Title from Geographic Location.

[P6](reports/pre/P6.md) checked publisher date labels separately from
the printed dates in S062. The catalogue already implements the D048
watchlist and exclusions (S066–S068). Stage 73 owns the missing draft
definitions and independent examples (S003, S016). Stage 75 owns the
selector binding (S011, D028).

| Status | Findings |
| --- | --- |
| Fixed in code | S001: special first values stop at bit 14 (TEDS-D025). P1 flags out-of-range IDs (S003, D041) and names both application-register helpers explicitly (S004, D037). |
| Fixed in documents and prompts | S003, S005, S010, S012, S013, S015–S023, S025–S028, S030–S031, S033–S037, S040, S042, S043, S047, S049, S061–S068 |
| Decided, implementation pending | S002 (TEDS-D027); S004 lock evidence (D037); S011 (D028); S012 fill (D029); S014 (D031); S024 (D033); S028 (D032); S030 (D036); S031 (D038 and D058); S032 (D035); S033 (D037); S034 fixture (D040); S041 (D042); S044 (D044); S045, S046 (D045); S048 companion structure at the first 1451.0 entry point (P1 documented D043); S047 (D047); S050 (D046); S060 (D039) |

Found while applying the corrections: Table A.5 prints 350 bits as the
Template 28 maximum, while its listing allows 355 (the listing governs,
TEDS-D026); the 1451.0 Name TEDS field types differ between Table 44 and
6.11.2 (TEDS-D046); 1451.1.6 contradicts itself on headers in C-OP text
TEDS (6.4.10 and 7.3.5; out of scope, TEDS-D048). The decisions TEDS-D026
to D057 are engineering defaults chosen at the owner's request; the
pre-promptset and the numbered stages implement them.

## Confirmed

Basic TEDS widths, order, offsets and LSB-first order (5.1.1, Tables 2–3);
ordinary manufacturer range 17–16381; both Basic fixtures; the page
checksum (6.2.2); the application-register mapping as 39 logical bytes;
IDs 25–43 with their names and sensor/calibration split (Table A.1);
the 12 tutorial template maxima; annex status; publication dates other
than S062; role classification and the 11 `Edition` tags; the 1451.0
length and checksum envelope and the absence of a maximum size.

## Questions answered

| Question | Answer |
| --- | --- |
| TEDS-Q001 | Texts held; ISO equal to IEEE (S060); references in S061. Errata not checked. |
| TEDS-Q002 | Annex A and Clause 7 available (S020–S028). |
| TEDS-Q003 | Chr5, special values, node selectors and termination (S001, S011, S013, S032). |
| TEDS-Q008 | Texts held; schema licence and errata remain. |
| TEDS-Q010 | Termination and per-template sizes answered; 1451.0 has no maximum. |
| TEDS-Q012 | Chr5, scalar rules, Template 33/40/41 and draft 0.9 Basic widths answered. Encoder rounding is unspecified. Draft template mappings remain open under [Q014](open-questions.md). |
| TEDS-Q013 | Roles and tiers in 4.3 and 9.4 (S017). |
| TEDS-A062–A065 | Answered by S020, S010–S011, S003 and S018/S061. |

## Not checked

IEEE and ISO catalogue statuses, errata and corrigenda (no web check);
device datasheets and MMF AN11E; rendered symbols in the ISO PDFs; the
1451.2-1997 text layer, which is unreadable; field semantics of 1451.0
beyond types and sizes.
