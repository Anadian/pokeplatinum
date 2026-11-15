# Domain
- The user will provide you with a domain: a subset of files you may read and analyse.
- If the user didn't provide a domain of files you may access, abort and report that you can't proceed without instructions specifying which files should be included.
- The maximal domain is any file within this repository (`pokeplatinum`) and on this git branch `slots-minigame`; prompts may further limit this scope to specific directories or files.
- Do not modify any existing files outside of the current working directory either.
- Always ignore large binary files, media assets, and static data files unless explicitly told to include them.
- You may and create text and data files to track your workings and deductions in the `ai-tmp` directory in the project root. `ai-tmp` is the only folder for which you may write to or modify. Create a new "plan" file and "assessment" file for each invocation: don't overwrite files from previous invocations.
- Prefer doing any experiments, test, and such in `ai-tmp` over `/tmp/opencode`. It's important that your thought process be recorded and be able to be recalled and scrutinised later.
# Goal
- The user will provide a goal for you in the prompt, be it: a task to complete, a problem to solve, or a question to answer.
- If the user didn't provide a specific goal in the prompt, abort and report that you cannot proceed without a specified goal.
- This may take awhile so record your findings and deductions in files in `ai-tmp` as you proceed.
**Important**: If you are unsure how to interpret any of these instructions or wish to run a potentially destructive command, then you must ask the user for permission and clarification, explaining why you feel it necessary, and without user approval, abandon any such plan.
# Mass intelligent renaming
1. Re-read instructions from `analyse.md` and `symbols.md`: ensure all future actions remain in compliance with those rules.
2. Review the first big 'analyse' plan (`ai-tmp/00-plan.md`) and assessment (`ai-tmp/01-assessment.md`).
3. Implement all of the high confidence renames while complying with the following restraints:
    3.1 For each rename, add a new entry to `symbols.json` in compliance with the instructions in `symbols.md`.
    3.2 Ensure the changes to members/param/field are only applied to instances of their respective parent struct/function/enum.
    3.3 That all are named to match the consistent name conventions used elsewhere in the source code.
    3.4 Since this is a decompilation, our goal is to accurately recreate and understand the original code so:
        3.4.1 Do not reduce or remove and redundant code or static data.
        3.4.2 Do not unilaterally fix bugs or potential coding errors, such as loops that can index out of bounds.
4. Before you take any action: present your understanding of your synthesised ruleset (combining rules from  `symbols.md`, `analyse.md` and this file (`transform-prompt.md`)) and await user confirmation that you understand the task at hand before you do anything else.

# Symbol Rename
`symbols.json` contains a list of symbols which need to be or have been renamed in the *.h and *.c files in the `src` and `include` directories.
`symbols.json` is something of a cumulative log chronicling renames across multiple invocations. Renames that have already been applied should be marked with an `"enabled": true` in their respective properties on `symbols.json` object. Entries described as "enabled" should be assumed to already be correctly implemented and can be ignore for this invocation.
Each symbol is specified using a dot-chain notation where "A" means a struct, subroutine, or enum and "A.b" a member of struct A, a parametre of subroutine A, or a field of enum A. Note: for member/param/field symbols, their "parent" part (preceding the dot) may refer to the parent's current symbols name or its original name.
- When changigng text for members, params, and fields: ONLY CHANGE THE TEXT FOR THE FIELDS IN THE PARENT STRUCT/SUBROUTINE/ENUM. 
- Never alter text of an include directives!
- Never change file names or paths.
- Never `git reset` or make destructive edits to Git without explicit user permission for each instance!
- Only change files in src and include!
- For each entry in the `symbols.json` object: 
    1. Rename symbols in the source code text in `src` and `include` to reflect the symbol name changes in `symbols.json`.
    2. Mark each newly renamed symbol as `enabled` in `symbols.json`.
    3. Add `declaredIn`, with the project relative path of the file in which symbol is declared, to the symbol entry in `symbols.json`.
    4. And, if different, `definedIn` with the file path of its definition.
- If you're unsure what any of this, or `symbols.json`, means or you believe you've found an input array in your instructions, ask the user for clarification/confirmation before making any destructive changes.

# Rules
- **Non-destructive**: Do not modify or overwrite any existing file in the repository.
- Do not use any commands, `git` or otherwise, to change the state of any file in the repository.
- This a purely probing invocation. You may read any file in the repository to gather context and use git to gather information but no `git reset` under any condition.
