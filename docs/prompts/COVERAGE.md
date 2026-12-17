# Implementation paths

| Stages | What they deliver |
| --- | --- |
| 1–8 | Existing API audit, evidence register, raw image and fault campaigns |
| 11–13 | Synthetic scalars, section traversal, Descriptor v1 and DecodedResult v1 |
| 9–10, 74–76, 14 | IEEE 1451.4-2004 source review, Basic, scalar, selector and runtime bindings and independent audit |
| 15–18 | Bridge 33, current 31, voltage 30 and review |
| 19–22 | Calibration table 40, polynomial 41, frequency response 42 and review |
| 23–24 | Host TDL parser and bounded descriptor compiler |
| 25–30 | Remaining 13 sensor templates and scoped catalogue audit |
| 31–34 | Extensions, exact size, lossless editing and 2004 codec audit |
| 35–44 | File and legacy formats, multi-node, ISO comparison, adapter and inspector |
| 45, 77, 46–55 | Shared envelope, 2024 topology and classes, other editions, ISO parity and projection |
| 56–61 | Consumers, external editors, firmware handoff and CI |
| 62–67 | Physical configurations, maintenance, evidence review and release readiness |

Stage 8 opens independent paths for storage, host tooling and additional editions.
The first bridge edit follows 14 → 15 → 32 → 33. A real memory read needs the
reviewed driver under 40. An editor or bench delay cannot hold up an unrelated
codec. The [coverage register](../../data/coverage.json) describes delivered
features. [Full coverage](FULL_COVERAGE.md) maps planned work to requirements.

## Additional prompts in execution order

| ID | Boundary |
| --- | --- |
| 73 | Historical draft evidence, independent of DS2430A |
| 68 | Host-tested multi-node adapter and coherent snapshot |
| 72 | DS2430A status and application-register provenance through a real driver |
| 69 | Owner-backed recovery and interrupted extension updates |
| 70 | Independent review of delivered adapters |
| 71 | Real PlatformIO package verification after native archive checks |

Stage 32 needs a verified sensor encode [handoff](HANDOFFS.md#template-evidence).
Stage 59 accepts a verified sensor or calibration branch for read or export.
Only edited re-import also needs stage 33. Stages 58 and 59
record editor evidence separately from physical setup. Qualifying one port
permits its own review in 66. A local review in 67 cannot substitute for CI.
