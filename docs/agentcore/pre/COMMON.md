# Common rules for this prompt set

Each numbered prompt in this folder is one stage. AgentCore runs one stage per
agent session and checks the result before it starts the next one.

- Read the stage prompt in full before editing anything.
- Do the work, run the checks the prompt asks for and fix what fails.
- Write the result to `docs/agentcore/pre/reports/prompt_<id>.md`: what changed, each check
  you ran with its result, and anything left open.
- Update only this stage's row in `PROGRESS.md`:
  - `COMPLETE` when the work is done and its checks pass;
  - `PARTIAL` when work remains, with the next step in the report;
  - `BLOCKED` when something outside the repository is needed, with what it is.
- Do not edit `SEQUENCE.json`, this file, other prompts or
  `docs/agentcore/pre/check_promptset.py`.
- Do not commit or push. AgentCore handles Git.
