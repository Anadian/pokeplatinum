#ifndef POKEPLATINUM_STRUCT_OV101_021D13C8_H
#define POKEPLATINUM_STRUCT_OV101_021D13C8_H

#include <nnsys.h>

#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"
#include "overlay101/struct_ov101_021D2D88.h"
#include "overlay101/struct_ov101_021D4714.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D4F58.h"
#include "overlay101/struct_ov101_021D7E48_decl.h"

#include "bg_window.h"
#include "enums.h"
#include "narc.h"
#include "overworld_anim_manager.h"

typedef struct UnkStruct_ov101_021D13C8_t {
    u32 state;
    u32 nextState;
    u32 isPointingRoundSpin;
    u32 pointingRoundSpinCount;
    u32 remainingPointingRoundSpins;
    u32 pointingRoundPayout;
    u32 continueChance; // 50, 70, or 90 continuation chance
    u32 pointingRoundStreak;
    u32 bestPointingRoundStreak;
    u32 backupContinueCheck;
    u32 pointingRoundWinCheck; // 0 = none, 1 = win roll hit / pending, 2 = payline hit, 3 = payline miss; if (2) continueChance -= 10
    u32 continueCheckFailed;
    u32 luckyStopActive;
    u32 desiredSequence; // desiredSequence
    u32 reserved_38;
    u32 reserved_3C;
    u32 reserved_40;
    SlotsMinigame_ReelSymbol winningSymbol;
    u32 winningPaylineMask; // Crashes if 0
    SlotsMinigame_PointingRoundSymbolTier pointingRoundSymbolTier; // [0,3]
    SlotsMinigame_Symbol winningSymbolIndex; // [0,6]
    u32 inputSequence[3];
    int coins;
    int currentPayout; // Passed to InitOverworldAnimationManager
    int unused_68;
    fx32 stateTimer;
    int fullReelTargetSearch;
    u32 symbolSelectionFlags; // Some bit flags for slot machine randomisation.
    u32 reserved_78;
    SlotsMinigame_ButtonState buttonStates[3];
    int slotMachineVariant;
    fx32 reelSpeed;
    fx32 reelPositions[3];
    fx32 reelYOffsets[3];
    int reelOffsets[3];
    SlotsMinigame_ReelTask reelTasks[3];
    SlotsMinigame_Play_TaskArgs playTaskArgs;
    Overlay101_AnimationManager animationManager;
    SlotsMinigame_RawPaletteData rawPaletteData; // Palette Data
    UnkStruct_ov101_021D148C messageBox;
    SlotsMinigame_SoundSequenceController soundSequenceController;
    NARC *narc;
    BgConfig *bgConfig;
    NNSG2dScreenData *screenData;
    NNSG2dCharacterData *characterData;
    NNSG2dPaletteData *paletteData;
    OverworldAnimManagerList *overworldAnimationManagerList;
    SlotsMinigame_SpriteResourceManager *spriteResourceManager;
    OverworldAnimManager *overworldAnimationManager;
    u32 totalPayout;
    u32 coinsSpent;
    u32 spinCount;
    u32 singleCoinSpinCount;
    u32 clappingRoundSpinCount;
    u32 pointingRoundSpinStatCount;
    u32 symbolFlagRollCount;
    u32 lowThresholdMissCount; // if( LCRNG >= (variant < 2 ? 25 : (variant < 4 ? 30 : 35 ) ) ) ++;
    u32 pointingRoundSymbolTierCount0; // Incremented if 4C is 0
    u32 pointingRoundSymbolTierCount1; // Incremented if 4C is 1
    u32 pointingRoundSymbolTierCount2; // Incremented if 4C is 2
    u32 animationVariantCount1; //
    u32 animationVariantCount0; //
    u32 animationVariantCount2; //
    u32 ballBonusChanceRollCount;
    u32 symbolFlagBit0Count; // if( !474 && bitflag74 & 1 ) ++;
    u32 symbolFlagBit1Count;
    u32 symbolFlagBit2Count; // if( !474 && bitflag74 & (1 << 2) ) ++;
    u32 symbolFlagBit3Count;
    u32 symbolFlagBit4Count; // if( !474 && bitflag74 & (1 << 4) ) ++;
    u32 symbolFlagBit5Count;
    u32 symbolFlagBit6Count; // if( !474 && bitflag74 & (1 << 6) ) ++;
    u32 symbolFlagBit7Count;
    u32 symbolFlagBit8Count; // if( 474 && variant > 2 ) ++;
    u32 symbolFlagBit9Count; // if( 474 && variant < 3 ) ++;
    u32 backupContinueCheckCount;
    u32 pointingRoundWinCheckCount;
    int msgBoxFrame;
} Overlay101State;

#endif // POKEPLATINUM_STRUCT_OV101_021D13C8_H
