# Prompt 17 — Implement voltage-output sensor template 30

| Field | Value |
| --- | --- |
| Stage | 17 |
| Status | PARTIAL |
| Revision | bd87d212ddf016eae208c2ac2ed413dac10d22c7 |
| Outputs | `voltage-30` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

Started with [14](prompt_14.md), IEEE 1451.4-2004 Table A.7 and A.5
pp. 191–199. The independent [worksheet](../../tests/fixtures/voltage-30-v1.json)
covers all four precisions. No verified handoffs yet.

## Review

Independent calculations agree on 146, 168 or 210 body bits, plus
35 bits when excitation is present. The listing gives −20.48 V and
0.02 V steps for case 2.

## Next action

Verify the implementation revision, negative cases, selected and omitted
clients and packages before recording the branch and direction handoffs.
