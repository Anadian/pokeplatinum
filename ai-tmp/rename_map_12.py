"""Rename map for the Slots Minigame high / medium-high transform (invocation 12)."""

SOURCE = "src/overlay101/ov101_021D59AC.c"
HEADER = "include/overlay101/ov101_021D59AC.h"
STRUCT_93D4_HEADER = "include/overlay101/struct_ov101_021D93D4.h"
OVERLAY_STATE_HEADER = "include/overlay101/struct_ov101_021D13C8.h"
OV101_1A28_HEADER = "include/overlay101/ov101_021D1A28.h"
OV101_1A28_SOURCE = "src/overlay101/ov101_021D1A28.c"

# Order matters for the two collision hazards:
# - the old WinLineAnimation callbacks become BonusPayoutNumber callbacks before
#   ov101_021D7B34 takes the WinLineAnimation_Init name;
# - the old WinLineAnimationFunctions table becomes BonusPayoutNumberFuncs before
#   RenderFunctions takes the WinLineAnimationFuncs name.
FUNCTION_RENAMES = [
    # Reel symbol manager
    ("ov101_021D5A0C", "SlotsMinigame_Play_ReelSymbol_Init"),
    ("ov101_021D5A64", "SlotsMinigame_Play_ReelSymbol_Exit"),
    ("ov101_021D5A70", "SlotsMinigame_Play_ReelSymbol_Tick"),
    ("SlotsMinigame_Play_Nooop", "SlotsMinigame_Play_ReelSymbol_DummyRender"),
    # Coin counter digit manager
    ("SlotsMinigame_Play_UpdateSprite0C", "SlotsMinigame_Play_CoinCounterDigit_Init"),
    ("SlotsMinigame_Play_DeleteSprite0C", "SlotsMinigame_Play_CoinCounterDigit_Exit"),
    ("SlotsMinigame_Play_UpdateSprites", "SlotsMinigame_Play_CoinCounterDigit_Tick"),
    ("ov101_021D5C24", "SlotsMinigame_Play_CoinCounterDigit_DummyRender"),
    # Payout counter digit manager
    ("ov101_021D5C7C", "SlotsMinigame_Play_PayoutCounterDigit_Init"),
    ("ov101_021D5CD4", "SlotsMinigame_Play_PayoutCounterDigit_Exit"),
    ("ov101_021D5CE0", "SlotsMinigame_Play_PayoutCounterDigit_Tick"),
    ("ov101_021D5D54", "SlotsMinigame_Play_PayoutCounterDigit_DummyRender"),
    # Win symbol popup manager
    ("ov101_021D5DD0", "SlotsMinigame_Play_WinSymbolPopup_Init"),
    ("ov101_021D5DE8", "SlotsMinigame_Play_WinSymbolPopup_Exit"),
    ("ov101_021D5E04", "SlotsMinigame_Play_WinSymbolPopup_Tick"),
    ("ov101_021D5E24", "SlotsMinigame_Play_WinSymbolPopup_DummyRender"),
    ("ov101_021D5E28", "SlotsMinigame_Play_WinSymbolPopup_LoadResources"),
    ("ov101_021D5E3C", "SlotsMinigame_Play_WinSymbolPopup_WaitForVBlank"),
    ("ov101_021D5E4C", "SlotsMinigame_Play_WinSymbolPopup_CreateSpriteAndFinish"),
    ("ov101_021D5E80", "SlotsMinigame_Play_WinSymbolPopup_NoOp"),
    ("ov101_021D5E84", "SlotsMinigame_Play_WinSymbolPopup_BeginRise"),
    ("ov101_021D5EEC", "SlotsMinigame_Play_WinSymbolPopup_Rise"),
    ("ov101_021D5F54", "SlotsMinigame_Play_WinSymbolPopup_WaitAfterRise"),
    ("ov101_021D5F70", "SlotsMinigame_Play_WinSymbolPopup_BeginIdleAnimation"),
    ("ov101_021D5F9C", "SlotsMinigame_Play_WinSymbolPopup_WaitAfterIdleAnimation"),
    ("ov101_021D5FB8", "SlotsMinigame_Play_WinSymbolPopup_BeginBounce"),
    ("ov101_021D6020", "SlotsMinigame_Play_WinSymbolPopup_Bounce"),
    ("ov101_021D6084", "SlotsMinigame_Play_WinSymbolPopup_BeginDescend"),
    ("ov101_021D60EC", "SlotsMinigame_Play_WinSymbolPopup_Descend"),
    ("ov101_021D6158", "SlotsMinigame_Play_WinSymbolPopup_BeginShake"),
    ("ov101_021D61E0", "SlotsMinigame_Play_WinSymbolPopup_Shake"),
    ("ov101_021D6288", "SlotsMinigame_Play_WinSymbolPopup_BeginSettle"),
    ("ov101_021D630C", "SlotsMinigame_Play_WinSymbolPopup_LoadGraphics"),
    ("ov101_021D63A4", "SlotsMinigame_Play_WinSymbolPopup_FreeGraphics"),
    ("ov101_021D63BC", "SlotsMinigame_Play_WinSymbolPopup_OnVBlank"),
    ("ov101_021D63E8", "SlotsMinigame_Play_WinSymbolPopup_AfterVBlank"),
    ("ov101_021D6410", "SlotsMinigame_Play_WinSymbolPopup_CreateSprite"),
    # Lever manager
    ("ov101_021D64BC", "SlotsMinigame_Play_Lever_Init"),
    ("ov101_021D64D0", "SlotsMinigame_Play_Lever_Exit"),
    ("ov101_021D64FC", "SlotsMinigame_Play_Lever_Tick"),
    ("ov101_021D659C", "SlotsMinigame_Play_Lever_DummyRender"),
    ("ov101_021D65A0", "SlotsMinigame_Play_Lever_OnVBlank"),
    ("ov101_021D65CC", "SlotsMinigame_Play_Lever_AfterVBlank"),
    ("ov101_021D65F4", "SlotsMinigame_Play_Lever_LoadGraphics"),
    # Clefairy manager
    ("ov101_021D667C", "SlotsMinigame_Play_Clefairy_OnVBlank"),
    ("ov101_021D66A8", "SlotsMinigame_Play_Clefairy_AfterVBlank"),
    ("ov101_021D66D0", "SlotsMinigame_Play_Clefairy_LoadGraphics"),
    ("ov101_021D67BC", "SlotsMinigame_Play_Clefairy_Init"),
    ("ov101_021D67DC", "SlotsMinigame_Play_Clefairy_Exit"),
    ("ov101_021D6808", "SlotsMinigame_Play_Clefairy_Tick"),
    ("ov101_021D6828", "SlotsMinigame_Play_Clefairy_DummyRender"),
    ("ov101_021D682C", "SlotsMinigame_Play_Clefairy_CreateSprite"),
    ("SlotsMinigame_Play_AnimationStep_NoOp", "SlotsMinigame_Play_Clefairy_NoOp"),
    ("ov101_021D68AC", "SlotsMinigame_Play_Clefairy_BeginGrow"),
    ("ov101_021D6908", "SlotsMinigame_Play_Clefairy_Grow"),
    ("ov101_021D6968", "SlotsMinigame_Play_Clefairy_WaitAfterGrow"),
    ("ov101_021D6994", "SlotsMinigame_Play_Clefairy_BeginShrink"),
    ("ov101_021D69FC", "SlotsMinigame_Play_Clefairy_Shrink"),
    ("ov101_021D6A60", "SlotsMinigame_Play_Clefairy_BeginIdle"),
    # Clefairy states 4-8 deliberately left as ov101_*.
    # Curtain manager
    ("ov101_021D6D10", "SlotsMinigame_Play_Curtain_OnVBlank"),
    ("ov101_021D6D3C", "SlotsMinigame_Play_Curtain_AfterVBlank"),
    ("ov101_021D6D68", "SlotsMinigame_Play_Curtain_LoadGraphics"),
    ("ov101_021D6E28", "SlotsMinigame_Play_Curtain_Init"),
    ("ov101_021D6E3C", "SlotsMinigame_Play_Curtain_Exit"),
    ("ov101_021D6E78", "SlotsMinigame_Play_Curtain_MoveSprite"),
    ("ov101_021D6EC8", "SlotsMinigame_Play_Curtain_Tick"),
    ("ov101_021D7224", "SlotsMinigame_Play_Curtain_DummyRender"),
    # Left indicator
    ("ov101_021D7260", "SlotsMinigame_Play_LeftIndicator_Init"),
    ("ov101_021D72AC", "SlotsMinigame_Play_LeftIndicator_Exit"),
    ("ov101_021D72B8", "SlotsMinigame_Play_LeftIndicator_Tick"),
    # Win text effect
    ("ov101_021D7304", "SlotsMinigame_Play_WinTextEffect_Init"),
    ("ov101_021D7394", "SlotsMinigame_Play_WinTextEffect_Exit"),
    ("ov101_021D73A0", "SlotsMinigame_Play_WinTextEffect_Tick"),
    # Right indicator
    ("SlotsMinigame_Play_RightIndicatorAnimation_Init", "SlotsMinigame_Play_RightIndicator_Init"),
    ("ov101_021D7438", "SlotsMinigame_Play_RightIndicator_Exit"),
    ("ov101_021D7444", "SlotsMinigame_Play_RightIndicator_Tick"),
    # Bonus text effect
    ("ov101_021D74A0", "SlotsMinigame_Play_BonusTextEffect_Init"),
    ("ov101_021D7530", "SlotsMinigame_Play_BonusTextEffect_Exit"),
    ("ov101_021D753C", "SlotsMinigame_Play_BonusTextEffect_Tick"),
    # Remaining spins counter
    ("ov101_021D7588", "SlotsMinigame_Play_RemainingSpinsCounter_Init"),
    ("ov101_021D75F0", "SlotsMinigame_Play_RemainingSpinsCounter_Exit"),
    ("ov101_021D7604", "SlotsMinigame_Play_RemainingSpinsCounter_Tick"),
    # Bonus payout counter
    ("ov101_021D76EC", "SlotsMinigame_Play_BonusPayoutCounter_Init"),
    ("ov101_021D7754", "SlotsMinigame_Play_BonusPayoutCounter_Exit"),
    ("ov101_021D776C", "SlotsMinigame_Play_BonusPayoutCounter_Tick"),
    # Number display
    ("ov101_021D7810", "SlotsMinigame_Play_NumberDisplay_Init"),
    ("ov101_021D7984", "SlotsMinigame_Play_NumberDisplay_Exit"),
    ("ov101_021D79A8", "SlotsMinigame_Play_NumberDisplay_Tick"),
    # Bonus payout number (currently misnamed WinLineAnimation_*)
    ("SlotsMinigame_Play_WinLineAnimation_Init", "SlotsMinigame_Play_BonusPayoutNumber_Init"),
    ("SlotsMinigame_Play_WinLineAnimation_DeleteSprites", "SlotsMinigame_Play_BonusPayoutNumber_Exit"),
    ("SlotsMinigame_Play_WinLineAnimation_Free", "SlotsMinigame_Play_BonusPayoutNumber_Tick"),
    # Actual win-line animation
    ("ov101_021D7B34", "SlotsMinigame_Play_WinLineAnimation_Init"),
    ("SlotsMinigame_Play_RenderFunction_FreeSprite", "SlotsMinigame_Play_WinLineAnimation_Exit"),
    ("ov101_021D7BB4", "SlotsMinigame_Play_WinLineAnimation_Tick"),
]

