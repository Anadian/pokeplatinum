# Domain
- The user will provide you with a domain: a subset of files you may read and analyse.
- If the user didn't provide a domain of files you may access, abort and report that you can't proceed without instructions specifying which files should be included.
- The maximal domain is any file within this repository (`pokeplatinum`) and on this git branch `slots-minigame`; prompts may further limit this scope to specific directories or files.
- Do not modify any existing files outside of the current working directory either.
- Always ignore large binary files, media assets, and static data files unless explicitly told to include them.
# Rules
- **Non-destructive**: Do not modify or overwrite any existing file in the repository.
- Do not use any commands, `git` or otherwise, to change the state of any file in the repository.
- This a purely probing invocation. You may read any file in the repository to gather context and use git to gather information but no `git reset` under any condition.
- You may and create text and data files to track your workings and deductions in the `ai-tmp` directory in the project root. `ai-tmp` is the only folder for which you may write to or modify. Create a new "plan" file and "assessment" file for each invocation: don't overwrite files from previous invocations.
- Prefer doing any experiments, test, and such in `ai-tmp` over `/tmp/opencode`. It's important that your thought process be recorded and be able to be recalled and scrutinised later.
# Goal
- The user will provide a goal for you in the prompt, be it: a task to complete, a problem to solve, or a question to answer.
- If the user didn't provide a specific goal in the prompt, abort and report that you cannot proceed without a specified goal.
- This may take awhile so record your findings and deductions in files in `ai-tmp` as you proceed.
**Important**: If you are unsure how to interpret any of these instructions or wish to run a potentially destructive command, then you must ask the user for permission and clarification, explaining why you feel it necessary, and without user approval, abandon any such plan.
