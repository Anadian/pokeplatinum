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