TYPE_RENAMES = [
    ("UnkStruct_ov101_021D5A64", "SlotsMinigame_Play_ReelSymbol"),
    ("UnkStruct_ov101_021D5B9C", "SlotsMinigame_Play_CoinCounterDigit"),
    ("UnkStruct_ov101_021D5CD4", "SlotsMinigame_Play_PayoutCounterDigit"),
    ("UnkStruct_ov101_021D65F4", "SlotsMinigame_Play_LeverContext"),
    ("UnkStruct_ov101_021D66D0", "SlotsMinigame_Play_ClefairyContext"),
    ("UnkStruct_ov101_021D6D10", "SlotsMinigame_Play_CurtainContext"),
    ("UnkStruct_ov101_021D7984", "SlotsMinigame_Play_NumberDisplayContext"),
    ("UnkStruct_ov101_021D7A00", "SlotsMinigame_Play_BonusPayoutNumberContext"),
    ("SlotsMinigame_Play_State", "SlotsMinigame_Play_WinLineAnimationState"),
    ("UnkStruct_ov101_021D93D4", "SlotsMinigame_SpriteResourceIndices"),
]

TABLE_RENAMES = [
    ("Unk_ov101_021D91DC", "sSlotsMinigame_Play_ReelSymbolFuncs"),
    ("Unk_ov101_021D91F0", "sSlotsMinigame_Play_CoinCounterDigitFuncs"),
    ("Unk_ov101_021D9204", "sSlotsMinigame_Play_PayoutCounterDigitFuncs"),
    ("Unk_ov101_021D9218", "sSlotsMinigame_Play_WinSymbolPopupFuncs"),
    ("Unk_ov101_021D9150", "sSlotsMinigame_Play_LeverFuncs"),
    ("Unk_ov101_021D9164", "sSlotsMinigame_Play_ClefairyFuncs"),
    ("Unk_ov101_021D9178", "sSlotsMinigame_Play_CurtainFuncs"),
    ("Unk_ov101_021D918C", "sSlotsMinigame_Play_LeftIndicatorFuncs"),
    ("Unk_ov101_021D91C8", "sSlotsMinigame_Play_WinTextEffectFuncs"),
    ("Unk_ov101_021D922C", "sSlotsMinigame_Play_RightIndicatorFuncs"),
    ("Unk_ov101_021D9254", "sSlotsMinigame_Play_BonusTextEffectFuncs"),
    ("Unk_ov101_021D913C", "sSlotsMinigame_Play_RemainingSpinsCounterFuncs"),
    ("Unk_ov101_021D91A0", "sSlotsMinigame_Play_BonusPayoutCounterFuncs"),
    ("Unk_ov101_021D9240", "sSlotsMinigame_Play_NumberDisplayFuncs"),
    ("SlotsMinigame_Play_WinLineAnimationFunctions", "sSlotsMinigame_Play_BonusPayoutNumberFuncs"),
    ("SlotsMinigame_Play_RenderFunctions", "sSlotsMinigame_Play_WinLineAnimationFuncs"),
    # Win symbol popup state tables
    ("Unk_ov101_021D911C", "sSlotsMinigame_Play_WinSymbolPopupState0"),
    ("Unk_ov101_021D912C", "sSlotsMinigame_Play_WinSymbolPopupState1"),
    ("Unk_ov101_021D9028", "sSlotsMinigame_Play_WinSymbolPopupState2"),
    ("Unk_ov101_021D8F38", "sSlotsMinigame_Play_WinSymbolPopupState3"),
    ("Unk_ov101_021D8FA4", "sSlotsMinigame_Play_WinSymbolPopupState4"),
    ("Unk_ov101_021D8E90", "sSlotsMinigame_Play_WinSymbolPopupState5"),
    ("Unk_ov101_021D8E68", "sSlotsMinigame_Play_WinSymbolPopupState6"),
    ("Unk_ov101_021D9294", "sSlotsMinigame_Play_WinSymbolPopupStateTable"),
    # Clefairy state tables
    ("Unk_ov101_021D8E80", "sSlotsMinigame_Play_ClefairyState0"),
    ("Unk_ov101_021D910C", "sSlotsMinigame_Play_ClefairyState1"),
    ("Unk_ov101_021D9064", "sSlotsMinigame_Play_ClefairyState2"),
    ("Unk_ov101_021D8E58", "sSlotsMinigame_Play_ClefairyState3"),
    ("Unk_ov101_021D8E88", "sSlotsMinigame_Play_ClefairyState4"),
    ("Unk_ov101_021D8E78", "sSlotsMinigame_Play_ClefairyState5"),
    ("Unk_ov101_021D8E70", "sSlotsMinigame_Play_ClefairyState6"),
    ("Unk_ov101_021D8E60", "sSlotsMinigame_Play_ClefairyState7"),
    ("Unk_ov101_021D8ED8", "sSlotsMinigame_Play_ClefairyState8"),
    ("Unk_ov101_021D9330", "sSlotsMinigame_Play_ClefairyStateTable"),
    # Data tables
    ("Unk_ov101_021D927C", "sSlotsMinigame_Play_ReelSymbolAnimIndices"),
    ("Unk_ov101_021D937C", "sSlotsMinigame_Play_CoinCounterDigitXOffsets"),
    ("Unk_ov101_021D9354", "sSlotsMinigame_Play_PayoutCounterDigitXOffsets"),
    ("Unk_ov101_021D93D4", "sSlotsMinigame_Play_SymbolVariantResourceIndices"),
    ("Unk_ov101_021D93A4", "sSlotsMinigame_Play_ClefairyVariantResourceIndices"),
    ("Unk_ov101_021D9424", "sSlotsMinigame_Play_WinLinePositions"),
]

