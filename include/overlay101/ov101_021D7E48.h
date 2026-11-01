#ifndef POKEPLATINUM_OV101_021D7E48_H
#define POKEPLATINUM_OV101_021D7E48_H

#include <nitro/fx/fx.h>

#include "overlay101/struct_ov101_021D7E48_decl.h"
#include "overlay101/struct_ov101_021D8544.h"

#include "narc.h"
#include "sprite.h"

SlotsMinigame_SpriteResourceManager *ov101_021D7E48(u32 heapID, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8, u32 param9, u32 param10);
void ov101_021D7FB4(SlotsMinigame_SpriteResourceManager *param0);
void ov101_021D80D4(SlotsMinigame_SpriteResourceManager *param0);
void ov101_021D80E4(SlotsMinigame_SpriteResourceManager *param0, u32 param1, NARC *param2, u32 param3, u32 param4);
void ov101_021D814C(SlotsMinigame_SpriteResourceManager *param0, u32 param1);
void ov101_021D8180(SlotsMinigame_SpriteResourceManager *param0, u32 param1);
void ov101_021D81B4(SlotsMinigame_SpriteResourceManager *param0, u32 param1, NARC *param2, u32 param3, u32 param4);
void SlotsMinigame_SpriteResourceManager_FreePaletteData(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_FreeSpriteResourceData(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadSpriteResource0(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void SlotsMinigame_SpriteResourceManager_LoadSpriteResource1(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id);
void ov101_021D8358(SlotsMinigame_SpriteResourceManager *param0, u32 param1, u32 param2, u32 param3, u32 param4);
void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigame_SpriteResourceManager *spriteResourceManager, SlotsMinigame_Sprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int priority, int param10);
void SlotsMinigame_DeleteSprite(SlotsMinigame_Sprite *sprite);
void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector);
void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector);

#endif // POKEPLATINUM_OV101_021D7E48_H
