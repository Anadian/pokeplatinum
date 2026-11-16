# Global Rules
- Do not modify git state under any circumstance.
- Absolutely no `git reset` for any reason.
- Only read the files you're permitted to via the `Domain` section rules.
- **Important**: If you are unsure how to interpret any of these instructions or wish to run a potentially destructive command, then you must ask the user for permission and clarification, explaining why you feel it necessary, and without user approval, abandon any such plan.

## Operation
- The user will provide an operation to be performed.
- An operation may comprise several smaller actions and commands or even other operations and may be destructive or non-destructive.
- Rules for each operation are defined in their own section below. These per-operation rules are to be added to these Global Rules to create an active synthesised ruleset for this invocation.

## Domain
- The user will provide you with a domain: a subset specifying files you can read and, if running a destructive operation, another subset of files you may write.
- If the user didn't provide a domain of files you may access, abort and report that you can't proceed without instructions specifying which files should be included.
- The maximal domain is any file within this repository (`pokeplatinum`) and on this git branch `slots-minigame`; prompts will further limit this scope to specific directories or files.
- Do not modify any existing files outside of the current working directory either.
- Always ignore large binary files, media assets, and static data files unless explicitly told to include them.
- You may create text and data files to track your workings and deductions in the `ai-tmp` directory in the project root. `ai-tmp` is the only folder you may write to or modify. Create a new "plan" file and "assessment" file for each invocation: don't overwrite files from previous invocations.
- Prefer doing any experiments, tests, and such in `ai-tmp` over `/tmp/opencode`. It's important that your thought process be recorded and be able to be recalled and scrutinised later.

## Goal
- The user will provide a goal for you in the prompt, be it a task to complete, a problem to solve, or a question to answer.
- If the user didn't provide a specific goal in the prompt, abort and report that you cannot proceed without a specified goal.
- This may take a while, so record your findings and deductions in files in `ai-tmp` as you proceed.

## Non-destructive
- Any operation may be tagged as non-destructive, either in the prompt at runtime, or innately in the operation's rules.
- A non-destructive operation means you may not modify or overwrite any existing file.
- Do not use any commands, `git` or otherwise, to change the state of any file outside of `ai-tmp` "thinking" files and possibly another data source which may be added to if given explicit permission.
- This is a purely probing invocation. You may read any file in the repository to gather context and use git to gather information, but no `git reset` under any condition.

## Timestamp
- Whenever asked to add a timestamp, the perfered format is a ISO-8601 and RFC-3339 compatible "datetime" string in UTC (zulu) timezone.
- For example: Unix epoch would be `1970-01-01T00:00:00Z`.
- If the timestamp is going to appear in a filepath or URL, replace the ':'s with '-'s for a URL-safe variant: e.g. `1970-01-01T00-00-00Z`.

# Operations
## Analyse
- A strictly **non-destructive** operation.
- You'll be given a set of files to inspect and a phenomenon to investigate.
- Your goal is to gather context and make deductions about the code to discover why things are behaving the way they are and how to best change them.
- In doing so, you'll make a new "plan" file and "assessment" file in `ai-tmp`.
- These reports are used to provide insight for future operations on the code base, whether they be enacted by humans or an LLM agent. 
- This operation MAY take a long time, so diligently write your thinking to disk in `ai-tmp`.

## Symbol Rename
- This is a constrained destructive operation.
- `symbols.json` contains a list of symbols which need to be or have been renamed in the *.h and *.c files in the `src` and `include` directories.
- `symbols.json` is something of a cumulative log chronicling renames across multiple invocations. Renames that have already been applied should be marked with an `"enabled": true` in their respective properties on the `symbols.json` object. Entries described as "enabled" should be assumed to already be correctly implemented and can be ignored for this invocation.
- Each symbol is specified using a dot-chain notation where "A" means a struct, subroutine, or enum and "A.b" a member of struct A, a parametre of subroutine A, or a field of enum A. Note: for member/param/field symbols, their "parent" part (preceding the dot) may refer to the parent's current symbol's name or its original name.
- When changing text for members, params, and fields: ONLY CHANGE THE TEXT FOR THE FIELDS IN THE PARENT STRUCT/SUBROUTINE/ENUM. 
- Never alter the text of an include directive!
- Never change file names or paths.
- Only change files in src and include!
- For each entry in the `symbols.json` object: 
    1. Rename symbols in the source code text in `src` and `include` to reflect the symbol name changes in `symbols.json`.
    2. Mark each newly renamed symbol as `enabled` in `symbols.json`.
    3. Add `declaredIn`, with the project-relative path of the file in which the symbol is declared, to the symbol entry in `symbols.json`.
    4. And, if different, `definedIn` with the file path of its definition.
- This is generally a short and simple operation, so bookkeeping in `ai-tmp` isn't necessary.
- If you're unsure what any of this, or `symbols.json`, means or you believe you've found an input error in your instructions, ask the user for clarification/confirmation before making any destructive changes.

## Transform
- This is a destructive operation.
- You'll be told to transform and modify a set of files (per `Domain`) based on a subset of info from a report produced by a previous `Analyse` operation.
- DO NOT merge redundant enums or structs or unilaterally fix bugs or errors in the code itself: this is a decompilation project, our grand goal is to accurately recreate the source code, warts and all.
- You may run make check but do not modify any build files, libraries, subprojects, config, or build artifacts directly.
- The prompt may specify a limited subset of changes prescribed by the `Analyse` report, such as only implementing "high-confidence" changes.
- This will most likely involve renaming symbols per the instructions specified in the `Symbol Rename` section.
- Due to the sensitive and destructive nature of this, stating clearly what actions you plan to take, ensuring that git is in a clean state (all changes committed), and awaiting user confirmation before any action is taken is a necessity.
- Before you take any action: present your understanding of your synthesised ruleset (combining rules from `symbols.md`, `analyse.md` and this file (`transform-prompt.md`)) and await user confirmation that you understand the task at hand before you do anything else.

## Logging
- This is a destructive operation but, along with renames, shouldn't actually alter the functionality of any code.
- You will be asked to add or remove logging (via the macros defined in `include/cno_debug.h`) to functions depending on the function's runtime conditions.
- Use REC_LOGX macros at the beginning of functions to log the received function arguments (note there are only macros for 0 to 2 arguments).
- Use RET_LOGX to log a function's return value (or simply that it has returned).
- Do not contort any of the other code around these macros: for example, if a function, deemed worth logging, has multiple return statements, place a RET_LOG macro before each one; do not modify the code to cache the return value have a single return statement. While usually something like that would be preferrable, remember that our goal here is replicating a legacy codebase, not necessarily writing newer better code.
- This may take awhile so track which functions logging has been added to, or removed from, in a JSON object at `ai-tmp/logging.json`. The format of this file will resemble `symbols.json` and similarly be a sequential, cumulative log of changes.
- Each entry in the log will contain the properties: 
	1. `file` with the name of the file changed.
	2. `line` with the changed line.
	3. `function` with the name of the function changed.
	4. `macro` with the specific REX_LOGX added or removed.
	5. Either `added` with a timestamp (per `Timestamp`) or removed with the same timestamp format.

