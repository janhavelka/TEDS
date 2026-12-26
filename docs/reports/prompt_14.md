# Prompt 14 — Audit the mixed-mode grammar and runtime

| Field | Value |
| --- | --- |
| Stage | 14 |
| Status | PARTIAL |
| Revision | 74f8fd73213dcf981917c602b31b19627319fec2 |
| Outputs | `audit-mixed-mode-core` |
| Checks | NOT RUN |
| Classes | None |

## Evidence

### Schema and runtime verdict

The [independent traversal](inputs/mixed-audit-v1.md) exercises the
common IEEE 1451.4-2004 bindings with two test definitions. The
[registered caller](../../tests/test_mixed_audit.cpp) compares results
against the previously calculated bytes. Final acceptance is pending.

## Review

Three parallel reviews examined the source, integrated behavior and
32-bit target. The working changes over `74f8fd73` repair first-error
ordering in Basic and text writes, scalar rounding on targets with an
unfused math library and Clang test portability.

## Next action

Repeat the local suites on the committed changes and pin the eight
reviewed producers. Refresh [stage 67](prompt_67.md) separately.
