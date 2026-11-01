#ifndef POKEPLATINUM_OV101_021D7E48_H
#define POKEPLATINUM_OV101_021D7E48_H

#include <nitro/fx/fx.h>

#include "overlay101/struct_ov101_021D7E48_decl.h"
#include "overlay101/struct_ov101_021D8544.h"

#include "narc.h"
#include "sprite.h"

SlotsMinigame_SpriteResourceManager *SlotsMinigame_SpriteResourceManager_Create(u32 heapID, u32 elements, u32 vramTransferCapacity, u32 charCapacity, u32 paletteCapacity, u32 cellCapacity, u32 animationCapacity, u32 param7, u32 param8, u32 param9, u32 param10);
void SlotsMinigame_SpriteResourceManager_Destroy(SlotsMinigame_SpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_Update(SlotsMinigame_SpriteResourceManager *spriteResourceManager);
void SlotsMinigame_SpriteResourceManager_LoadTiles(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestChar(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeChar(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadPalettes(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 vramType, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_RequestPalette(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreePalette(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadCells(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadAnimations(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeAll(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 charID, u32 paletteID, u32 cellID, u32 animationID);
void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigame_SpriteResourceManager *spriteResourceManager, SlotsMinigame_Sprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int priority, int param10);
void SlotsMinigame_DeleteSprite(SlotsMinigame_Sprite *sprite);
void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector);
void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector);

#endif // POKEPLATINUM_OV101_021D7E48_H
