# 62 — Qualify Class 2 reading on a separate memory line

Apply [COMMON.md](COMMON.md) and root [AGENTS.md](../../AGENTS.md). Phase: **Hardware qualification**. Type: **physical**.
Prerequisites: [15](15_bridge-33.md), [40](40_onewire-read.md), [80](80_audit-rehearsal.md).
Produces: `hil-class-two`.
Consumes: `bridge-33`, `onewire-read`, `bench-freeze`.

## Objective and boundaries

Compare the selected separate-line fixture with an independently known bridge record. Assess
Class 2 electrical requirements separately from device and record identity.

[Requirements](FULL_COVERAGE.md) · TEDS-R004, TEDS-R011, TEDS-R013, TEDS-R014, TEDS-R015, TEDS-R022

## Source audit

Require an identified, authorized fixture, exact driver and codec revisions, reviewed
electrical setup and independent bridge image. Check docs/verification.md and the actual
reader interface. IEEE 1451.4-2004 defines Class 2 in 8.1.2.2, 8.3.2 and 8.4.2: a
separate data connection that may share a return, positive logic (0 V = 0, +5 V = 1), a
current-limited logic supply and the Class 1 timing (8.5, Tables 18–20). Figure 14 shows
the resistive bridge sensor as the Class 2 example (TEDS-S034), and the bridge node is the
Class 2 fixture (TEDS-D040).

Use the separate-line bridge configuration from
[78](78_bench-runner.md) in `examples/onewire-bench/` with the reviewed
[bench firmware](SILICON.md#bench-firmware) and `TEDS::onewire` (TEDS-D056).
Record the OneWireEEPROM tag and resolved
commit with stage 40 tests for ROM selection, ordinary reads and replacement
on the selected profile.

## Attended observations

Use this case only inside the [manual campaign](HIL.md). Verify the
frozen build and prior rehearsals from [80](80_audit-rehearsal.md).
Carry out only the approved measurements and retain the original captures.
End live access before any rework or new build.

- Record board and reader versions, memory profile, cable, supply and generation. Read both
  first-choice geometries where available. Compare the physical data, logical image and
  decoded fields with an independently prepared expectation. Record the
  bridge decode row and a [decode handoff](HANDOFFS.md#template-evidence)
  for each additional template and branch used.
- Exercise disconnect and replacement on a suitable bench. Confirm observation sends no
  programming command and never changes calibration or excitation. Use redacted public
  records.
- Use one permitted, independently known fixture and a named reference reader. Check
  association against independent bench records. Check the stage 78 replay of swapped
  sensors and duplicated identities. A matching ROM, CRC and checksum cannot prove authenticity or grant
  calibration admission. Require reviewed normative electrical clauses and measurements for
  Class 2 claims. Observe the analog signal during digital traffic, since Class 2 provides
  both at once. A 3.3 V bus or a programming bypass outside the cited levels and current
  limit yields setup-specific read evidence only. Leave the two-editor product gate with
  58–59.

## Verification and exit criteria

Verify the stage 78 results for wrong profile, corrupt page and replacement
against the safe observations available. Report each combination independently and retain any missing physical
coverage.

Apply [verification](VERIFICATION.md) to the changed paths. Record every unavailable
check with its exact missing input and a reproducible way to resume.

## Documentation and delegation

Confirm fixture, action, scope and prior authorization before touching hardware. Record tool,
board and firmware revisions. Keep [bench evidence](SILICON.md#bench-firmware) separate from simulations.
Follow [conventions](CONVENTIONS.md), [engineering](ENGINEERING.md), the
[source map](SOURCE_MAP.md) and [review guidance](DELEGATION.md).

## Checkpoint and report

Write `docs/reports/prompt_62.md` with the tested revision, source references,
delivered `hil-class-two` artifacts, checks and remaining evidence.
Update the [report index](../reports/index.md) and [progress](PROGRESS.md).
Retain the per-case result for the [campaign review](HIL.md#evidence-and-independent-review).
