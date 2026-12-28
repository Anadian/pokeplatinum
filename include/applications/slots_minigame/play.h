#ifndef POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
#define POKEPLATINUM_SLOTS_MINIGAME_PLAY_H

#include "applications/slots_minigame/enums.h"
#include "applications/slots_minigame/overlay_state.h"

void SlotsMinigame_Play_Start(SlotsMinigame_OverlayState *overlayState);
void SlotsMinigame_Play_End(SlotsMinigame_OverlayState *overlayState);
BOOL SlotsMinigame_Play_Update(SlotsMinigame_OverlayState *overlayState);
enum SlotsMinigame_ReelSymbol SlotsMinigame_GetReelSymbolAtOffset(SlotsMinigame_OverlayState *overlayState, enum SlotsMinigame_ReelIndex reelIndex, int offset);
enum SlotsMinigame_ReelSymbol SlotsMinigame_GetVisibleReelSymbol(SlotsMinigame_OverlayState *overlayState, enum SlotsMinigame_ReelIndex reelIndex, int offset);

#endif // POKEPLATINUM_SLOTS_MINIGAME_PLAY_H
