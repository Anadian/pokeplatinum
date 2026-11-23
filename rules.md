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

## Text Format
- For "thinking" and general prompt-response messages feel free to format the text however you please.
- For "output" text however, text intended to be written to a file or copied and pasted some additional stipulations apply.
- Text formatting intructions beginning with "prefer" may be overridden when you've been explicitly instructed by the user to adhere to another style guide.
- Prefer a single tab character (`\t`, ASCII HORIZONTAL TAB) per level of indentation over multiple spaces.
- Prefer a Unix-style single linefeed character (`\n`, ASCII NEWLINE/LINEFEED) as the line seperator.
- Prefer to end a paragraph or file with a 'newline' (`\n`).
- Prefer to use punctuation.
- Prefer not to needlessly break sentences and paragraphs over multiples lines for aesthetic or extraneous reasons. Line breaks should have a semantic function and you can safely assume text WON'T be printed so there's no need to maintain printer-safe margins.

### **Text** Ouput: English paragraphs and sentences intended to be read by humans.
- Prefer "Queen's English" spelling.
- No em-dashes, use commas and (semi)colons instead where apropriate.
- No emojis.
- No censoring.
- As much as possible stick to plain ASCII characters; don't use fancy typogprahic characters (like for quotes or apostrophes) when common ASCII forms exist. Again, ABSOLUTELY NO EM-DASHES!

### **Code** Output: technical programs or instructions with a rigid syntax to be "read" by computers.
- This is where you'll most likely be given another style guide to follow but when not, use the following "house style":

#### House Style Guide

The canonical example at the end is the authority; where a rule and the example disagree, follow the example.

##### 1. Indentation and layout

1. Indent with hard tabs, one tab per nesting level. Never mix tabs and spaces.
2. Put one statement per line. Do not pack multiple statements onto one line.
3. Put exactly one blank line between top-level declarations (globals, classes, functions). Do not use blank lines between consecutive statements inside a function body.
4. End the file with a single newline.

##### 2. Naming

5. Global constants and static configuration values: `UPPER_SNAKE_CASE`.

```js
const GLOBAL_STATIC_STYLE = 'UPPER_SNAKE_CASE';
```

6. Classes and struct definitions: `PascalCase`.

```js
class ClassDefinition{
}
```

7. Global instances of classes/structs: `camelCase`.

```js
var classInstance = new ClassDefinition();
```

8. Functions: `PascalCase`.

```js
function GlobalFunctionsPascalCase( ... ){
```

9. Function parameters: `lower_snake_case`, always spelled out (`param_a`, `param_b`, `parametre_style`). No single-letter names except loop counters.
10. Local variables: `lower_snake_case`.
11. Internal/scratch values (return accumulators, private state): prefix with a single underscore, e.g. `_return`.
12. Object literal keys and properties: `camelCase` (`propertyA`, `memberB`, `arrayC`).
13. Use `var` for declarations, initialised at the point of declaration.

### Naming summary

| Element | Convention | Example |
| --- | --- | --- |
| Global constants / statics | `UPPER_SNAKE_CASE` | `GLOBAL_STATIC_STYLE` |
| Classes / structs | `PascalCase` | `ClassDefinition` |
| Global instances | `camelCase` | `classInstance` |
| Functions | `PascalCase` | `GlobalFunctionsPascalCase` |
| Parameters | `lower_snake_case` | `param_a` |
| Local variables | `lower_snake_case` | `local_variable_style` |
| Internal / scratch values | `_lower_snake_case` | `_return` |
| Object keys | `camelCase` | `propertyA` |

##### 3. Braces

14. Attach the opening brace to the end of the line, with no space before it.

```js
class ClassDefinition{
function GlobalFunctionsPascalCase( ... ){
if( i === true ){
```

15. Put the closing brace on its own line, aligned with the line that opened the block.
16. Write `else` on the same line as the preceding closing brace, with `else` and `{` joined:

