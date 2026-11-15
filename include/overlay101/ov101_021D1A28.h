#ifndef POKEPLATINUM_OV101_021D1A28_H
#define POKEPLATINUM_OV101_021D1A28_H

#include "overlay101/struct_ov101_021D13C8_decl.h"

#include "enums.h"

void ov101_021D1A28(Overlay101State *overlayState);
void ov101_021D1A4C(Overlay101State *overlayState);
int ov101_021D1AAC(Overlay101State *overlayState);
SlotsMinigame_ReelSymbol SlotsMinigame_GetReelSymbolAtOffset(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);
SlotsMinigame_ReelSymbol SlotsMinigame_GetVisibleReelSymbol(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset);

#endif // POKEPLATINUM_OV101_021D1A28_H
