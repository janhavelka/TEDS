# 64 — Qualify Class 1 switching and identity isolation

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [40](40_onewire-read.md), [80](80_audit-rehearsal.md).
Produces: `hil-class-one`.
Consumes: `onewire-read`, `bench-freeze`.

## Objective and boundaries

Evaluate a Class 1 binding separately from the Class 2 port and the portable format library.

[Requirements](FULL_COVERAGE.md) · TEDS-R011, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R022

## Source audit

Require a reviewed board-specific analog and digital switching design, documented operating
limits and an approved fixture. Inspect the selected edition's Class 1 requirements. IEEE
1451.4-2004 defines them in 8.1.2.1, 8.2.1, 8.3.1 and 8.4.1 with Tables 17, 19 and 20.
Class 1 carries the analog signal and TEDS data sequentially on one connection, enters
Digital Mode by reversing the supply polarity, uses inverted logic (0 V = 0, −5 V = 1) with
a current-limited supply and has three topologies: shared signal, shared power and shared
return wire (Figures 10–12). The standard's bridge example is Class 2, not Class 1
(Figure 14; TEDS-S034).

Use the constant-current configuration from
[78](78_bench-runner.md) in `examples/onewire-bench/` with the reviewed
[bench firmware](SILICON.md#bench-firmware) and `TEDS::onewire` (TEDS-D056).
Record the OneWireEEPROM tag and resolved
commit with stage 40 read, cancellation and bus-release tests for the selected
profile. Keep polarity switching with the port owner.

## Attended observations

Use this case only inside the [manual campaign](HIL.md). Verify the
frozen build and prior rehearsals from [80](80_audit-rehearsal.md).
Carry out only the approved measurements and retain the original captures.
End live access before any rework or new build.

- Require stage 40's read binding plus independently established fixture identity,
  ROM association and reference capture for the constant-current node. Compare raw
  bytes first. Never infer a template from wiring. Any decoded claim requires the
  matching implementation and [decode handoff](HANDOFFS.md#template-evidence).
  The Class 2 bridge codec from 15 is unnecessary for the raw Class 1 campaign.
  For a node with an application register also require stage 72 and
  `driver-register` at the same commit; otherwise record the fixture as unsupported.
  Bind 72 and 36 in the [campaign inputs](../reports/index.md#campaign-inputs).
  Where the design uses diode steering, check the terminating pulldown (8.3.1).
  Withhold measurement readiness until the documented safe state is confirmed.
- Keep switching, timing, power and analog settling with the port owner. Observe entry to
  digital mode, read the expected identity and verify return to the documented measurement
  state. Capture interrupted-operation cleanup using approved methods.
- Record electrical evidence independently from the decoder output. Rely on stage 78 failure
  injection for cases that would put equipment at risk.
- Use a named reader and an independently known constant-current node (Figure 10) as the
  Class 1 fixture, and state the topology it uses (TEDS-D040). State the applicable
  electrical clauses and measure each transition against their limits. Label unqualified
  experimental bindings explicitly. Keep the two-editor product gate separate.

## Verification and exit criteria

Compare against an independent reader and confirm stale results never cross a switch or
reconnection. Missing electrical observations leave the specific binding unqualified.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Confirm fixture, action, scope and prior authorization before touching hardware. Record tool,
board and firmware revisions. Keep [bench evidence](SILICON.md#bench-firmware) separate from simulations.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_64.md` with the tested revision, source references,
delivered `hil-class-one` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Retain the per-case result for the [campaign review](HIL.md#evidence-and-independent-review).
