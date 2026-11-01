#include "overlay101/ov101_021D7E48.h"

#include <nitro.h>
#include <string.h>

#include "overlay101/struct_ov101_021D8544.h"

#include "cell_transfer.h"
#include "heap.h"
#include "narc.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "vram_transfer.h"

typedef struct {
    u16 id;
    u16 unk_02;
    SpriteResource *spriteResource;
} SlotsMinigame_SpriteResourceReference;

typedef struct UnkStruct_ov101_021D7E48_t {
    enum HeapID heapID;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B;
    SpriteList *spriteList;
    G2dRenderer unk_10;
    NNSG2dCellTransferState *unk_19C;
    SpriteResourceCollection *charResource;
    SpriteResourceCollection *paletteResource;
    SpriteResourceCollection *cellResource;
    SpriteResourceCollection *animationResource;
    SlotsMinigame_SpriteResourceReference *unk_1B0;
    SlotsMinigame_SpriteResourceReference *unk_1B4;
    SlotsMinigame_SpriteResourceReference *unk_1B8;
    SlotsMinigame_SpriteResourceReference *unk_1BC;
} SlotsMinigame_SpriteResourceManager;

SlotsMinigame_SpriteResourceManager *ov101_021D7E48(u32 heapID, u32 param1, u32 param2, u32 param3, u32 param4, u32 param5, u32 param6, u32 param7, u32 param8, u32 param9, u32 param10)
{
    SlotsMinigame_SpriteResourceManager *v0 = Heap_Alloc(heapID, (sizeof(SlotsMinigame_SpriteResourceManager)));

    GF_ASSERT(v0 != NULL);

    v0->heapID = heapID;
    v0->unk_04 = param3;
    v0->unk_05 = param4;
    v0->unk_06 = param5;
    v0->unk_07 = param6;
    v0->unk_08 = param7;
    v0->unk_09 = param8;
    v0->unk_0A = param9;
    v0->unk_0B = param10;
    v0->spriteList = SpriteList_InitRendering(param1, &v0->unk_10, heapID);
    v0->unk_19C = CellTransfer_New(param2, heapID);

    VramTransfer_New(param2, heapID);

    v0->charResource = SpriteResourceCollection_New(param3, 0, heapID);
    v0->paletteResource = SpriteResourceCollection_New(param4, 1, heapID);
    v0->cellResource = SpriteResourceCollection_New(param5, 2, heapID);
    v0->animationResource = SpriteResourceCollection_New(param6, 3, heapID);
    v0->unk_1B0 = Heap_Alloc(heapID, (sizeof(SlotsMinigame_SpriteResourceReference)) * param3);
    v0->unk_1B4 = Heap_Alloc(heapID, (sizeof(SlotsMinigame_SpriteResourceReference)) * param4);
    v0->unk_1B8 = Heap_Alloc(heapID, (sizeof(SlotsMinigame_SpriteResourceReference)) * param5);
    v0->unk_1BC = Heap_Alloc(heapID, (sizeof(SlotsMinigame_SpriteResourceReference)) * param6);

    {
        u32 v1;

        for (v1 = 0; v1 < param3; v0->unk_1B0[v1].id = param7, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < param4; v0->unk_1B4[v1].id = param8, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < param5; v0->unk_1B8[v1].id = param9, v1++) {
            (void)0;
        }

        for (v1 = 0; v1 < param6; v0->unk_1BC[v1].id = param10, v1++) {
            (void)0;
        }
    }

    return v0;
}