GLOBAL_FIELD_RENAMES = [
    ("randOf6", "inputSequenceVariant"),
]

STRUCT_FIELD_GROUPS = [
    {
        "old_type": "SlotsMinigame_WinSymbolPopupContext",
        "new_type": "SlotsMinigame_WinSymbolPopupContext",
        "declaredIn": SOURCE,
        "fields": [
            ("vblankFlag", "vblankStage"),
            ("moveFrame", "rotationAngle"),
            ("unused", "shakeStep"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D5A64",
        "new_type": "SlotsMinigame_Play_ReelSymbol",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "reelSymbol"),
            ("unk_0C", "sprite"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D5B9C",
        "new_type": "SlotsMinigame_Play_CoinCounterDigit",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "overlayState"),
            ("unk_04", "digitDivisor"),
            ("unk_08", "digitModulus"),
            ("unk_0C", "sprite"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D5CD4",
        "new_type": "SlotsMinigame_Play_PayoutCounterDigit",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "overlayState"),
            ("unk_04", "digitDivisor"),
            ("unk_08", "digitModulus"),
            ("unk_0C", "sprite"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D65F4",
        "new_type": "SlotsMinigame_Play_LeverContext",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "state"),
            ("unk_04", "done"),
            ("unk_08", "frameCounter"),
            ("unk_0C", "vblankStage"),
            ("unk_10", "overlayState"),
            ("unk_14", "sprite"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D66D0",
        "new_type": "SlotsMinigame_Play_ClefairyContext",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "unused"),
            ("unk_04", "state"),
            ("unk_08", "step"),
            ("unk_0C", "done"),
            ("unk_10", "vblankStage"),
            ("unk_14", "frameCounter"),
            ("unk_18", "variant"),
            ("unk_1C", "unusedPointer"),
            ("unk_20", "overlayState"),
            ("unk_24", "sprite"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D6D10",
        "new_type": "SlotsMinigame_Play_CurtainContext",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "state"),
            ("unk_04", "done"),
            ("unk_08", "frameCounter"),
            ("unk_0C", "loopCount"),
            ("unk_10", "vblankStage"),
            ("unk_14", "unusedPosition"),
            ("unk_20", "unusedPosition2"),
            ("unk_2C", "overlayState"),
            ("unk_30", "leftCurtainSprite"),
            ("unk_3C", "rightCurtainSprite"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_LeftIndicatorSprite",
        "new_type": "SlotsMinigame_Play_LeftIndicatorSprite",
        "declaredIn": SOURCE,
        "fields": [
            ("minigameSprite", "sprite"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_WinTextEffectSprite",
        "new_type": "SlotsMinigame_Play_WinTextEffectSprite",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "frameCounter"),
            ("minigameSprite", "sprite"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_RightIndicatorSprite",
        "new_type": "SlotsMinigame_Play_RightIndicatorSprite",
        "declaredIn": SOURCE,
        "fields": [
            ("minigameSprite", "sprite"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_BonusTextEffectSprite",
        "new_type": "SlotsMinigame_Play_BonusTextEffectSprite",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "frameCounter"),
            ("minigameSprite", "sprite"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_RemainingSpinsCounter",
        "new_type": "SlotsMinigame_Play_RemainingSpinsCounter",
        "declaredIn": SOURCE,
        "fields": [
            ("spriteArray", "digitSprites"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_BonusPayoutCounter",
        "new_type": "SlotsMinigame_Play_BonusPayoutCounter",
        "declaredIn": SOURCE,
        "fields": [
            ("spriteArray", "digitSprites"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D7984",
        "new_type": "SlotsMinigame_Play_NumberDisplayContext",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "displayType"),
            ("unk_04", "value"),
            ("unk_08", "digitCount"),
            ("unk_0C", "frameCounter"),
            ("unk_10", "spriteCount"),
            ("unk_14", "overlayState"),
            ("unk_18", "digitSprites"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D7A00",
        "new_type": "SlotsMinigame_Play_BonusPayoutNumberContext",
        "declaredIn": SOURCE,
        "fields": [
            ("unk_00", "frameCounter"),
            ("unk_04", "digitCount"),
            ("unk_08", "overlayState"),
            ("unk_0C", "digitSprites"),
        ],
    },
    {
        "old_type": "SlotsMinigame_Play_State",
        "new_type": "SlotsMinigame_Play_WinLineAnimationState",
        "declaredIn": SOURCE,
        "fields": [
            ("state", "animationState"),
            ("spriteArray", "lineSprites"),
        ],
    },
    {
        "old_type": "UnkStruct_ov101_021D93D4",
        "new_type": "SlotsMinigame_SpriteResourceIndices",
        "declaredIn": STRUCT_93D4_HEADER,
        "fields": [
            ("unk_00", "tileIndex"),
            ("unk_04", "paletteIndex"),
            ("unk_08", "cellIndex"),
            ("unk_0C", "animationIndex"),
        ],
    },
]

PARAM_GROUPS = [
    # Exported API in include/overlay101/ov101_021D59AC.h
    {
        "function": "SlotsMinigame_Play_InitReelSymbolAnimationManagers",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitCoinCounter",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitPayoutCounter",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitWinSymbolPopupManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState"), ("param1", "symbolVariant")],
    },
    {
        "function": "SlotsMinigame_Play_SetWinSymbolPopupState",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "winSymbolPopupManager"), ("param1", "state")],
    },
    {
        "function": "SlotsMinigame_Play_SetWinSymbolPopupVisible",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "winSymbolPopupManager"), ("param1", "hidden")],
    },
    {
        "function": "SlotsMinigame_Play_IsWinSymbolPopupDone",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "winSymbolPopupManager")],
    },
    {
        "function": "SlotsMinigame_Play_InitLeverManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitClefairyManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("userInt", "clefairyVariant")],
    },
    {
        "function": "SlotsMinigame_Play_SetClefairyState",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "clefairyManager"), ("param1", "state")],
    },
    {
        "function": "SlotsMinigame_Play_IsClefairyDone",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "clefairyManager")],
    },
    {
        "function": "SlotsMinigame_Play_InitCurtainManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_IsCurtainDone",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "curtainManager")],
    },
    {
        "function": "SlotsMinigame_Play_InitLeftIndicatorManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitWinTextEffect",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitRightIndicatorManager",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitBonusTextEffect",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitRemainingSpinsCounter",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitBonusPayoutCounter",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_InitNumberDisplay",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState"), ("param1", "displayType")],
    },
    {
        "function": "SlotsMinigame_Play_InitBonusPayoutNumber",
        "declaredIn": HEADER,
        "definedIn": SOURCE,
        "params": [("param0", "overlayState"), ("param1", "value")],
    },
    # Static animation-manager callbacks in the target source
    {
        "function": "SlotsMinigame_Play_ReelSymbol_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_ReelSymbol_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_ReelSymbol_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_CoinCounterDigit_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_CoinCounterDigit_Exit",
        "declaredIn": SOURCE,
        "params": [("unusedAnimationManager", "animationManager"), ("pointerToObjectWithSprite0C", "context")],
    },
    {
        "function": "SlotsMinigame_Play_CoinCounterDigit_Tick",
        "declaredIn": SOURCE,
        "params": [("unknownSpriteDataObject", "context")],
    },
    {
        "function": "SlotsMinigame_Play_CoinCounterDigit_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_PayoutCounterDigit_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_PayoutCounterDigit_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_PayoutCounterDigit_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_PayoutCounterDigit_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_LoadResources",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_WaitForVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_CreateSpriteAndFinish",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_NoOp",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginRise",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Rise",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_WaitAfterRise",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginIdleAnimation",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_WaitAfterIdleAnimation",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginBounce",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Bounce",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginDescend",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Descend",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginShake",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_Shake",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_BeginSettle",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_LoadGraphics",
        "declaredIn": SOURCE,
        "params": [("param0", "context"), ("param1", "symbolVariant")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_FreeGraphics",
        "declaredIn": SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_OnVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_AfterVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinSymbolPopup_CreateSprite",
        "declaredIn": SOURCE,
        "params": [("param0", "overlayState"), ("param1", "sprite"), ("param2", "position")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_OnVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_AfterVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Lever_LoadGraphics",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_OnVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_AfterVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_LoadGraphics",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_CreateSprite",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_NoOp",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_BeginGrow",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_Grow",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_WaitAfterGrow",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_BeginShrink",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_Shrink",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Clefairy_BeginIdle",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_OnVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_AfterVBlank",
        "declaredIn": SOURCE,
        "params": [("param0", "task"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_LoadGraphics",
        "declaredIn": SOURCE,
        "params": [("param0", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_MoveSprite",
        "declaredIn": SOURCE,
        "params": [
            ("param0", "animationManager"),
            ("param1", "anchorX"),
            ("param2", "anchorY"),
            ("param3", "deltaX"),
            ("param4", "deltaY"),
            ("param5", "sprite"),
            ("param6", "mirror"),
        ],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_Curtain_DummyRender",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_LeftIndicator_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_LeftIndicator_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_LeftIndicator_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinTextEffect_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinTextEffect_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinTextEffect_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RightIndicator_Init",
        "declaredIn": SOURCE,
        "params": [("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RightIndicator_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RightIndicator_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusTextEffect_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusTextEffect_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusTextEffect_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RemainingSpinsCounter_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RemainingSpinsCounter_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_RemainingSpinsCounter_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutCounter_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutCounter_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutCounter_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_NumberDisplay_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_NumberDisplay_Exit",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_NumberDisplay_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutNumber_Init",
        "declaredIn": SOURCE,
        "params": [("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutNumber_Exit",
        "declaredIn": SOURCE,
        "params": [("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_BonusPayoutNumber_Tick",
        "declaredIn": SOURCE,
        "params": [("param1", "context")],
    },
    {
        "function": "SlotsMinigame_Play_WinLineAnimation_Init",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "playState")],
    },
    {
        "function": "SlotsMinigame_Play_WinLineAnimation_Exit",
        "declaredIn": SOURCE,
        "params": [("playStatePointer", "playState")],
    },
    {
        "function": "SlotsMinigame_Play_WinLineAnimation_Tick",
        "declaredIn": SOURCE,
        "params": [("param0", "animationManager"), ("param1", "playState")],
    },
    {
        "function": "SlotsMinigame_Play_OnVBlankTaskCallback",
        "declaredIn": SOURCE,
        "params": [("param1", "playState")],
    },
    {
        "function": "SlotsMinigame_Play_AfterVBlankTaskCallback",
        "declaredIn": SOURCE,
        "params": [("param1", "playState")],
    },
    {
        "function": "SlotsMinigame_Play_InitVBlankCallbacks",
        "declaredIn": SOURCE,
        "params": [("param0", "playState")],
    },
    # ov101_021D1A28 API and matching definitions
    {
        "function": "ov101_021D1A28",
        "declaredIn": OV101_1A28_HEADER,
        "definedIn": OV101_1A28_SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "ov101_021D1A4C",
        "declaredIn": OV101_1A28_HEADER,
        "definedIn": OV101_1A28_SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "ov101_021D1AAC",
        "declaredIn": OV101_1A28_HEADER,
        "definedIn": OV101_1A28_SOURCE,
        "params": [("param0", "overlayState")],
    },
    {
        "function": "SlotsMinigame_GetReelSymbolAtOffset",
        "declaredIn": OV101_1A28_HEADER,
        "definedIn": OV101_1A28_SOURCE,
        "params": [("param0", "overlayState"), ("param1", "reelIndex"), ("param2", "offset")],
    },
    {
        "function": "SlotsMinigame_GetVisibleReelSymbol",
        "declaredIn": OV101_1A28_HEADER,
        "definedIn": OV101_1A28_SOURCE,
        "params": [("param0", "overlayState"), ("param1", "reelIndex"), ("param2", "offset")],
    },
]
