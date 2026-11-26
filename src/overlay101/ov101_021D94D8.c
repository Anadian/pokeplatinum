#include <nitro.h>
#include <string.h>

#include "overlay101/const_ov101_021D94D8.h"
#include "overlay101/const_ov101_021D94F0.h"
#include "overlay101/const_ov101_021D9508.h"
#include "overlay101/const_ov101_021D9520.h"
#include "overlay101/const_ov101_021D9538.h"
#include "overlay101/const_ov101_021D9550.h"
#include "overlay101/const_ov101_021D9568.h"
#include "overlay101/const_ov101_021D9580.h"
#include "overlay101/const_ov101_021D9598.h"
#include "overlay101/const_ov101_021D95C8.h"
#include "overlay101/const_ov101_021D9628.h"
#include "overlay101/const_ov101_021D9688.h"
#include "overlay101/const_ov101_021D9784.h"
#include "overlay101/const_ov101_021D9934.h"
#include "overlay101/const_ov101_021D9AE4.h"
#include "overlay101/struct_ov101_021D95C8.h"
#include "overlay101/struct_ov101_021D9784.h"
#include "overlay101/struct_ov101_021D9934.h"
#include "overlay101/struct_ov101_021D9AE4.h"

#include "enums.h"

const SlotsMinigame_ReelSymbol sSlotsMinigame_ReelStrips[3][21] = {
    {
        0x5,
        0x3,
        0x1,
        0x0,
        0x2,
        0x4,
        0x5,
        0x3,
        0x1,
        0x2,
        0x4,
        0x5,
        0x3,
        0x1,
        0x2,
        0x4,
        0x5,
        0x2,
        0x0,
        0x2,
        0x4,
    },
    {
        0x3,
        0x0,
        0x1,
        0x5,
        0x4,
        0x2,
        0x3,
        0x0,
        0x5,
        0x4,
        0x2,
        0x3,
        0x0,
        0x5,
        0x4,
        0x2,
        0x3,
        0x1,
        0x5,
        0x4,
        0x2,
    },
    {
        0x4,
        0x2,
        0x1,
        0x0,
        0x2,
        0x5,
        0x4,
        0x2,
        0x1,
        0x3,
        0x5,
        0x4,
        0x2,
        0x1,
        0x3,
        0x5,
        0x4,
        0x2,
        0x0,
        0x3,
        0x5,
    },
};

const int sSlotsMinigame_NormalLinePayouts[6] = {
    0x64,
    0x64,
    0x0,
    0x2,
    0xA,
    0xF
};

const int sSlotsMinigame_PointingRoundLinePayouts[6] = {
    0x64,
    0x64,
    0xF,
    0x2,
    0xA,
    0xF
};

const u32 sSlotsMinigame_BallBonusChance[6] = {
    0x19,
    0x19,
    0x1E,
    0x1E,
    0x23,
    0x23
};

const SlotsMinigame_SymbolFlagWeights sSlotsMinigame_SymbolFlagPairs[6] = {
    {
        { 0x1, 0x4 },
        { 0x2, 0xD },
        { 0x1, 0x27 },
        { 0x1, 0x27 },
    },
    {
        { 0x1, 0x4 },
        { 0x2, 0xD },
        { 0x1, 0x27 },
        { 0x1, 0x27 },
    },
    {
        { 0x2, 0x3 },
        { 0x4, 0xB },
        { 0x2, 0x26 },
        { 0x2, 0x26 },
    },
    {
        { 0x3, 0x2 },
        { 0x4, 0xB },
        { 0x2, 0x26 },
        { 0x2, 0x26 },
    },
    {
        { 0x4, 0x1 },
        { 0x6, 0x9 },
        { 0x3, 0x25 },
        { 0x3, 0x25 },
    },
    {
        { 0x4, 0x1 },
        { 0x6, 0x9 },
        { 0x3, 0x25 },
        { 0x3, 0x25 },
    },
};

const u32 sSlotsMinigame_VariantChance[6] = {
    0x50,
    0x50,
    0x50,
    0x50,
    0x50,
    0x46
};

const SlotsMinigame_SymbolStopReelComboChance sSlotsMinigame_SymbolCombinationWeights[6][SLOTSMINIGAME_SYMBOL_COUNT] = {
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0xA, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xA, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xA, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xF, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x32, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0xA, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xA, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xA, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xF, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x32, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0xF, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xA, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xF, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xF, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x28, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0xF, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xF, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xF, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xA, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x28, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0x14, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xF, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0x14, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xA, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x1E, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
    {
        { 0x5, SLOTSMINIGAME_SYMBOL_CHERRY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
        { 0x14, SLOTSMINIGAME_SYMBOL_GALACTIC, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0xF, SLOTSMINIGAME_SYMBOL_RUPEE, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0x14, SLOTSMINIGAME_SYMBOL_REPLAY, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02 },
        { 0xA, SLOTSMINIGAME_SYMBOL_PIKACHU, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01 },
        { 0x1E, SLOTSMINIGAME_SYMBOL_RED7, SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00 },
    },
};

const u32 sSlotsMinigame_CombinationChance[SLOTSMINIGAME_SYMBOL_COUNT] = {
    0x32,
    0x46,
    0x5A,
    0x32,
    0x46,
    0x5A
};

const SlotsMinigame_ClefairyVariantWeight sSlotsMinigame_ClefairyVariantWeights[6][SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_03][SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT] = {
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
    {
        {
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x3C, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
        {
            { 0x4B, SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY },
            { 0x14, SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR },
            { 0x5, SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO },
        },
    },
};

const u32 sSlotsMinigame_BallBonusChances[6] = {
    0x19, // 25
    0x19,
    0x1E, // 30
    0x1E,
    0x23, // 35
    0x23
};

const u32 sSlotsMinigame_SymbolFlagWeights[6][4] = {
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 },
    { 0x5, 0xF, 0x1E, 0x32 }
};

const u32 sSlotsMinigame_PointingRound_BackupContinueChance[6] = {
    0x1,
    0x1,
    0x3,
    0x3,
    0x5,
    0x5
};

const u32 sSlotsMinigame_WinChanceThresholds[6] = {
    0x3,
    0x3,
    0x5,
    0x5,
    0x7,
    0x7
};

const u32 sSlotsMinigame_ChanceReductionWeights[6][2] = {
    { 0x19, 0x14 },
    { 0x14, 0xF },
    { 0xF, 0xF },
    { 0xF, 0xF },
    { 0xA, 0xF },
    { 0x5, 0xA }
};

const SlotsMinigame_ProbEnum_ProbVec3D sSlotsMinigame_ProbabilityOutcomeTable[6][SLOTSMINIGAME_PROBABILITY_COUNT] = {
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
    {
        { SLOTSMINIGAME_PROBABILITY_75, 0xA, 0xA, 0x50 },
        { SLOTSMINIGAME_PROBABILITY_65, 0xA, 0x1E, 0x3C },
        { SLOTSMINIGAME_PROBABILITY_55, 0xA, 0x28, 0x32 },
        { SLOTSMINIGAME_PROBABILITY_45, 0x14, 0x32, 0x1E },
        { SLOTSMINIGAME_PROBABILITY_35, 0x1E, 0x32, 0x14 },
        { SLOTSMINIGAME_PROBABILITY_25, 0x32, 0x28, 0xA },
        { SLOTSMINIGAME_PROBABILITY_15, 0x3C, 0x1E, 0xA },
        { SLOTSMINIGAME_PROBABILITY_5, 0x50, 0xA, 0xA },
        { SLOTSMINIGAME_PROBABILITY_0, 0x5A, 0x5, 0x5 },
    },
};
