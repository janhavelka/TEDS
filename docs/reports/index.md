# Stage reports

Use one row per started stage, in [sequence](../prompts/SEQUENCE.json) order.
Update the existing row on resume. Include blocked and owner-closed stages.
Keep unstarted stages in [progress](../prompts/PROGRESS.md) only.

| Stage | Report | Revision | Status |
| --- | --- | --- | --- |

## Checkpoint format

Replace `N` with the numeric ID, `TITLE` with the exact sequence title and
`SHA` with the full 40-character lowercase hexadecimal commit ID. Use the
tested revision when available. If the change is still uncommitted, use the
inspected base commit and identify the tested diff in the evidence. Never
invent a future hash. Use the same revision and status in the report and index.

Add this row to the table above. Use the current status in place of `STATUS`.

~~~text
| N | [report](prompt_N.md) | SHA | STATUS |
~~~

Keep the first two cells of the stage's progress row unchanged. Its third
cell is exactly `NOT_STARTED` before work. Once started, use the following
form with `PARTIAL`, `BLOCKED`, `COMPLETE` or `CLOSED` in place of `STATUS`.

~~~text
STATUS [report](../reports/prompt_N.md)
~~~

Create `docs/reports/prompt_N.md` and add it to `library.json` under
`export.include`. Start the file with the heading below. List all declared
`produces` IDs in sequence order, each in backticks and separated by a comma
and space. Use only one ID if there is only one output. Describe missing
outputs in the body. Use `PASS`, `FAIL`, `BLOCKED` or `NOT RUN` for `RESULT`.
A `COMPLETE` stage requires `PASS` for its assigned checks and evidence.

~~~markdown
# Prompt N — TITLE

| Field | Value |
| --- | --- |
| Stage | N |
| Status | STATUS |
| Revision | SHA |
| Outputs | `first-output`, `second-output` |
| Checks | RESULT |

## Evidence

Describe the actual scope, changed files, consumed and produced artifacts,
paths, revisions and limitations. Identify any selected alternative.
Cite primary sources, permissions, tool versions, executed commands, named
test cases, results and any unavailable checks. Record CI links and the
tested SHA where applicable. Distinguish the base from uncommitted changes.

## Review

Record the full prompt reread, review scopes, inspected revisions, findings,
decisions, fixes and retests. State which evidence remains unverified.

## Next action

Name the next integration owner and retests, or the exact missing input and
resumption step. State remaining qualification limits and any unsynced work.
~~~

Replace all instructional text with actual evidence. Keep each section
nonempty. For an immediate blocker, state what was inspected and what could
not be reviewed. For `CLOSED` append the following section with the explicit
owner decision. Keep unexecuted checks visible.

~~~markdown
## Owner decision

Record the owner instruction, date, scope retired and remaining work.
~~~

Retain dated earlier evidence under the relevant sections on resume. Keep a
single current metadata table. Follow [COMMON](../prompts/COMMON.md) for
reopening and [verification](../prompts/VERIFICATION.md) for exact CI results.

## Template handoffs

In `## Evidence` use one `~~~template-handoffs` block containing a nonempty
JSON array for [verified template work](../prompts/HANDOFFS.md#template-evidence).
Each producer publishes one object per template, branch and direction.
A consumer copies the exact objects it uses. Omit the block for raw-only work.
The following shows one row with placeholders. Replace them with actual evidence.

````text
~~~template-handoffs
[
  {"template":32, "branch":"case-0", "direction":"encode", "producer":25,
   "revision":"SHA", "fixture":"tests/path-to-test", "sha256":"DIGEST"}
]
~~~
````

Use a stable branch key, `decode` or `encode`, the producer report's full
revision and a nonempty file under `tests/` or `data/fixtures/` with its
lowercase SHA-256 over the exact bytes. For a restricted fixture reference
the permitted test or evidence recipe. Document independent provenance and
actual assertions separately. The manifest's `evidence` is the repository
path `docs/reports/prompt_N.md` for that producer. A partial group's `PASS`
covers only the listed members. List unresolved members separately.

Only for edited re-import in stage 59, add `editor_revision` to the selected
encode object with the completed stage 33 SHA and include the corresponding
decode object. Record raw import, export and edited re-import verdicts separately.
Move withdrawn rows to dated prose when reopening a stage.
