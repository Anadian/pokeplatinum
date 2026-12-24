1. Move files in `<src|include>/overlay101` to a new folder at `<src|include>/applications/slots_minigame`; for each moved file, remove the now redundant `slots_minigame` from the beginning of their filenames.
    1.1 Move the header files in `include/overlay101` to a new folder `include/applications/slots_minigame`; leave include guards as is for now.
    1.2 Move the source code files in `src/overlay101` to a new folder `src/applications/slots_minigame`; change include directives to reflect all the new files name.
    1.3 Delete the `overlay101` directories once everything is moved.
2. Rename `include/struct_defs/struct_0203E348.h` to `include/struct_defs/slots_minigame_dto.h` and change its include guard to match.
    2.1 Also tag the SlotsMinigameDTO struct in accordance with `CONTRIBUTING.md`
3. Update any include directives or "build manifest" type files reflect these new changes.
4. Afterwards, analyse and assess any remaining references to `overlay101` in the code and if they could be safely renamed.
    4.1 Present your findings to the user in your response.

- Track all code changes in `$AWD/changes.json` per `~/ai/rules.md`.
- It is of the utmost importance that through all these changes that the final code still produces a 100% matching ROM.