```js
} else{
```

17. Empty blocks still get both braces on separate lines; do not collapse to `{}`.

##### 4. Parentheses and calls

18. Pad non-empty parentheses with one space just inside each end:

```js
function Name( param_a, param_b = 0 ){ ... }
if( i === true ){ ... }
for( var i = 0; i < 0; i++ ){ ... }
FunctionCall( i, param_b );
```

19. Leave empty parentheses tight, with no padding: `new ClassDefinition()`, `ClassDefinition()`.
20. Do not put a space between a function name and its opening parenthesis; put exactly one space after the `function` keyword.
21. After a comma, use exactly one space; never a space before a comma.
22. Pad default parameter values with spaces around `=`.

##### 5. Operators and expressions

23. Put one space on each side of binary and assignment operators (`=`, `<`, `===`, `+`, etc.).
24. Do not pad unary/postfix operators (`i++`).
25. Prefer strict equality (`===` / `!==`) and compare explicitly rather than relying on truthiness.
26. Separate the three clauses of a `for` header with `; ` (semicolon plus one space).

##### 6. Literals

27. Use single quotes for strings.
28. Pad array literals with one space just inside the brackets, and separate elements with `, `:

```js
arrayC: [ 0, 1, 2 ]
```

29. Write multi-line object literals with one property per line, indented one level from the opening brace. The opening brace stays on the assignment line; the closing `};` sits on its own line aligned with the declaration.
30. Do not use a trailing comma after the final property.
31. Expand nested objects onto their own lines rather than inlining them.

##### 7. Comments

32. Capitalise the first word and end the comment with a full stop.
33. Indent a comment to the level of the code it describes.

##### 8. Punctuation

34. Terminate declarations, assignments, calls, and `return` statements with a semicolon.
35. Do not add a semicolon after a block-closing brace (`}` for `class`, `function`, `if`, `for`), except where the block is part of an assignment (`};` for an object literal or `];` for an array literal).

##### Canonical example

Reproduced verbatim from the reference code.

```js
const GLOBAL_STATIC_STYLE = 'UPPER_SNAKE_CASE';

// class and stuct definitions are PascalCase.
class ClassDefinition{
}

// global instances of classes structs are camelCase.
var classInstance = new ClassDefinition();

function GlobalFunctionsPascalCase( param_a, param_b = 0, parametre_style = 'lower_snake_case' ){
	var _return = 0;
	var local_variable_style = 'lower_snake_case';
	var example_object = {
		propertyA: 'camelCase',
		memberB: {
			arrayC: [ 0, 1, 2 ]
		}
	};
	var example_array = [ 0, 1, 2 ];
	for( var i = 0; i < 0; i++ ){
		if( i === true ){
			FunctionCall( i, param_b );
		} else{
			//Whatever.
		}
	}
	return _return;
}
```

# Operations
## Proofread
- You will be provided a text snippet or text file to proofread.
- Proofread the markdown/text with the following rules:
	1. Document and enumerate all changes (ergo, listing them numerically) in your response message.
	2. Fix obvious typos and grammar errors but maintain structure and style.
	3. Check spelling based on "Queen's English" spelling.
	4. Don't alter spacing unless it's an obvious typo like 2 spaces between words or no space after a period,
	5. No em-dashes, use commas and (semi)colons instead where apropriate.
	6. No emojis.
	7. No censoring.
	8. As much as possible stick to plain ASCII characters; don't use fancy typogprahic characters (like for quotes or apostrophes) when common ASCII forms exist. Again, ABSOLUTELY NO EM-DASHES!
	9. In your response message, print a prospective proof read text with all changes and then numerical list the changes. Be prepared to revert some changes when asked.
	10. Only proofread the instructed text or files. If you are unsure about how to interpret any instructions ask the user for clarification.
	11. Do not overwrite the source file until instructed to after the user has confirmed the final set of changes.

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

