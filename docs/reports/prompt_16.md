# Prompt 16 — Implement current-loop sensor template 31

| Field | Value |
| --- | --- |
| Stage | 16 |
| Status | PARTIAL |
| Revision | bfaf3daa3a1b0bc7b81059204e9aa89f0015fa61 |
| Outputs | `current-loop-31` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

Started with [14](prompt_14.md) and IEEE 1451.4-2004 Table A.8,
A.5 pp. 199–207 and A.22. The [worksheet](../../tests/fixtures/current-loop-31-v1.json)
covers both spans and both supplies. No verified handoffs yet.

## Review

Independent reconstructions agree on 150, 166, 214 and 230 body bits.
The one-bit external type admits DC and bipolar DC only.

## Next action

Verify the implementation commit, installed clients and packages. Record
review findings and branch evidence before changing the ID status.
