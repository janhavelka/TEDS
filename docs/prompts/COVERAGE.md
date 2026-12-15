# Implementation paths

| Stages | What they deliver |
| --- | --- |
| 1–8 | Existing API audit, evidence register, raw image and fault campaigns |
| 9–14 | IEEE 1451.4-2004 grammar, Basic, scalar, selector and descriptor runtime |
| 15–18 | Bridge 33, current 31, voltage 30 and review |
| 19–22 | Calibration table 40, polynomial 41, frequency response 42 and review |
| 23–24 | Host TDL parser and bounded descriptor compiler |
| 25–30 | Remaining 13 sensor templates and catalogue audit |
| 31–34 | Extensions, exact size, lossless editing and 2004 codec audit |
| 35–44 | File and legacy formats, multi-node, ISO comparison, adapter and inspector |
| 45–55 | IEEE 1451.0 editions, other dialects, ISO adoptions and projection |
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

Stage 32 can begin with any supported sensor template. Stages 58 and 59
record editor evidence separately from physical setup. Qualifying one port
permits its own review in 66. A local review in 67 cannot substitute for CI.
