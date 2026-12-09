# Proposed file renames

This table covers the generically named files recorded in `changes.json`, together with two associated generic files that would need to move with them. These are recommendations only; no file has been renamed.

| Current path | Proposed path | Rationale |
| --- | --- | --- |
| `include/overlay101/ov101_021D0D80.h` | `include/overlay101/slots_minigame_app.h` | Declares the `SlotsMinigame_Init`, `SlotsMinigame_Main`, and `SlotsMinigame_Exit` application entry points, plus graphics, window, sound, and memory setup helpers. |
| `src/overlay101/ov101_021D0D80.c` | `src/overlay101/slots_minigame_app.c` | Implements the slots minigame application lifecycle, graphics loading, background and window setup, renderer setup, and sound task handling. |
| `include/overlay101/ov101_021D1A28.h` | `include/overlay101/slots_minigame_play.h` | Declares the play state start, end, and update functions and the reel symbol lookup helpers. |
| `src/overlay101/ov101_021D1A28.c` | `src/overlay101/slots_minigame_play.c` | Collects the core gameplay code: play states, reel stopping, payline checks, random symbol selection, payout handling, and palette animation. |
| `include/overlay101/ov101_021D59AC.h` | `include/overlay101/slots_minigame_play_animations.h` | Declares the animation manager constructors and controls for the play screen: reel symbols, counters, ball bonus, Clefairy, Pikachu, indicators, and win effects. |
| `src/overlay101/ov101_021D59AC.c` | `src/overlay101/slots_minigame_play_animations.c` | Implements the overworld animation managers used by the play screen and their graphics, VBlank, and state transitions. |
| `include/overlay101/ov101_021D7E48.h` | `include/overlay101/slots_minigame_sprite_resource_manager.h` | Declares the `SlotsMinigame_SpriteResourceManager` API and the sprite helper functions. |
| `src/overlay101/ov101_021D7E48.c` | `src/overlay101/slots_minigame_sprite_resource_manager.c` | Implements sprite resource loading, VRAM transfer, cell and animation loading, sprite creation, and sprite queries. |
| `src/overlay101/ov101_021D94D8.c` | `src/overlay101/slots_minigame_constants.c` | Contains only the slots minigame constant tables, including reel strips, payout tables, chance tables, and variant weights. |
| `include/overlay101/const_ov101_021D94D8.h` | `include/overlay101/const_slots_minigame_normal_round_variant_chance.h` | Declares `sSlotsMinigame_NormalRound_VariantChance`. |
| `include/overlay101/const_ov101_021D94F0.h` | `include/overlay101/const_slots_minigame_pointing_round_line_payouts.h` | Declares `sSlotsMinigame_PointingRoundLinePayouts`. |
| `include/overlay101/const_ov101_021D9508.h` | `include/overlay101/const_slots_minigame_pointing_round_continue_penalty_chance.h` | Declares `sSlotsMinigame_PointingRound_ContinuePenaltyChance`. |
| `include/overlay101/const_ov101_021D9520.h` | `include/overlay101/const_slots_minigame_normal_round_ball_bonus_chance.h` | Declares `sSlotsMinigame_NormalRound_BallBonusChance`. |
| `include/overlay101/const_ov101_021D9538.h` | `include/overlay101/const_slots_minigame_clapping_round_low_ball_bonus_chance.h` | Declares `sSlotsMinigame_ClappingRound_LowBallBonusChance`. |
| `include/overlay101/const_ov101_021D9550.h` | `include/overlay101/const_slots_minigame_normal_line_payouts.h` | Declares `sSlotsMinigame_NormalLinePayouts`. |
| `include/overlay101/const_ov101_021D9568.h` | `include/overlay101/const_slots_minigame_pointing_round_initial_continue_chance.h` | Declares `sSlotsMinigame_PointingRound_InitialContinueChance`. |
| `include/overlay101/const_ov101_021D9580.h` | `include/overlay101/const_slots_minigame_pointing_round_backup_continue_chance.h` | Declares `sSlotsMinigame_PointingRound_BackupContinueChance`. |
| `include/overlay101/const_ov101_021D9598.h` | `include/overlay101/const_slots_minigame_pointing_round_continue_penalty_magnitude_chance.h` | Declares `sSlotsMinigame_PointingRound_ContinuePenaltyMagnitudeChance`. |
| `include/overlay101/const_ov101_021D95C8.h` | `include/overlay101/const_slots_minigame_normal_round_symbol_flag_chance.h` | Declares `sSlotsMinigame_NormalRound_SymbolFlagChance`. |
| `include/overlay101/const_ov101_021D9628.h` | `include/overlay101/const_slots_minigame_clapping_round_symbol_flag_chance.h` | Declares `sSlotsMinigame_ClappingRound_SymbolFlagChance`. |
| `include/overlay101/const_ov101_021D9688.h` | `include/overlay101/const_slots_minigame_reel_strips.h` | Declares `sSlotsMinigame_ReelStrips`. |
| `include/overlay101/const_ov101_021D9784.h` | `include/overlay101/const_slots_minigame_pointing_round_clefairy_variant_chance.h` | Declares `sSlotsMinigame_PointingRound_ClefairyVariantChance`. |
| `include/overlay101/const_ov101_021D9934.h` | `include/overlay101/const_slots_minigame_pointing_round_symbol_chance.h` | Declares `sSlotsMinigame_PointingRound_SymbolChance`. |
| `include/overlay101/const_ov101_021D9AE4.h` | `include/overlay101/const_slots_minigame_pointing_round_continue_animation_chance.h` | Declares `sSlotsMinigame_PointingRound_ContinueAnimationChance`. |
| `include/overlay101/struct_ov101_021D13C8.h` | `include/overlay101/slots_minigame_overlay_state.h` | Defines `SlotsMinigame_OverlayState`, the central slots minigame state structure. |
| `include/overlay101/struct_ov101_021D13C8_decl.h` | `include/overlay101/slots_minigame_overlay_state_decl.h` | Forward-declares `SlotsMinigame_OverlayState`; associated file that is not itself listed in `changes.json`. |
| `include/overlay101/struct_ov101_021D148C.h` | `include/overlay101/slots_minigame_message_box.h` | Defines `SlotsMinigame_MessageBox`, the message box state; associated generic file that is not itself listed in `changes.json`. |
| `include/overlay101/struct_ov101_021D1894.h` | `include/overlay101/slots_minigame_sound_sequence_controller.h` | Defines `SlotsMinigame_SoundSequenceController`. |
| `include/overlay101/struct_ov101_021D2D88.h` | `include/overlay101/slots_minigame_reel_task.h` | Defines `SlotsMinigame_ReelTask`. |
| `include/overlay101/struct_ov101_021D4714.h` | `include/overlay101/slots_minigame_play_task_args.h` | Defines `SlotsMinigame_Play_TaskArgs`. |
| `include/overlay101/struct_ov101_021D4764.h` | `include/overlay101/slots_minigame_animation_manager.h` | Defines `SlotsMinigame_AnimationManager`. |
| `include/overlay101/struct_ov101_021D4F58.h` | `include/overlay101/slots_minigame_raw_palette_data.h` | Defines `SlotsMinigame_RawPaletteData`. |
| `include/overlay101/struct_ov101_021D7E48_decl.h` | `include/overlay101/slots_minigame_sprite_resource_manager_decl.h` | Forward-declares `SlotsMinigame_SpriteResourceManager`. |
| `include/overlay101/struct_ov101_021D8544.h` | `include/overlay101/slots_minigame_sprite.h` | Defines `SlotsMinigame_Sprite`. |
| `include/overlay101/struct_ov101_021D93D4.h` | `include/overlay101/slots_minigame_sprite_resource_indices.h` | Defines `SlotsMinigame_SpriteResourceIndices`. |
| `include/overlay101/struct_ov101_021D95C8.h` | `include/overlay101/slots_minigame_symbol_flag_chance.h` | Defines `SlotsMinigame_SymbolFlagChance`. |
| `include/overlay101/struct_ov101_021D95C8_sub1.h` | `include/overlay101/slots_minigame_weight_pair.h` | Defines `SlotsMinigame_WeightPair`. |
| `include/overlay101/struct_ov101_021D9784.h` | `include/overlay101/slots_minigame_pointing_round_clefairy_variant_chance.h` | Defines `SlotsMinigame_PointingRoundClefairyVariantChance`. |
| `include/overlay101/struct_ov101_021D9934.h` | `include/overlay101/slots_minigame_pointing_round_symbol_chance.h` | Defines `SlotsMinigame_PointingRoundSymbolChance`. |
| `include/overlay101/struct_ov101_021D9AE4.h` | `include/overlay101/slots_minigame_pointing_round_continue_animation_chance.h` | Defines `SlotsMinigame_PointingRoundContinueAnimationChance`, a three-value continue-animation chance vector. |
| `include/struct_defs/struct_0203E348.h` | `include/struct_defs/slots_minigame_dto.h` | Defines `SlotsMinigameDTO`. |
| `include/unk_0203D1B8.h` | `include/field_system_applications.h` | Declares the `FieldSystem_Open*`, `FieldSystem_Launch*`, `FieldSystem_Start*`, and related helpers that launch child applications from the field system. |
| `src/unk_0203D1B8.c` | `src/field_system_applications.c` | Implements the field system application launchers, including battle, bag, party menu, summary, Pokedex, mail, Town Map, slots minigame, and related child applications. |

`include/enums.h` is also generic, but it is a long-standing shared header containing unrelated enums as well as the `SlotsMinigame_*` enums. Renaming the whole file would misrepresent its contents. A future pass could split the slots minigame enums into `include/slots_minigame_enums.h`, but that is a code move rather than a rename.