void ov101_021D7FB4(SlotsMinigame_SpriteResourceManager *param0)
{
    u32 v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        if (param0->unk_1B0[v0].id != param0->unk_08) {
            SpriteTransfer_ResetCharTransfer(param0->unk_1B0[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < param0->unk_05; v0++) {
        if (param0->unk_1B4[v0].id != param0->unk_09) {
            SpriteTransfer_ResetPlttTransfer(param0->unk_1B4[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < param0->unk_06; v0++) {
        if (param0->unk_1B8[v0].id != param0->unk_0A) {
            SpriteResource_ReleaseData(param0->unk_1B8[v0].spriteResource);
        }
    }

    for (v0 = 0; v0 < param0->unk_07; v0++) {
        if (param0->unk_1BC[v0].id != param0->unk_0B) {
            SpriteResource_ReleaseData(param0->unk_1BC[v0].spriteResource);
        }
    }

    SpriteResourceCollection_Delete(param0->charResource);
    SpriteResourceCollection_Delete(param0->paletteResource);
    SpriteResourceCollection_Delete(param0->cellResource);
    SpriteResourceCollection_Delete(param0->animationResource);
    Heap_Free(param0->unk_1B0);
    Heap_Free(param0->unk_1B4);
    Heap_Free(param0->unk_1B8);
    Heap_Free(param0->unk_1BC);
    VramTransfer_Free();
    CellTransfer_Free(param0->unk_19C);
    SpriteList_DeleteAll(param0->spriteList);
    SpriteList_Delete(param0->spriteList);
    Heap_Free(param0);
}

void ov101_021D80D4(SlotsMinigame_SpriteResourceManager *param0)
{
    SpriteList_Update(param0->spriteList);
    CellTransfer_Update();
}

void ov101_021D80E4(SlotsMinigame_SpriteResourceManager *param0, u32 param1, NARC *param2, u32 param3, u32 param4)
{
    u32 v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        if (param0->unk_1B0[v0].id == param0->unk_08) {
            param0->unk_1B0[v0].id = param4;
            param0->unk_1B0[v0].unk_02 = 0;
            param0->unk_1B0[v0].spriteResource = SpriteResourceCollection_AddTilesFrom(param0->charResource, param2, param3, 0, param4, param1, param0->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ov101_021D814C(SlotsMinigame_SpriteResourceManager *param0, u32 param1)
{
    u32 v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        if (param0->unk_1B0[v0].id == param1) {
            SpriteTransfer_RequestCharAtEnd(param0->unk_1B0[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ov101_021D8180(SlotsMinigame_SpriteResourceManager *param0, u32 param1)
{
    u32 v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        if (param0->unk_1B0[v0].id == param1) {
            SpriteResource_ReleaseData(param0->unk_1B0[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ov101_021D81B4(SlotsMinigame_SpriteResourceManager *param0, u32 param1, NARC *param2, u32 param3, u32 param4)
{
    u32 v0;

    for (v0 = 0; v0 < param0->unk_04; v0++) {
        if (param0->unk_1B4[v0].id == param0->unk_09) {
            param0->unk_1B4[v0].id = param4;
            param0->unk_1B4[v0].unk_02 = 0;
            param0->unk_1B4[v0].spriteResource = SpriteResourceCollection_AddPaletteFrom(param0->paletteResource, param2, param3, 0, param4, param1, 1, param0->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_FreePaletteData(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->unk_05; v0++) {
        if (spriteResourceManager->unk_1B4[v0].id == id) {
            SpriteTransfer_RequestPlttFreeSpace(spriteResourceManager->unk_1B4[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_FreeSpriteResourceData(SlotsMinigame_SpriteResourceManager *spriteResourceManager, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->unk_05; v0++) {
        if (spriteResourceManager->unk_1B4[v0].id == id) {
            SpriteResource_ReleaseData(spriteResourceManager->unk_1B4[v0].spriteResource);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_LoadSpriteResource0(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->unk_04; v0++) {
        if (spriteResourceManager->unk_1B8[v0].id == spriteResourceManager->unk_0A) {
            spriteResourceManager->unk_1B8[v0].id = id;
            spriteResourceManager->unk_1B8[v0].unk_02 = 0;
            spriteResourceManager->unk_1B8[v0].spriteResource = SpriteResourceCollection_AddFrom(spriteResourceManager->cellResource, narc, memberIndex, 0, id, 2, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void SlotsMinigame_SpriteResourceManager_LoadSpriteResource1(SlotsMinigame_SpriteResourceManager *spriteResourceManager, NARC *narc, u32 memberIndex, u32 id)
{
    u32 v0;

    for (v0 = 0; v0 < spriteResourceManager->unk_04; v0++) {
        if (spriteResourceManager->unk_1BC[v0].id == spriteResourceManager->unk_0B) {
            spriteResourceManager->unk_1BC[v0].id = id;
            spriteResourceManager->unk_1BC[v0].unk_02 = 0;
            spriteResourceManager->unk_1BC[v0].spriteResource = SpriteResourceCollection_AddFrom(spriteResourceManager->animationResource, narc, memberIndex, 0, id, 3, spriteResourceManager->heapID);
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ov101_021D8358(SlotsMinigame_SpriteResourceManager *param0, u32 param1, u32 param2, u32 param3, u32 param4)
{
    u32 v0;

    if (param1 != param0->unk_08) {
        for (v0 = 0; v0 < param0->unk_04; v0++) {
            if (param0->unk_1B0[v0].id == param1) {
                SpriteTransfer_ResetCharTransfer(param0->unk_1B0[v0].spriteResource);
                SpriteResourceCollection_Remove(param0->charResource, param0->unk_1B0[v0].spriteResource);
                param0->unk_1B0[v0].id = param0->unk_08;
                break;
            }
        }
    }

    if (param2 != param0->unk_09) {
        for (v0 = 0; v0 < param0->unk_05; v0++) {
            if (param0->unk_1B4[v0].id == param2) {
                SpriteTransfer_ResetPlttTransfer(param0->unk_1B4[v0].spriteResource);
                SpriteResourceCollection_Remove(param0->paletteResource, param0->unk_1B4[v0].spriteResource);
                param0->unk_1B4[v0].id = param0->unk_09;
                break;
            }
        }
    }

    if (param3 != param0->unk_0A) {
        for (v0 = 0; v0 < param0->unk_06; v0++) {
            if (param0->unk_1B8[v0].id == param3) {
                SpriteResource_ReleaseData(param0->unk_1B8[v0].spriteResource);
                SpriteResourceCollection_Remove(param0->cellResource, param0->unk_1B8[v0].spriteResource);
                param0->unk_1B8[v0].id = param0->unk_0A;
                break;
            }
        }
    }

    if (param4 != param0->unk_0B) {
        for (v0 = 0; v0 < param0->unk_07; v0++) {
            if (param0->unk_1BC[v0].id == param4) {
                SpriteResource_ReleaseData(param0->unk_1BC[v0].spriteResource);
                SpriteResourceCollection_Remove(param0->animationResource, param0->unk_1BC[v0].spriteResource);
                param0->unk_1BC[v0].id = param0->unk_0B;
                break;
            }
        }
    }
}

void SlotsMinigame_SpriteResourceManager_CreateSprite(SlotsMinigame_SpriteResourceManager *spriteResourceManager, SlotsMinigame_Sprite *slotsMinigameSprite, const VecFx32 *positionVector, u32 vramType, int vramTransfer, u32 charResourceID, u32 paletteResourceID, u32 cellResourceID, u32 animationResourceID, int priority, int param10)
{
    SpriteResourcesHeader v0;
    SpriteListTemplate v1;
    Sprite *v2;

    if (animationResourceID == spriteResourceManager->unk_0B) {
        animationResourceID = 0xffffffff;
    }

    SpriteResourcesHeader_Init(
        &v0, charResourceID, paletteResourceID, cellResourceID, animationResourceID, 0xffffffff, 0xffffffff, vramTransfer, priority, spriteResourceManager->charResource, spriteResourceManager->paletteResource, spriteResourceManager->cellResource, spriteResourceManager->animationResource, NULL, NULL);

    if (vramTransfer == 1) {
        slotsMinigameSprite->imageProxy = v0.imageProxy;
        slotsMinigameSprite->hasImageProxy = 1;
    } else {
        slotsMinigameSprite->hasImageProxy = 0;
    }

    v1.list = spriteResourceManager->spriteList;
    v1.resourceData = &v0;
    v1.position = *positionVector;
    v1.priority = param10;
    v1.vramType = vramType;
    v1.heapID = spriteResourceManager->heapID;

    slotsMinigameSprite->sprite = SpriteList_Add(&v1);
    GF_ASSERT(slotsMinigameSprite->sprite != NULL);
}

void SlotsMinigame_DeleteSprite(SlotsMinigame_Sprite *sprite)
{
    if (sprite->hasImageProxy == 1) {
        SpriteTransfer_DeleteCharTransfer(sprite->imageProxy);
    }

    Sprite_Delete(sprite->sprite);
    sprite->sprite = NULL;
}

void SlotsMinigame_Sprite_GetPosition(Sprite *sprite, VecFx32 *outVector)
{
    const VecFx32 *v0 = Sprite_GetPosition(sprite);
    *outVector = *v0;
}

void SlotsMinigame_Sprite_GetAffineScale(Sprite *sprite, VecFx32 *outVector)
{
    const VecFx32 *v0 = Sprite_GetAffineScale(sprite);
    *outVector = *v0;
}
