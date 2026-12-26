# TEDS repository conventions

These instructions apply to the whole repository. `AGENTS.md` is the single
source of project guidance; `CLAUDE.md` imports it. Current user instructions
take precedence.

## CI and local verification

- Work with CI in mind from the start: inspect the relevant workflows and checks
  before implementation, reuse their commands, and keep changes compatible with
  their platforms, pinned dependencies, generated files and test registration.
- Run focused local checks for each change. Reserve remote CI dispatch and waiting
  for major changes: substantial behavior/API changes, cross-module integration,
  persistence/security changes, build/toolchain/dependency/workflow changes, and
  release or major integration milestones. Judge impact, not just diff size.
- Small documentation, comment, formatting and low-risk isolated edits need
  appropriate local verification, not a CI run after every commit or push. Batch
  related work before requesting CI; do not repeatedly dispatch unchanged suites.
- For major changes, use existing CI and verify the exact final commit through
  terminal results; dispatch it if needed. Fix confirmed failures without weakening
  checks. Report checks not run, blocked or failed honestly; never claim an older
  green run verifies a new commit. Honor required merge/release checks and existing
  hooks; do not change workflow triggers or bypass checks to avoid CI.
- Before tagging a release, check CI for every commit pushed for the release
  and for the exact commit to tag. Fix each failure at its cause without
  weakening checks, push the fix and tag only a commit whose complete CI run
  passed. After pushing the tag, confirm its own CI run passes. If a run fails
  before the release is published, fix it and move the unpublished tag to the
  fixed commit. Report each failed run with its cause and fixing commit.

For numbered stages, [VERIFICATION](docs/prompts/VERIFICATION.md) lists the
commands and the remote CI batching rules.

## Git workflow

- Before editing, inspect status, branch, HEAD, configured remote and upstream.
  Fetch and check incoming changes; fast-forward only when safe.
- Keep the whole promptset on its existing branch. Do not create a branch or
  worktree per prompt or agent unless the user asks.
- Assume concurrent agents. Preserve unrelated changes; never stash, discard,
  overwrite or commit them. A dirty worktree alone is not a blocker.
- After relevant checks pass, stage only your own files or hunks and commit
  scoped changes. Sync with the upstream when authorized.
- When using subagents, the lead owns shared contracts, integration and Git
  mutations. Assign disjoint write scopes or read-only reviews.
- Never force-push, tag or publish a release without explicit authorization.
  Report conflicts or unavailable access.
- Sibling repositories are read-only references. Inspect pinned clean sources;
  do not fetch into, edit, build, push to or dispatch CI on them. Put any
  needed separate clone outside this repository.

## Scope and navigation

- Work within the user's requested scope. Review or preparation alone does not
  start implementation, and one prompt does not authorize the whole sequence.
- Read README.md, docs/decisions.md, docs/requirements.md and the relevant
  format and architecture documents before making changes. Record significant
  design choices with stable decision IDs.
- The six preparation packages are [complete](docs/prompts/AUDIT.md).
  Start new runs with the numbered sequence in `docs/prompts`.
- Use [START_HERE](docs/prompts/START_HERE.md) and [COMMON](docs/prompts/COMMON.md)
  for numbered stages and [PROGRESS](docs/prompts/PROGRESS.md) for current
  evidence. The [SEQUENCE](docs/prompts/SEQUENCE.json) `prompts` array defines
  execution order; stage IDs stay stable. Check real evidence before resuming.
  A plan is not implemented behavior or a passing test.
- Run `python scripts/check_promptset.py` and `python scripts/test_check_promptset.py`
  when changing the plan.
- Prefer small, direct changes to existing owners. Add an abstraction only for
  a concrete current caller or test. No speculative frameworks, placeholder
  codecs or successful no-op implementations.
- Use short, precise engineering language. Deliver behavior, public API
  comments, relevant tests and affected documentation together.

## Workspace hygiene

- Keep local build, test and package output in ignored `build*/` directories.
  Reuse a matching build directory, or use a separate short one when the
  toolchain or configuration differs. Leave no other generated files in the checkout.
- Commands are written with `python`. On Windows the `python3` name can be a
  Store alias that fails; elsewhere use whichever name runs Python 3.
- Use `C:\esp\idf.cmd <version>` for native ESP-IDF builds on Windows, with the
  version the CI workflow pins and a short build folder, following the shared
  project instructions for isolated toolchains.
- `library.json` owns the version. `idf_component.yml` and README.md repeat it
  and the repository checker compares them.

## Project guidance

- TEDS is a portable data-format library. Keep memory commands in OneWireEEPROM,
  physical ownership in consumers and application calibration admission outside
  the codec. The optional storage adapter must not be a dependency of the core.
- Use explicit standard and edition selection. A ROM family, EEPROM capacity
  or a plausible field value cannot determine a TEDS edition. Preserve raw
  unknown records; never guess the length of an unsupported template.
- Use bounded C++17 operations with caller-owned buffers, checked arithmetic,
  explicit statuses, no required heap, exceptions, RTOS, GPIO or SDK types.
  Validate all input and capacity before modifying an output. Document output
  validity, truncation, precision loss, non-finite fields and cancellation.
- No arbitrary scripting or unbounded TDL interpretation on embedded targets.
  A host compiler for reviewed TDL definitions may produce bounded descriptors.
- Separate a mathematically valid checksum, structural validity, semantic
  validity, identity authentication, calibration suitability and conformance.
  Never imply one proves the others.
- Public tutorials are useful but not normative. For every codec feature record
  exact edition, clause/table, interpretation, tests and independent fixture.
  No invented normative statements or unlicensed template copying.
- Original code and notes use MIT. External publications and schema files
  retain their terms. Do not copy private firmware or restricted standards to
  this public repo. Pin reviewed dependencies and preserve notices.
- Run the repository checker, native tests and relevant consumer builds;
  distinguish actual checks, target builds, physical tests and independent
  interoperability. Do not create dummy tests or count self-roundtrip as
  independent evidence. No hardware claim from a host build.

## Standards and technical references

The owner authorizes agents to find, read and download standards and
specifications from the owner's accessible Google Drive, local files and
online sources without further approval. For internal project work, agents
may unpack, convert, OCR, annotate and compare copies and extract text,
tables, figures and technical facts. Preserve originals and follow source
terms. Keep restricted material and private links out of Git and uploads.

Verify the edition and amendments. Cite relevant clauses or tables in
original notes. Do not purchase material, bypass access controls or
redistribute restricted content. Record unavailable inputs and continue
independent work.

## Commit and pull request attribution

Credit human contributors for their work. Omit AI co-author trailers, AI-generated
signatures or sign-offs, generated-by footers, session links, and other AI
attribution from commit messages and pull request titles and descriptions.
