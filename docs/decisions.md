# Decision register

Date: 2026-12-15. Accepted direction is not an implemented or qualified feature.
Preserve decision IDs and explicitly refine them when needed.

| ID | Status | Decision |
| --- | --- | --- |
| TEDS-D001 | Accepted | Use the independent public repository/package TEDS, C++ namespace teds, public header TEDS/TEDS.h. |
| TEDS-D002 | Accepted | Separate data formats from chip protocol. OneWireEEPROM is optional via a separately selected adapter; no mandatory dependency in either portable core. |
| TEDS-D003 | Accepted | Implement complete IEEE 1451.4 mixed-mode TEDS as the first format objective, including the 19 IDs in Table 2 of the IEEE tutorial, selectors, calibration, user and manufacturer content. Track ISO/IEC/IEEE 21451-4:2010 and confirm normative equivalence before claiming it. |
| TEDS-D004 | Accepted | Support offline/virtual records, Class 1, Class 2 and multi-node arrangements as distinct evidence targets. Initial physical consumer direction is Class 2. |
| TEDS-D005 | Accepted | Plan separate versioned codecs for IEEE 1451.0-2007 and 1451.0-2024, other published TEDS formats and legacy dialects; do not imply that network services are part of a data parser. |
| TEDS-D006 | Accepted | Preserve raw image, source format and unknown content. Require sufficient knowledge to continue beyond unknown boundaries and to edit without data loss. |
| TEDS-D007 | Accepted | Bit-level capacity planning must precede writing. Separate logical bits, rounded bytes, physical page/checksum overhead, OTP and multi-node arrangements. Neither 128 B nor 512 B is a global codec limit. |
| TEDS-D008 | Accepted | Separate transducer Basic TEDS identity, chip ROM ID, firmware port/channel and network address. Do not assign arbitrary production manufacturer IDs. |
| TEDS-D009 | Accepted | Calibration metadata and standard field semantics are codec responsibilities; actual calibration admission, supply changes, permissions and safe configuration boundaries belong to consumer firmware. |
| TEDS-D010 | Accepted | C++17, portable caller-owned buffers, bounded operations, static optional feature selection, no required heap/exceptions or Arduino/ESP-IDF types in core. |
| TEDS-D011 | Accepted | Retain complete standard/template scope but defer bit-exact codec claims until full normative texts and permitted definitions are available. Public research calculations are provisional evidence. |
| TEDS-D012 | Accepted | Implement independent offline foundations first: LSB-first bits, raw Basic fields, additive checksums, explicitly selected page/legacy mapping and capacity planning. Raw decoding is not semantic validation. |
| TEDS-D013 | Accepted | Provide native CMake, core-only ESP-IDF component and PlatformIO package; pin actual target/consumer revisions only when adopted and tested. |
| TEDS-D014 | Adopted convention | Use MIT for original project code and notes, consistent with OneWireEEPROM. Keep external documents and normative material under their original terms. |
| TEDS-D015 | Accepted | Require independently produced images and named reader versions; separate source review, host tests, embedded builds, physical qualification and standard conformance. |
| TEDS-D016 | Proposed | Begin template work with bridge (33), current loop (31), voltage (30), then calibration (40–42) and all remaining templates. Do not limit the final library to that consumer subset. |
| TEDS-D017 | Accepted | Use the publication map as the scope baseline. Give each format edition its own project tag. Keep companion services, proposals and product selection out of the byte parser. |
| TEDS-D018 | Accepted | Add a synchronous read-only source for a single bounded region. Separate transfer errors from mapping and interpretation. A source change aborts the capture. The owner enforces consistency. |
| TEDS-D019 | Accepted | Accept a partial raw prefix for diagnostic inspection. Stop at special IDs, unresolved selectors or the first template ID. Never derive calibration or record completeness from that prefix. |
| TEDS-D020 | Accepted | Refine D013 with one CMake source list and four tested host consumer configurations. Keep component registration, PlatformIO and installation optional and independently verifiable. |
| TEDS-D021 | Accepted | Use Table 2 as a baseline inventory. Track additional registrations separately and use the exact edition for normative claims. |
| TEDS-D022 | Accepted | Allow an explicit bit boundary. Preserve padding, unknown fields and the original dump. Reject overlapping multi-page transformations. |
| TEDS-D023 | Accepted | Offer an optional source check before reading and after each complete transfer. The owner still verifies freshness at admission. |
| TEDS-D024 | Accepted | Count free bytes, residual bits and required physical bytes separately. Construct offline pages from whole blocks without a fill or programming policy. |
| TEDS-D025 | Accepted | Refine D019: read the first 14 bits as the manufacturer or special use selector (IEEE 1451.4-2004, 6.3.1, Table 4). Outside 17–16381, stop at bit 14 and publish only that value. Treat 16382 the same way until its layout is reviewed. |

See [requirements](requirements.md), [roadmap](roadmap.md), [coverage register](../data/coverage.json) and [standards process](standards-and-conformance.md).
