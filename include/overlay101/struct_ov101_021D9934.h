#ifndef POKEPLATINUM_STRUCT_OV101_021D9934_H
#define POKEPLATINUM_STRUCT_OV101_021D9934_H

#include "enums.h"

typedef struct {
    u32 probability5To50; // [5,50] probability maybe
    SlotsMinigame_Symbol symbol; // [0,6]
    SlotsMinigame_PointingRoundSymbolTier pointingRoundSymbolTier; // [0,3]
} SlotsMinigame_SymbolStopReelComboChance;

#endif // POKEPLATINUM_STRUCT_OV101_021D9934_H
