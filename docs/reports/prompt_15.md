# Prompt 15 — Implement bridge sensor template 33

| Field | Value |
| --- | --- |
| Stage | 15 |
| Status | PARTIAL |
| Revision | 8641239695b862a5f90c4b3adb0641d78b77728c |
| Outputs | `bridge-33` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

Manual checkpoint over the inspected base above. Reproduced the 2004 A.5
pp. 215–223 body with the [independent worksheet](../../tests/fixtures/bridge-33-v1.json).
The [single-body client](../../examples/host/bridge.cpp) uses the
[reviewed binding](prompt_14.md). The [tests](../../tests/test_bridge_33.cpp)
cover all combinations of physical selection, precision and bridge type.

## Review

Reviewed the stage 14 handoff, Table A.10, A.22 and A.5. Independent
checks confirmed the precision limits, exceptional codes, and the kg/m³
property for code 28. Reread the prompt against the integrated caller.
The code and tests require a committed candidate before recording member
evidence. Editor and hardware campaigns remain separate.

## Next action

Repeat local checks at the implementation commit. Record the six
directional handoffs and update the register and manifest together.
Remote CI is deferred by owner to promptset end.
