#include "overlay101/ov101_021D59AC.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

#include "overlay101/ov101_021D1A28.h"
#include "overlay101/ov101_021D7E48.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D8544.h"
#include "overlay101/struct_ov101_021D93D4.h"

#include "enums.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "cno_debug.h"

typedef struct {
    SlotsMinigame_WinSymbolPopupState state;
    u32 step;
    u32 done;
    vu32 vblankFlag;
    SlotsMinigame_SymbolVariant symbolVariant;
    VecFx32 startPosition;
    VecFx32 endPosition;
    u32 moveFrame;
    u32 frameCounter;
    int unused;
    Overlay101State *overlayState;
    SlotsMinigame_Sprite sprite;
} SlotsMinigame_WinSymbolPopupContext;

typedef struct {
    Overlay101State *overlayState;
    fx32 yOffset;
    SlotsMinigame_ReelIndex reelIndex;
} SlotsMinigame_ReelSymbolContext;

typedef struct {
    SlotsMinigame_ReelSymbolContext unk_00;
    SlotsMinigame_Sprite unk_0C;
} UnkStruct_ov101_021D5A64;

typedef struct {
    Overlay101State *unk_00;
    u32 unk_04;
    u32 unk_08;
    SlotsMinigame_Sprite unk_0C;
} UnkStruct_ov101_021D5B9C;

typedef struct {
    Overlay101State *unk_00;
    u32 unk_04;
    u32 unk_08;
    SlotsMinigame_Sprite unk_0C;
} UnkStruct_ov101_021D5CD4;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    vu32 unk_0C;
    Overlay101State *unk_10;
    SlotsMinigame_Sprite unk_14;
} UnkStruct_ov101_021D65F4;

typedef struct {
    u32 unk_00;
    SlotsMinigame_ClefairyState unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    int unk_14;
    SlotsMinigame_ClefairyVariant unk_18;
    void *unk_1C;
    Overlay101State *unk_20;
    SlotsMinigame_Sprite unk_24;
} UnkStruct_ov101_021D66D0;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    vu32 unk_10;
    VecFx32 unk_14;
    VecFx32 unk_20;
    Overlay101State *unk_2C;
    SlotsMinigame_Sprite unk_30;
    SlotsMinigame_Sprite unk_3C;
} UnkStruct_ov101_021D6D10;

typedef struct {
    Overlay101State *overlayState;
    SlotsMinigame_Sprite minigameSprite;
} SlotsMinigame_Play_LeftIndicatorSprite;

typedef struct {
    int unk_00;
    Overlay101State *overlayState;
    SlotsMinigame_Sprite minigameSprite;
} SlotsMinigame_Play_WinTextEffectSprite;

typedef struct {
    Overlay101State *overlayState;
    SlotsMinigame_Sprite minigameSprite;
} SlotsMinigame_Play_RightIndicatorSprite;

typedef struct {
    int unk_00;
    Overlay101State *overlayState;
    SlotsMinigame_Sprite minigameSprite;
} SlotsMinigame_Play_BonusTextEffectSprite;

typedef struct {
    Overlay101State *overlayState;
    SlotsMinigame_Sprite spriteArray[2];
} SlotsMinigame_Play_RemainingSpinsCounter;

typedef struct {
    Overlay101State *overlayState;
    SlotsMinigame_Sprite spriteArray[5];
} SlotsMinigame_Play_BonusPayoutCounter;

typedef struct {
    SlotsMinigame_NumberDisplayType unk_00;
    u32 unk_04;
    u32 unk_08;
    int unk_0C;
    int unk_10;
    Overlay101State *unk_14;
    SlotsMinigame_Sprite unk_18[5];
} UnkStruct_ov101_021D7984;

typedef struct {
    int unk_00;
    int unk_04;
    Overlay101State *unk_08;
    SlotsMinigame_Sprite unk_0C[3];
} UnkStruct_ov101_021D7A00;

typedef struct {
    int state;
    int done;
    int vblankStage;
    int frameCounter;
    int blinkCount;
    int finished;
    SlotsMinigame_ReelSymbol winningSymbol;
    SlotsMinigame_Payline winningLine;
    SlotsMinigame_Sprite spriteArray[3];
    Overlay101State *overlayState;
} SlotsMinigame_Play_State;

static void ov101_021D630C(SlotsMinigame_WinSymbolPopupContext *param0, SlotsMinigame_SymbolVariant param1);
static void ov101_021D63A4(Overlay101State *param0);
static void ov101_021D63BC(SysTask *param0, void *param1);
static void ov101_021D63E8(SysTask *param0, void *param1);
static void ov101_021D6410(Overlay101State *param0, SlotsMinigame_Sprite *param1, const VecFx32 *param2);
static void ov101_021D65F4(UnkStruct_ov101_021D65F4 *param0);
static void SlotsMinigame_Play_InitVBlankCallbacks(SlotsMinigame_Play_State *param0);

static const OverworldAnimManagerFuncs Unk_ov101_021D91DC;
static const OverworldAnimManagerFuncs Unk_ov101_021D91F0;
static const int Unk_ov101_021D927C[6];
static const fx32 Unk_ov101_021D937C[10];
static const fx32 Unk_ov101_021D9354[10];
static const UnkStruct_ov101_021D93D4 Unk_ov101_021D93D4[SLOTSMINIGAME_SYMBOL_VARIANT_05];
static const UnkStruct_ov101_021D93D4 Unk_ov101_021D93A4[SLOTSMINIGAME_CLEFAIRY_VARIANT_03];

void SlotsMinigame_Play_InitReelSymbolAnimationManagers(Overlay101State *param0)
{
	REC_LOG1(param0);
    SlotsMinigame_ReelIndex v0;
    fx32 v1, v2;
    OverworldAnimManager *v3;
    SlotsMinigame_ReelSymbolContext v4;
    VecFx32 v5 = { 0, 0, 0 };

    v4.overlayState = param0;

    for (v0 = 0, v1 = (FX32_ONE * (40 + 28)); v0 < 3; v0++, v1 += (FX32_ONE * 60)) {
        for (v2 = 0; v2 < (FX32_ONE * 160); v2 += (FX32_ONE * 32)) {
            v5.x = v1;
            v4.reelIndex = v0;
            v4.yOffset = v2;
            v3 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D91DC, &v5, 0, &v4, 139);
        }
    }
	RET_LOG0();
}

static int ov101_021D5A0C(OverworldAnimManager *param0, void *param1)
{
	REC_LOG2(param0,param1);
    VecFx32 v0;
    UnkStruct_ov101_021D5A64 *v1 = param1;
    const SlotsMinigame_ReelSymbolContext *v2 = OverworldAnimManager_GetUserData(param0);

    v1->unk_00 = *v2;

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->unk_00.overlayState->spriteResourceManager, &v1->unk_0C, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 0, 0, 0, 0, 3, 2);
    Sprite_SetAnimateFlag(v1->unk_0C.sprite, 1);

	RET_LOG1(1);
    return 1;
}

static void ov101_021D5A64(OverworldAnimManager *param0, void *param1)
{
	REC_LOG2(param0,param1);
    UnkStruct_ov101_021D5A64 *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->unk_0C);
	RET_LOG0();
}

static void ov101_021D5A70(OverworldAnimManager *param0, void *param1)
{
	REC_LOG2(param0,param1);
    int v0;
    u32 v1;
    fx32 v2;
    VecFx32 v3;
    UnkStruct_ov101_021D5A64 *v4 = param1;

    v0 = v4->unk_00.reelIndex;
    v2 = v4->unk_00.overlayState->reelPositions[v0] + v4->unk_00.yOffset;
    v2 %= (FX32_ONE * 160);

    OverworldAnimManager_GetPosition(param0, &v3);
    v3.y = v2 + (FX32_ONE * 16) + v4->unk_00.overlayState->reelYOffsets[v0];
    Sprite_SetPosition(v4->unk_0C.sprite, &v3);

    v2 = ((v2) / 32);
    v1 = Unk_ov101_021D927C[SlotsMinigame_GetReelSymbolAtOffset(v4->unk_00.overlayState, v0, ((v2) / FX32_ONE))];

    if (v1 != Sprite_GetActiveAnim(v4->unk_0C.sprite)) {
        Sprite_SetAnim(v4->unk_0C.sprite, v1);
        Sprite_SetAnimFrame(v4->unk_0C.sprite, 0);
    }
	RET_LOG0();
}

static void SlotsMinigame_Play_Nooop(OverworldAnimManager *unusedState, void *unusedPointer)
{
    UnkStruct_ov101_021D5A64 *v0 = unusedPointer;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D91DC = {
    sizeof(UnkStruct_ov101_021D5A64),
    ov101_021D5A0C,
    ov101_021D5A64,
    ov101_021D5A70,
    SlotsMinigame_Play_Nooop
};

void SlotsMinigame_Play_InitCoinCounter(Overlay101State *param0)
{
	REC_LOG1(param0);
    u32 v0;
    VecFx32 v1 = { (FX32_ONE * 108), (FX32_ONE * 180), 0 };

    for (v0 = 1; v0 < 100000; v0 *= 10, v1.x -= (FX32_ONE * 8)) {
        OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D91F0, &v1, v0, param0, 141);
    }
	RET_LOG0();
}

static int SlotsMinigame_Play_UpdateSprite0C(OverworldAnimManager *param0, void *param1)
{
	REC_LOG2(param0,param1);
    VecFx32 v0;
    UnkStruct_ov101_021D5B9C *v1 = param1;

    v1->unk_04 = OverworldAnimManager_GetUserInt(param0);
    v1->unk_08 = v1->unk_04 * 10;
    v1->unk_00 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->unk_00->spriteResourceManager, &v1->unk_0C, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 1, 1, 1, 1, 1, 1);
    Sprite_SetAnimateFlag(v1->unk_0C.sprite, 1);

	RET_LOG1(1);
    return 1;
}

static void SlotsMinigame_Play_DeleteSprite0C(OverworldAnimManager *unusedAnimationManager, void *pointerToObjectWithSprite0C)
{
    UnkStruct_ov101_021D5B9C *v0 = pointerToObjectWithSprite0C;
    SlotsMinigame_DeleteSprite(&v0->unk_0C);
}

static void SlotsMinigame_Play_UpdateSprites(OverworldAnimManager *animationManager, void *unknownSpriteDataObject)
{
    VecFx32 v0;
    UnkStruct_ov101_021D5B9C *v1 = unknownSpriteDataObject;
    u32 v2 = v1->unk_00->coins;

    if ((v1->unk_04 > 1) && (v2 < v1->unk_04)) {
        Sprite_SetDrawFlag(v1->unk_0C.sprite, FALSE);
        return;
    }

    Sprite_SetDrawFlag(v1->unk_0C.sprite, TRUE);

    v2 %= v1->unk_08;
    v2 /= v1->unk_04;

    if (v2 != Sprite_GetActiveAnim(v1->unk_0C.sprite)) {
        Sprite_SetAnim(v1->unk_0C.sprite, v2);
        Sprite_RestartAnim(v1->unk_0C.sprite);
    }

    OverworldAnimManager_GetPosition(animationManager, &v0);
    v0.x += Unk_ov101_021D937C[v2];
    Sprite_SetPosition(v1->unk_0C.sprite, &v0);
}

static void ov101_021D5C24(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5B9C *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D91F0 = {
    sizeof(UnkStruct_ov101_021D5B9C),
    SlotsMinigame_Play_UpdateSprite0C,
    SlotsMinigame_Play_DeleteSprite0C,
    SlotsMinigame_Play_UpdateSprites,
    ov101_021D5C24
};

static const OverworldAnimManagerFuncs Unk_ov101_021D9204;

void SlotsMinigame_Play_InitPayoutCounter(Overlay101State *param0)
{
    u32 v0;
    VecFx32 v1 = { (FX32_ONE * 180), (FX32_ONE * 180), 0 };

    for (v0 = 1; v0 < 100000; v0 *= 10, v1.x -= (FX32_ONE * 8)) {
        OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9204, &v1, v0, param0, 141);
    }
}

static int ov101_021D5C7C(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov101_021D5CD4 *v1 = param1;

    v1->unk_04 = OverworldAnimManager_GetUserInt(param0);
    v1->unk_08 = v1->unk_04 * 10;
    v1->unk_00 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->unk_00->spriteResourceManager, &v1->unk_0C, &v0, (NNS_G2D_VRAM_TYPE_2DMAIN), 0, 1, 1, 1, 1, 1, 1);
    Sprite_SetAnimateFlag(v1->unk_0C.sprite, 1);

    return 1;
}

static void ov101_021D5CD4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5CD4 *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->unk_0C);
}

static void ov101_021D5CE0(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    UnkStruct_ov101_021D5CD4 *v1 = param1;
    u32 v2 = v1->unk_00->currentPayout;

    if (v2 < v1->unk_04) {
        Sprite_SetDrawFlag(v1->unk_0C.sprite, FALSE);
        return;
    }

    Sprite_SetDrawFlag(v1->unk_0C.sprite, TRUE);

    v2 %= v1->unk_08;
    v2 /= v1->unk_04;

    if (v2 != Sprite_GetActiveAnim(v1->unk_0C.sprite)) {
        Sprite_SetAnim(v1->unk_0C.sprite, v2);
        Sprite_RestartAnim(v1->unk_0C.sprite);
    }

    OverworldAnimManager_GetPosition(param0, &v0);
    v0.x += Unk_ov101_021D9354[v2];
    Sprite_SetPosition(v1->unk_0C.sprite, &v0);
}

static void ov101_021D5D54(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5B9C *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9204 = {
    sizeof(UnkStruct_ov101_021D5CD4),
    ov101_021D5C7C,
    ov101_021D5CD4,
    ov101_021D5CE0,
    ov101_021D5D54
};

static const OverworldAnimManagerFuncs Unk_ov101_021D9218;
static int (*const *const Unk_ov101_021D9294[SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_07])(SlotsMinigame_WinSymbolPopupContext *);

OverworldAnimManager *SlotsMinigame_Play_InitWinSymbolPopupManager(Overlay101State *param0, SlotsMinigame_SymbolVariant param1)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 0), (FX32_ONE * 400), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9218, &v1, param1, param0, 134);
    return v0;
}

void SlotsMinigame_Play_SetWinSymbolPopupState(OverworldAnimManager *param0, SlotsMinigame_WinSymbolPopupState param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = OverworldAnimManager_GetFuncsContext(param0);

    v0->state = param1;
    v0->step = 0;
    v0->done = 0;
    v0->frameCounter = 0;
}

void SlotsMinigame_Play_SetWinSymbolPopupVisible(OverworldAnimManager *param0, int param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = OverworldAnimManager_GetFuncsContext(param0);

    if (param1 == 1) {
        Sprite_SetDrawFlag(v0->sprite.sprite, FALSE);
    } else {
        Sprite_SetDrawFlag(v0->sprite.sprite, TRUE);
    }
}

int SlotsMinigame_Play_IsWinSymbolPopupDone(OverworldAnimManager *param0)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->done;
}

static int ov101_021D5DD0(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = param1;

    v0->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    v0->symbolVariant = OverworldAnimManager_GetUserInt(param0);

    return 1;
}

static void ov101_021D5DE8(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = param1;

    if (v0->sprite.sprite != NULL) {
        ov101_021D63A4(v0->overlayState);
        SlotsMinigame_DeleteSprite(&v0->sprite);
    }
}

static void ov101_021D5E04(OverworldAnimManager *param0, void *param1)
{
    int v0;
    SlotsMinigame_WinSymbolPopupContext *v1 = param1;

    int (*const *v2)(SlotsMinigame_WinSymbolPopupContext *);

    do {
        v2 = Unk_ov101_021D9294[v1->state];
        v0 = v2[v1->step](v1);
    } while (v0 == 1);
}

static void ov101_021D5E24(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9218 = {
    sizeof(SlotsMinigame_WinSymbolPopupContext),
    ov101_021D5DD0,
    ov101_021D5DE8,
    ov101_021D5E04,
    ov101_021D5E24
};

static int ov101_021D5E28(SlotsMinigame_WinSymbolPopupContext *param0)
{
    ov101_021D630C(param0, param0->symbolVariant);
    param0->step++;
    return 0;
}

static int ov101_021D5E3C(SlotsMinigame_WinSymbolPopupContext *param0)
{
    if (param0->vblankFlag == 2) {
        param0->step++;
    }

    return 0;
}

static int ov101_021D5E4C(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 0), (FX32_ONE * (192 + 224)), 0 };

    ov101_021D6410(param0->overlayState, &param0->sprite, &v0);

    param0->done = 1;
    param0->step++;

    return 0;
}

static int ov101_021D5E80(SlotsMinigame_WinSymbolPopupContext *param0)
{
    return 0;
}

static int (*const Unk_ov101_021D911C[])(SlotsMinigame_WinSymbolPopupContext *work) = {
    ov101_021D5E28,
    ov101_021D5E3C,
    ov101_021D5E4C,
    ov101_021D5E80,
};

static int ov101_021D5E84(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 192)), 0 };
    VecFx32 v1 = { 0x2000, 0x2000, 0 };

    Sprite_SetAffineScale(param0->sprite.sprite, &v1);
    Sprite_SetAffineZRotation(param0->sprite.sprite, 0);
    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAnim(param0->sprite.sprite, 0);
    Sprite_SetAnimFrame(param0->sprite.sprite, 0);
    Sound_PlayEffect(SEQ_SE_DP_UG_020_sseq);

    param0->step++;
    return 0;
}

static int ov101_021D5EEC(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(param0->sprite.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(param0->sprite.sprite, &v1);

    v0.y -= (FX32_ONE * 3) + (FX32_ONE / 1);
    v1.x -= 0x1c7;
    v1.y -= 0x1c7;

    param0->frameCounter++;

    if (param0->frameCounter >= 9) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * 160));
        v1.x = 0x1000;
        v1.y = 0x1000;
        param0->frameCounter = 0;
        param0->step++;
    }

    Sprite_SetPosition(param0->sprite.sprite, &v0);
    Sprite_SetAffineScale(param0->sprite.sprite, &v1);

    return 0;
}

static int ov101_021D5F54(SlotsMinigame_WinSymbolPopupContext *param0)
{
    param0->frameCounter++;

    if (param0->frameCounter >= 3) {
        param0->frameCounter = 0;
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D912C[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D5E84, ov101_021D5EEC, ov101_021D5F54, ov101_021D5E80
};

static int ov101_021D5F70(SlotsMinigame_WinSymbolPopupContext *param0)
{
    Sprite_SetAnim(param0->sprite.sprite, 1);
    Sprite_RestartAnim(param0->sprite.sprite);
    Sprite_SetAnimateFlag(param0->sprite.sprite, 1);

    Sound_PlayEffect(SEQ_SE_DP_SLOT01_sseq);
    param0->step++;

    return 0;
}

static int ov101_021D5F9C(SlotsMinigame_WinSymbolPopupContext *param0)
{
    param0->frameCounter++;

    if (param0->frameCounter >= 4) {
        param0->frameCounter = 0;
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D9028[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D5F70, ov101_021D5F9C, ov101_021D5E80
};

static int ov101_021D5FB8(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };

    param0->startPosition = v1;

    Sprite_SetPosition(param0->sprite.sprite, &v1);
    Sprite_SetAffineScale(param0->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(param0->sprite.sprite, 0);
    Sprite_SetAnim(param0->sprite.sprite, 3);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->step++;
    return 1;
}

static int ov101_021D6020(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0;
    fx32 v1[8] = { (FX32_ONE * -8), (FX32_ONE * 0), (FX32_ONE * -6), (FX32_ONE * 0), (FX32_ONE * -4), (FX32_ONE * 0), (FX32_ONE * -2), (FX32_ONE * 0) };

    v0 = param0->startPosition;
    v0.y += v1[param0->frameCounter / 2];

    Sprite_SetPosition(param0->sprite.sprite, &v0);

    param0->frameCounter++;

    if (param0->frameCounter >= 16) {
        param0->frameCounter = 0;
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8F38[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D5FB8, ov101_021D6020, ov101_021D5E80
};

static int ov101_021D6084(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };

    param0->startPosition = v1;

    Sprite_SetPosition(param0->sprite.sprite, &v1);
    Sprite_SetAffineScale(param0->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(param0->sprite.sprite, 0);
    Sprite_SetAnim(param0->sprite.sprite, 4);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->step++;
    return 1;
}

static int ov101_021D60EC(SlotsMinigame_WinSymbolPopupContext *param0)
{
    fx32 v0;
    VecFx32 v1, v2;

    SlotsMinigame_Sprite_GetPosition(param0->sprite.sprite, &v1);
    SlotsMinigame_Sprite_GetAffineScale(param0->sprite.sprite, &v2);

    v1.y += (FX32_ONE * 4);
    v2.x += 0x1c7;
    v2.y += 0x1c7;

    param0->frameCounter++;

    if (param0->frameCounter >= 10) {
        v1.y = ((FX32_ONE * 192) + (FX32_ONE * 256));
        v2.x = 0x1000;
        v2.y = 0x1000;
        param0->frameCounter = 0;
        param0->done = 1;
        param0->step++;
    }

    Sprite_SetPosition(param0->sprite.sprite, &v1);
    Sprite_SetAffineScale(param0->sprite.sprite, &v2);

    return 0;
}

static int (*const Unk_ov101_021D8FA4[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D6084, ov101_021D60EC, ov101_021D5E80
};

static int ov101_021D6158(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };
    VecFx32 v2 = { 0, 0, 0 };

    param0->startPosition = v1;
    param0->endPosition = v2;
    param0->frameCounter = 0;
    param0->unused = 0;
    param0->moveFrame = 0;
    param0->done = 1;

    Sprite_SetPosition(param0->sprite.sprite, &v1);
    Sprite_SetAffineScale(param0->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(param0->sprite.sprite, 0);
    Sprite_SetAnim(param0->sprite.sprite, 2);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->step++;
    return 1;
}

static int ov101_021D61E0(SlotsMinigame_WinSymbolPopupContext *param0)
{
    u32 v0[8] = { -16, 0, 16, 0, 16, 0, -16, 0 };
    fx32 v1[8] = { (FX32_ONE * -2), 0, (FX32_ONE * 2), 0, (FX32_ONE * 2), 0, (FX32_ONE * -2), 0 };
    u32 v2[8] = { 4, 1, 4, 8, 4, 1, 4, 8 };

    param0->moveFrame += v0[param0->unused];
    param0->startPosition.x += v1[param0->unused];
    param0->frameCounter++;

    if (param0->frameCounter >= v2[param0->unused]) {
        param0->unused++;

        if (param0->unused >= 8) {
            param0->unused = 0;
        }

        param0->frameCounter = 0;
    }

    Sprite_SetPosition(param0->sprite.sprite, &param0->startPosition);
    Sprite_SetAffineZRotation(param0->sprite.sprite, param0->moveFrame);

    return 0;
}

static int (*const Unk_ov101_021D8E90[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D6158, ov101_021D61E0, ov101_021D5E80
};

static int ov101_021D6288(SlotsMinigame_WinSymbolPopupContext *param0)
{
    VecFx32 v0 = { 0x1000, 0x1000, 0 };
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 160)), 0 };
    VecFx32 v2 = { 0, 0, 0 };

    param0->startPosition = v1;
    param0->endPosition = v2;
    param0->done = 1;

    Sprite_SetPosition(param0->sprite.sprite, &v1);
    Sprite_SetAffineScale(param0->sprite.sprite, &v0);
    Sprite_SetAffineZRotation(param0->sprite.sprite, 0);
    Sprite_SetAnim(param0->sprite.sprite, 2);
    Sprite_RestartAnim(param0->sprite.sprite);

    param0->step++;

    return 1;
}

static int (*const Unk_ov101_021D8E68[])(SlotsMinigame_WinSymbolPopupContext *) = {
    ov101_021D6288, ov101_021D5E80
};

static int (*const *const Unk_ov101_021D9294[SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_07])(SlotsMinigame_WinSymbolPopupContext *) = {
    Unk_ov101_021D911C, Unk_ov101_021D912C, Unk_ov101_021D9028, Unk_ov101_021D8F38, Unk_ov101_021D8FA4, Unk_ov101_021D8E90, Unk_ov101_021D8E68
};

static void ov101_021D630C(SlotsMinigame_WinSymbolPopupContext *param0, SlotsMinigame_SymbolVariant param1)
{
    SysTask *v0;
    Overlay101State *v1 = param0->overlayState;
    const UnkStruct_ov101_021D93D4 *v2;

    GF_ASSERT(param1 < SLOTSMINIGAME_SYMBOL_VARIANT_05);
    v2 = &Unk_ov101_021D93D4[param1];

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->unk_00, 2);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->unk_04, 2);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, v2->unk_08, 2);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, v2->unk_0C, 2);

    v0 = SysTask_ExecuteOnVBlank(ov101_021D63BC, param0, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(ov101_021D63E8, param0, 257);
    GF_ASSERT(v0 != NULL);
}

static void ov101_021D63A4(Overlay101State *param0)
{
    SlotsMinigame_SpriteResourceManager_FreeAll(param0->spriteResourceManager, 2, 2, 2, 2);
}

static void ov101_021D63BC(SysTask *param0, void *param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = param1;
    Overlay101State *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 2);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 2);

    v0->vblankFlag = 1;

    SysTask_Done(param0);
}

static void ov101_021D63E8(SysTask *param0, void *param1)
{
    SlotsMinigame_WinSymbolPopupContext *v0 = param1;
    Overlay101State *v1 = v0->overlayState;

    if (v0->vblankFlag == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 2);
        v0->vblankFlag = 2;
        SysTask_Done(param0);
    }
}

static void ov101_021D6410(Overlay101State *param0, SlotsMinigame_Sprite *param1, const VecFx32 *param2)
{
    VecFx32 v0 = { 0, 0, 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    SlotsMinigame_SpriteResourceManager_CreateSprite(param0->spriteResourceManager, param1, param2, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 2, 2, 2, 2, 2, 7);

    Sprite_SetAffineOverwriteMode(param1->sprite, 2);
    Sprite_SetAffineTranslation(param1->sprite, &v0);
    Sprite_SetAffineScale(param1->sprite, &v1);
    Sprite_SetAffineZRotation(param1->sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(param1->sprite, 1);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9150;

OverworldAnimManager *SlotsMinigame_Play_InitLeverManager(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 16))), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9150, &v1, 0, param0, 135);
    return v0;
}

static int ov101_021D64BC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;

    v0->unk_10 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    ov101_021D65F4(v0);

    return 1;
}

static void ov101_021D64D0(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;

    if (v0->unk_14.sprite != NULL) {
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->unk_10->spriteResourceManager, 3, 3, 3, 3);
        SlotsMinigame_DeleteSprite(&v0->unk_14);
    }
}

static void ov101_021D64FC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;

    switch (v0->unk_00) {
    case 0:
        if (v0->unk_0C != 2) {
            return;
        }

        {
            VecFx32 v1;

            OverworldAnimManager_GetPosition(param0, &v1);
            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->unk_10->spriteResourceManager, &v0->unk_14, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 3, 3, 3, 3, 2, 5);
            Sprite_SetAnimateFlag(v0->unk_14.sprite, 1);

            v0->unk_00++;
        }
    case 1:
        v0->unk_08++;

        if (v0->unk_08 < 15) {
            return;
        }

        v0->unk_00++;
        v0->unk_04 = 1;
        break;
    case 2:
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->unk_10->spriteResourceManager, 3, 3, 3, 3);
        SlotsMinigame_DeleteSprite(&v0->unk_14);
        v0->unk_00++;
    case 3:
        break;
    }
}

static void ov101_021D659C(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9150 = {
    sizeof(UnkStruct_ov101_021D65F4),
    ov101_021D64BC,
    ov101_021D64D0,
    ov101_021D64FC,
    ov101_021D659C
};

static void ov101_021D65A0(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;
    Overlay101State *v1 = v0->unk_10;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 3);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 3);

    v0->unk_0C = 1;

    SysTask_Done(param0);
}

static void ov101_021D65CC(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D65F4 *v0 = param1;
    Overlay101State *v1 = v0->unk_10;

    if (v0->unk_0C == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 3);
        v0->unk_0C = 2;
        SysTask_Done(param0);
    }
}

static void ov101_021D65F4(UnkStruct_ov101_021D65F4 *param0)
{
    SysTask *v0;
    Overlay101State *v1 = param0->unk_10;

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 44, 3);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 47, 3);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 45, 3);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 46, 3);

    v0 = SysTask_ExecuteOnVBlank(ov101_021D65A0, param0, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(ov101_021D65CC, param0, 257);
    GF_ASSERT(v0 != NULL);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9164;
static int (*const *const Unk_ov101_021D9330[SLOTSMINIGAME_CLEFAIRY_STATE_09])(UnkStruct_ov101_021D66D0 *);

static void ov101_021D667C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D66D0 *v0 = param1;
    Overlay101State *v1 = v0->unk_20;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 4);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 4);

    v0->unk_10 = 1;
    SysTask_Done(param0);
}

static void ov101_021D66A8(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D66D0 *v0 = param1;
    Overlay101State *v1 = v0->unk_20;

    if (v0->unk_10 == 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 4);

        v0->unk_10 = 2;
        SysTask_Done(param0);
    }
}

static void ov101_021D66D0(UnkStruct_ov101_021D66D0 *param0)
{
    SysTask *v0;
    Overlay101State *v1 = param0->unk_20;
    const UnkStruct_ov101_021D93D4 *v2 = &Unk_ov101_021D93A4[param0->unk_18];

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->unk_00, 4);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, v2->unk_04, 4);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, v2->unk_08, 4);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, v2->unk_0C, 4);

    v0 = SysTask_ExecuteOnVBlank(ov101_021D667C, param0, 257);
    GF_ASSERT(v0 != NULL);

    v0 = SysTask_ExecuteAfterVBlank(ov101_021D66A8, param0, 257);
    GF_ASSERT(v0 != NULL);
}

OverworldAnimManager *SlotsMinigame_Play_InitClefairyManager(Overlay101State *overlayState, SlotsMinigame_ClefairyVariant userInt)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), (FX32_ONE * 160), 0 }; //128,160,0

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &Unk_ov101_021D9164, &v1, userInt, overlayState, 137);

    return v0;
}

void SlotsMinigame_Play_SetClefairyState(OverworldAnimManager *param0, SlotsMinigame_ClefairyState param1)
{
    UnkStruct_ov101_021D66D0 *v0 = OverworldAnimManager_GetFuncsContext(param0);

    v0->unk_04 = param1;
    v0->unk_08 = 0;
    v0->unk_0C = 0;
    v0->unk_14 = 0;
}

int SlotsMinigame_Play_IsClefairyDone(OverworldAnimManager *param0)
{
    UnkStruct_ov101_021D66D0 *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->unk_0C;
}

static int ov101_021D67BC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D66D0 *v0 = param1;

    v0->unk_20 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    v0->unk_18 = OverworldAnimManager_GetUserInt(param0);

    ov101_021D66D0(v0);

    return 1;
}

static void ov101_021D67DC(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D66D0 *v0 = param1;

    if (v0->unk_24.sprite != NULL) {
        Overlay101State *v1 = v0->unk_20;

        SlotsMinigame_SpriteResourceManager_FreeAll(v1->spriteResourceManager, 4, 4, 4, 4);
        SlotsMinigame_DeleteSprite(&v0->unk_24);
    }
}

static void ov101_021D6808(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D66D0 *v1 = param1;

    int (*const *v2)(UnkStruct_ov101_021D66D0 *);

    do {
        v2 = Unk_ov101_021D9330[v1->unk_04];
        v0 = v2[v1->unk_08](v1);
    } while (v0 == 1);
}

static void ov101_021D6828(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D66D0 *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9164 = {
    sizeof(UnkStruct_ov101_021D66D0),
    ov101_021D67BC,
    ov101_021D67DC,
    ov101_021D6808,
    ov101_021D6828
};

static int ov101_021D682C(UnkStruct_ov101_021D66D0 *param0)
{
    if (param0->unk_10 == 2) {
        VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 256)), 0 };
        VecFx32 v1 = { 0, 0, 0 };
        VecFx32 v2 = { 0x1000, 0x1000, 0 };

        SlotsMinigame_SpriteResourceManager_CreateSprite(param0->unk_20->spriteResourceManager, &param0->unk_24, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 4, 4, 4, 4, 2, 6);
        Sprite_SetAffineOverwriteMode(param0->unk_24.sprite, 2);
        Sprite_SetAffineTranslation(param0->unk_24.sprite, &v1);
        Sprite_SetAffineZRotation(param0->unk_24.sprite, CalcAngleRotationIdx_Wraparound(0));

        param0->unk_0C = 1;
        param0->unk_08++;
    }

    return 0;
}

static int SlotsMinigame_Play_AnimationStep_NoOp(UnkStruct_ov101_021D66D0 *param0)
{
    return 0;
}

static int (*const Unk_ov101_021D8E80[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D682C,
    SlotsMinigame_Play_AnimationStep_NoOp,
};

static int ov101_021D68AC(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x400, 0x400, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, 0);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 0);

    param0->unk_08++;
    return 0;
}

static int ov101_021D6908(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(param0->unk_24.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(param0->unk_24.sprite, &v1);

    v1.x += 0xc0;
    v1.y += 0xc0;

    param0->unk_14++;

    if (param0->unk_14 >= 16) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * (160 - 32)));
        v1.x = 0x1000;
        v1.y = 0x1000;
        param0->unk_14 = 0;
        param0->unk_08++;

        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    }

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    return 0;
}

static int ov101_021D6968(UnkStruct_ov101_021D66D0 *param0)
{
    Sprite_UpdateAnim(param0->unk_24.sprite, (FX32_ONE * 1));
    param0->unk_14++;

    if (param0->unk_14 >= 9) {
        param0->unk_14 = 0;
        param0->unk_08++;
        param0->unk_0C = 1;
    }

    return 0;
}

static int (*const Unk_ov101_021D910C[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D68AC, ov101_021D6908, ov101_021D6968, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6994(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, 0);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 0);
    Sound_PlayEffect(SEQ_SE_DP_SLOT02_sseq);

    param0->unk_08++;
    return 0;
}

static int ov101_021D69FC(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0, v1;

    SlotsMinigame_Sprite_GetPosition(param0->unk_24.sprite, &v0);
    SlotsMinigame_Sprite_GetAffineScale(param0->unk_24.sprite, &v1);

    v1.x -= 0x180;
    v1.y -= 0x180;

    param0->unk_14++;

    if (param0->unk_14 >= 8) {
        v0.y = ((FX32_ONE * 192) + (FX32_ONE * 272));
        v1.x = 0x1000;
        v1.y = 0x1000;
        param0->unk_14 = 0;
        param0->unk_08++;
        param0->unk_0C = 1;
    }

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);

    return 0;
}

static int (*const Unk_ov101_021D9064[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6994, ov101_021D69FC, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6A60(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 0);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 0);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, 0);
    Sprite_RestartAnim(param0->unk_24.sprite);

    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int (*const Unk_ov101_021D8E58[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6A60, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6AC8(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, FX32_ONE / 2);

    if (Sprite_GetActiveAnim(param0->unk_24.sprite) != 2) {
        Sprite_SetAnim(param0->unk_24.sprite, 2);
        Sprite_RestartAnim(param0->unk_24.sprite);
    }

    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int (*const Unk_ov101_021D8E88[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6AC8, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6B3C(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 5);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->unk_24.sprite);

    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int (*const Unk_ov101_021D8E78[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6B3C, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6BA4(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 4);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->unk_24.sprite);

    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int (*const Unk_ov101_021D8E70[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6BA4, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6C0C(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnim(param0->unk_24.sprite, 3);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 1);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, FX32_ONE);
    Sprite_RestartAnim(param0->unk_24.sprite);

    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int (*const Unk_ov101_021D8E60[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6C0C, SlotsMinigame_Play_AnimationStep_NoOp
};

static int ov101_021D6C74(UnkStruct_ov101_021D66D0 *param0)
{
    VecFx32 v0 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * (160 - 32))), 0 };
    VecFx32 v1 = { 0x1000, 0x1000, 0 };

    Sprite_SetAffineScale(param0->unk_24.sprite, &v1);
    Sprite_SetPosition(param0->unk_24.sprite, &v0);
    Sprite_SetAnimateFlag(param0->unk_24.sprite, 0);
    Sprite_SetAnimSpeed(param0->unk_24.sprite, FX32_ONE);

    Sprite_SetAnim(param0->unk_24.sprite, 5);
    Sprite_RestartAnim(param0->unk_24.sprite);

    param0->unk_14 = 0;
    param0->unk_0C = 1;
    param0->unk_08++;

    return 0;
}

static int ov101_021D6CE0(UnkStruct_ov101_021D66D0 *param0)
{
    Sprite_UpdateAnim(param0->unk_24.sprite, FX32_ONE);

    if (Sprite_IsAnimated(param0->unk_24.sprite) == 0) {
        param0->unk_14++;

        if (param0->unk_14 >= 8) {
            param0->unk_14 = 0;
            Sprite_RestartAnim(param0->unk_24.sprite);
        }
    }

    return 0;
}

static int (*const Unk_ov101_021D8ED8[])(UnkStruct_ov101_021D66D0 *) = {
    ov101_021D6C74, ov101_021D6CE0, SlotsMinigame_Play_AnimationStep_NoOp
};

static int (*const *const Unk_ov101_021D9330[SLOTSMINIGAME_CLEFAIRY_STATE_09])(UnkStruct_ov101_021D66D0 *) = {
    Unk_ov101_021D8E80, Unk_ov101_021D910C, Unk_ov101_021D9064, Unk_ov101_021D8E58, Unk_ov101_021D8E88, Unk_ov101_021D8E78, Unk_ov101_021D8E70, Unk_ov101_021D8E60, Unk_ov101_021D8ED8
};

static const OverworldAnimManagerFuncs Unk_ov101_021D9178;

static void ov101_021D6D10(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;
    Overlay101State *v1 = v0->unk_2C;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 5);
    SlotsMinigame_SpriteResourceManager_RequestPalette(v1->spriteResourceManager, 5);

    v0->unk_10 = 1;

    SysTask_Done(param0);
}

static void ov101_021D6D3C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;
    Overlay101State *v1 = v0->unk_2C;

    if (v0->unk_10 = 1) {
        SlotsMinigame_SpriteResourceManager_FreePalette(v1->spriteResourceManager, 5);
        v0->unk_10 = 2;
        SysTask_Done(param0);
    }
}

static void ov101_021D6D68(UnkStruct_ov101_021D6D10 *param0)
{
    SysTask *v0;
    Overlay101State *v1 = param0->unk_2C;

    SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 56, 5);
    SlotsMinigame_SpriteResourceManager_LoadPalettes(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DSUB), v1->narc, 59, 5);
    SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 57, 5);
    SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 58, 5);

    v0 = SysTask_ExecuteOnVBlank(ov101_021D6D10, param0, 257);
    GF_ASSERT(v0 != NULL);
    v0 = SysTask_ExecuteAfterVBlank(ov101_021D6D3C, param0, 257);
    GF_ASSERT(v0 != NULL);
}

OverworldAnimManager *SlotsMinigame_Play_InitCurtainManager(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9178, &v1, 0, param0, 136);
    return v0;
}

int SlotsMinigame_Play_IsCurtainDone(OverworldAnimManager *param0)
{
    UnkStruct_ov101_021D6D10 *v0 = OverworldAnimManager_GetFuncsContext(param0);

    return v0->unk_04;
}

static int ov101_021D6E28(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;

    v0->unk_2C = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    ov101_021D6D68(v0);
    return 1;
}

static void ov101_021D6E3C(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;

    if (v0->unk_30.sprite != NULL) {
        SlotsMinigame_SpriteResourceManager_FreeAll(v0->unk_2C->spriteResourceManager, 5, 5, 5, 5);
        SlotsMinigame_DeleteSprite(&v0->unk_30);

        if (v0->unk_3C.sprite != NULL) {
            SlotsMinigame_DeleteSprite(&v0->unk_3C);
        }
    }
}

static void ov101_021D6E78(OverworldAnimManager *param0, fx32 param1, fx32 param2, fx32 param3, fx32 param4, Sprite *param5, int param6)
{
    VecFx32 v0, v1;

    OverworldAnimManager_GetPosition(param0, &v0);
    v0.x += param3;
    v0.y += param4;
    OverworldAnimManager_SetPosition(param0, &v0);

    if (param6 == 0) {
        v1.x = param1 + v0.x;
    } else {
        v1.x = param1 - v0.x;
    }

    v1.y = param2 - v0.y;
    Sprite_SetPosition(param5, &v1);
}

static void ov101_021D6EC8(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;

    switch (v0->unk_00) {
    case 0:
        if (v0->unk_10 != 2) {
            return;
        }

        {
            VecFx32 v1 = { 0, ((FX32_ONE * 192) + (FX32_ONE * 256)), 0 };

            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->unk_2C->spriteResourceManager, &v0->unk_30, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            SlotsMinigame_SpriteResourceManager_CreateSprite(v0->unk_2C->spriteResourceManager, &v0->unk_3C, &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 1, 5, 5, 5, 5, 2, 4);
            Sprite_SetFlipMode(v0->unk_3C.sprite, 1);
            v0->unk_00++;
        }
    case 1: {
        int v2 = 0;
        VecFx32 v3, v4;

        OverworldAnimManager_GetPosition(param0, &v3);

        v3.x += (FX32_ONE * 8);
        v3.y += (FX32_ONE * 8);

        if (v3.x >= (FX32_ONE * 64)) {
            v3.x = (FX32_ONE * 64);
            v2++;
        }

        if (v3.y >= (FX32_ONE * 56)) {
            v3.y = (FX32_ONE * 64);
            v2++;
        }

        OverworldAnimManager_SetPosition(param0, &v3);

        v4.x = (FX32_ONE * -32) + v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->unk_30.sprite, &v4);

        v4.x = (FX32_ONE * 288) - v3.x;
        v4.y = ((FX32_ONE * 192) + (FX32_ONE * 228)) - v3.y;

        Sprite_SetPosition(v0->unk_3C.sprite, &v4);

        if (v2 == 2) {
            v0->unk_00++;
        }
    } break;
    case 2:
        v0->unk_08++;

        if (v0->unk_08 < 8) {
            break;
        }

        v0->unk_08 = 0;
        v0->unk_00++;
    case 3:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_30.sprite, 0);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 4:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_30.sprite, 0);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 5:
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_3C.sprite, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 6:
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_3C.sprite, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;

            v0->unk_0C++;

            if (v0->unk_0C < 2) {
                v0->unk_00 = 3;
            } else {
                v0->unk_0C = 0;
                v0->unk_00++;
            }
        }
        break;
    case 7:
        v0->unk_08++;

        if (v0->unk_08 < 8) {
            break;
        }

        v0->unk_08 = 0;
        v0->unk_00++;
    case 8:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -2), (FX32_ONE * -4), v0->unk_30.sprite, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.sprite, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;
            v0->unk_00++;
        }
        break;
    case 9:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 2), (FX32_ONE * 4), v0->unk_30.sprite, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.sprite, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            v0->unk_08 = 0;

            v0->unk_0C++;

            if (v0->unk_0C < 2) {
                v0->unk_00 = 8;
            } else {
                v0->unk_0C = 0;
                v0->unk_00++;
            }
        }
        break;
    case 10:
        ov101_021D6E78(param0, (FX32_ONE * -32), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * -8), (FX32_ONE * -8), v0->unk_30.sprite, 0);
        ov101_021D6E78(param0, (FX32_ONE * 288), ((FX32_ONE * 192) + (FX32_ONE * 228)), (FX32_ONE * 0), (FX32_ONE * 0), v0->unk_3C.sprite, 1);

        v0->unk_08++;

        if (v0->unk_08 >= 4) {
            SlotsMinigame_DeleteSprite(&v0->unk_30);
            SlotsMinigame_DeleteSprite(&v0->unk_3C);
            SlotsMinigame_SpriteResourceManager_FreeAll(v0->unk_2C->spriteResourceManager, 5, 5, 5, 5);
        }

        v0->unk_00++;
        v0->unk_04 = 1;
    }
}

static void ov101_021D7224(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D6D10 *v0 = param1;
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9178 = {
    sizeof(UnkStruct_ov101_021D6D10),
    ov101_021D6E28,
    ov101_021D6E3C,
    ov101_021D6EC8,
    ov101_021D7224
};

static const OverworldAnimManagerFuncs Unk_ov101_021D918C;

OverworldAnimManager *SlotsMinigame_Play_InitLeftIndicatorManager(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 24), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D918C, &v1, 0, param0, 142);
    return v0;
}

static int ov101_021D7260(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = param1;

    v1->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->minigameSprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 6, 6, 6, 6, 2, 3);
    Sprite_SetAnimateFlag(v1->minigameSprite.sprite, 1);

    return 1;
}

static void ov101_021D72AC(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_LeftIndicatorSprite *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->minigameSprite);
}

static void ov101_021D72B8(OverworldAnimManager *param0, void *param1)
{
    int v0 = 1;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = param1;
    Overlay101_AnimationManager *v2 = &v1->overlayState->animationManager;

    if (v2->hideDisplays == 1) {
        v0 = 0;
    }

    Sprite_SetDrawFlag(v1->minigameSprite.sprite, v0);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D918C = {
    sizeof(SlotsMinigame_Play_LeftIndicatorSprite),
    ov101_021D7260,
    ov101_021D72AC,
    ov101_021D72B8,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D91C8;

OverworldAnimManager *SlotsMinigame_Play_InitWinTextEffect(Overlay101State *param0)
{
    VecFx32 v0;
    OverworldAnimManager *v1;

    v0.x = (FX32_ONE * (128 - (((6 + 5) * 8) / 2)));
    v0.y = ((FX32_ONE * 192) + (FX32_ONE * (96 + 16)));
    v1 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D91C8, &v0, 0, param0, 142);

    return v1;
}

static int ov101_021D7304(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    VecFx32 v1 = { 0, 0, 0 };
    VecFx32 v2 = { 0x2000, 0x2000, 0 };
    SlotsMinigame_Play_WinTextEffectSprite *v3 = param1;

    v3->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->minigameSprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 6, 6, 6, 6, 2, 3);

    Sprite_SetAffineOverwriteMode(v3->minigameSprite.sprite, 2);
    Sprite_SetAffineTranslation(v3->minigameSprite.sprite, &v1);
    Sprite_SetAffineScale(v3->minigameSprite.sprite, &v2);
    Sprite_SetAffineZRotation(v3->minigameSprite.sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(v3->minigameSprite.sprite, 1);

    return 1;
}

static void ov101_021D7394(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_WinTextEffectSprite *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->minigameSprite);
}

static void ov101_021D73A0(OverworldAnimManager *param0, void *param1)
{
    int v0 = 1;
    SlotsMinigame_Play_WinTextEffectSprite *v1 = param1;

    v1->unk_00++;

    if (v1->unk_00 >= 45) {
        OverworldAnimManager_Finish(param0);
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D91C8 = {
    sizeof(SlotsMinigame_Play_WinTextEffectSprite),
    ov101_021D7304,
    ov101_021D7394,
    ov101_021D73A0,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D922C;

OverworldAnimManager *SlotsMinigame_Play_InitRightIndicatorManager(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 200), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D922C, &v1, 0, param0, 142);
    return v0;
}

static int SlotsMinigame_Play_RightIndicatorAnimation_Init(OverworldAnimManager *animationManager, void *param1)
{
    VecFx32 v0;
    SlotsMinigame_Play_LeftIndicatorSprite *v1 = param1;

    v1->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v1->overlayState->spriteResourceManager, &v1->minigameSprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 7, 6, 7, 7, 2, 3);
    Sprite_SetAnimateFlag(v1->minigameSprite.sprite, 1);

    return 1;
}

static void ov101_021D7438(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_RightIndicatorSprite *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->minigameSprite);
}

static void ov101_021D7444(OverworldAnimManager *param0, void *param1)
{
    int v0 = 1;
    SlotsMinigame_Play_RightIndicatorSprite *v1 = param1;
    Overlay101_AnimationManager *v2 = &v1->overlayState->animationManager;

    if (v2->hideDisplays == 1) {
        v0 = 0;
    }

    Sprite_SetDrawFlag(v1->minigameSprite.sprite, v0);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D922C = {
    sizeof(SlotsMinigame_Play_RightIndicatorSprite),
    SlotsMinigame_Play_RightIndicatorAnimation_Init,
    ov101_021D7438,
    ov101_021D7444,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D9254;

OverworldAnimManager *SlotsMinigame_Play_InitBonusTextEffect(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 200), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };

    v1.x = (FX32_ONE * (128 - (((10 + 5) * 8) / 2)));
    v1.y = ((FX32_ONE * 192) + (FX32_ONE * (96 - 16)));
    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9254, &v1, 0, param0, 142);

    return v0;
}

static int ov101_021D74A0(OverworldAnimManager *param0, void *param1)
{
    VecFx32 v0;
    VecFx32 v1 = { 0, 0, 0 };
    VecFx32 v2 = { 0x2000, 0x2000, 0 };
    SlotsMinigame_Play_BonusTextEffectSprite *v3 = param1;

    v3->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    OverworldAnimManager_GetPosition(param0, &v0);
    SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->minigameSprite, &v0, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 7, 6, 7, 7, 2, 3);

    Sprite_SetAffineOverwriteMode(v3->minigameSprite.sprite, 2);
    Sprite_SetAffineTranslation(v3->minigameSprite.sprite, &v1);
    Sprite_SetAffineScale(v3->minigameSprite.sprite, &v2);
    Sprite_SetAffineZRotation(v3->minigameSprite.sprite, CalcAngleRotationIdx_Wraparound(0));
    Sprite_SetAnimateFlag(v3->minigameSprite.sprite, 1);

    return 1;
}

static void ov101_021D7530(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_BonusTextEffectSprite *v0 = param1;
    SlotsMinigame_DeleteSprite(&v0->minigameSprite);
}

static void ov101_021D753C(OverworldAnimManager *param0, void *param1)
{
    int v0 = 1;
    SlotsMinigame_Play_BonusTextEffectSprite *v1 = param1;

    v1->unk_00++;

    if (v1->unk_00 >= 45) {
        OverworldAnimManager_Finish(param0);
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9254 = {
    sizeof(SlotsMinigame_Play_BonusTextEffectSprite),
    ov101_021D74A0,
    ov101_021D7530,
    ov101_021D753C,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D913C;

OverworldAnimManager *SlotsMinigame_Play_InitRemainingSpinsCounter(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 14), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D913C, &v1, 0, param0, 142);
    return v0;
}

static int ov101_021D7588(OverworldAnimManager *param0, void *param1)
{
    int v0;
    VecFx32 v1;
    SlotsMinigame_Play_RemainingSpinsCounter *v2 = param1;

    v2->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    OverworldAnimManager_GetPosition(param0, &v1);

    for (v0 = 0; v0 < 2; v0++) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v2->overlayState->spriteResourceManager, &v2->spriteArray[v0], &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);
        Sprite_SetDrawFlag(v2->spriteArray[v0].sprite, FALSE);
        Sprite_SetAnimateFlag(v2->spriteArray[v0].sprite, 1);
    }

    return 1;
}

static void ov101_021D75F0(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_RemainingSpinsCounter *v0 = param1;

    SlotsMinigame_DeleteSprite(&v0->spriteArray[0]);
    SlotsMinigame_DeleteSprite(&v0->spriteArray[1]);
}

static void ov101_021D7604(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_RemainingSpinsCounter *v0 = param1;
    Overlay101_AnimationManager *v1 = &v0->overlayState->animationManager;

    Sprite_SetDrawFlag(v0->spriteArray[0].sprite, FALSE);
    Sprite_SetDrawFlag(v0->spriteArray[1].sprite, FALSE);

    if (v1->hideDisplays == 1) {
        return;
    }

    {
        VecFx32 v2 = { (FX32_ONE * 52), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };
        u32 v3 = 0, v4, v5;

        v5 = v0->overlayState->remainingBonusSpins;

        if (v5 > 99) {
            v5 = 99;
        }

        v4 = (v5 % 100) / 10;

        if (v4) {
            Sprite_SetPosition(v0->spriteArray[v3].sprite, &v2);
            Sprite_SetAnim(v0->spriteArray[v3].sprite, v4);
            Sprite_RestartAnim(v0->spriteArray[v3].sprite);
            Sprite_SetDrawFlag(v0->spriteArray[v3].sprite, TRUE);
            v2.x += (FX32_ONE * 8);
            v3++;
        }

        v4 = (v5 % 10);

        Sprite_SetPosition(v0->spriteArray[v3].sprite, &v2);
        Sprite_SetAnim(v0->spriteArray[v3].sprite, v4);
        Sprite_RestartAnim(v0->spriteArray[v3].sprite);
        Sprite_SetDrawFlag(v0->spriteArray[v3].sprite, TRUE);
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D913C = {
    sizeof(UnkStruct_ov101_021D5B9C),
    ov101_021D7588,
    ov101_021D75F0,
    ov101_021D7604,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D91A0;

OverworldAnimManager *SlotsMinigame_Play_InitBonusPayoutCounter(Overlay101State *param0)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 14), ((FX32_ONE * 192) + (FX32_ONE * 8)), 0 };

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D91A0, &v1, 0, param0, 142);
    return v0;
}

static int ov101_021D76EC(OverworldAnimManager *param0, void *param1)
{
    int v0;
    VecFx32 v1 = { (FX32_ONE * 220), ((FX32_ONE * 192) + (FX32_ONE * 184)), 0 };
    SlotsMinigame_Play_BonusPayoutCounter *v2 = param1;

    v2->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    for (v0 = 0; v0 < 5; v0++, v1.x += (FX32_ONE * 8)) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v2->overlayState->spriteResourceManager, &v2->spriteArray[v0], &v1, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);
    }

    return 1;
}

static void ov101_021D7754(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_Play_BonusPayoutCounter *v0 = param1;
    int v1;

    for (v1 = 0; v1 < 5; v1++) {
        SlotsMinigame_DeleteSprite(&v0->spriteArray[v1]);
    }
}

static void ov101_021D776C(OverworldAnimManager *param0, void *param1)
{
    int v0;
    SlotsMinigame_Play_BonusPayoutCounter *v1 = param1;
    Overlay101_AnimationManager *v2 = &v1->overlayState->animationManager;

    {
        int v3 = 1;

        if (v2->hideDisplays == 1) {
            v3 = 0;
        }

        for (v0 = 0; v0 < 5; Sprite_SetDrawFlag(v1->spriteArray[v0].sprite, v3), v0++) {
            (void)0;
        }

        if (v3 == 0) {
            return;
        }
    }

    {
        int v4;
        int v5 = 0, v6, v7;

        v7 = v1->overlayState->bonusPayout;

        if (v7 > 50000) {
            v7 = 50000;
        }

        for (v4 = 10000; v4 >= 1; v4 /= 10, v5++) {
            v6 = (v7 % (v4 * 10)) / v4;
            Sprite_SetAnim(v1->spriteArray[v5].sprite, v6);
            Sprite_RestartAnim(v1->spriteArray[v5].sprite);
        }
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D91A0 = {
    sizeof(SlotsMinigame_Play_BonusPayoutCounter),
    ov101_021D76EC,
    ov101_021D7754,
    ov101_021D776C,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D9240;

OverworldAnimManager *SlotsMinigame_Play_InitNumberDisplay(Overlay101State *param0, SlotsMinigame_NumberDisplayType param1)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    u32 v2;

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D9240, &v1, param1, param0, 142);

    return v0;
}

static int ov101_021D7810(OverworldAnimManager *param0, void *param1)
{
    int v0, v1, v2;
    VecFx32 v3;
    VecFx32 v4 = { 0, 0, 0 };
    VecFx32 v5 = { 0x2000, 0x2000, 0 };
    UnkStruct_ov101_021D7984 *v6 = param1;
    Overlay101State *v7 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);

    v6->unk_00 = OverworldAnimManager_GetUserInt(param0);
    v6->unk_14 = v7;

    if (v6->unk_00 == SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_00) {
        v6->unk_04 = v7->bonusPayoutCounter;

        if (v6->unk_04 > 999) {
            v6->unk_04 = 999;
        }

        if (v6->unk_04 >= 100) {
            v6->unk_08 = 3;
        } else if (v6->unk_04 >= 10) {
            v6->unk_08 = 2;
        } else {
            v6->unk_08 = 1;
        }

        v3.x = (FX32_ONE * (128 + (((4 + 5) * 16) / 2)));
        v3.y = ((FX32_ONE * 192) + (FX32_ONE * (96 + 16)));
    } else {
        v6->unk_04 = v7->bonusPayout;

        if (v6->unk_04 > 99999) {
            v6->unk_04 = 99999;
        }

        if (v6->unk_04 >= 10000) {
            v6->unk_08 = 5;
        } else if (v6->unk_04 >= 1000) {
            v6->unk_08 = 4;
        } else if (v6->unk_04 >= 100) {
            v6->unk_08 = 3;
        } else if (v6->unk_04 >= 10) {
            v6->unk_08 = 2;
        } else {
            v6->unk_08 = 1;
        }

        v3.x = (FX32_ONE * (128 + (((4 + 5) * 16) / 2)));
        v3.y = ((FX32_ONE * 192) + (FX32_ONE * (96 - 16)));
    }

    for (v0 = 0, v1 = 1; v0 < v6->unk_08; v0++, v1 *= 10, v3.x -= (FX32_ONE * 16)) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v6->unk_14->spriteResourceManager, &v6->unk_18[v0], &v3, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 8, 6, 8, 8, 2, 3);

        Sprite_SetAffineOverwriteMode(v6->unk_18[v0].sprite, 2);
        Sprite_SetAffineTranslation(v6->unk_18[v0].sprite, &v4);
        Sprite_SetAffineScale(v6->unk_18[v0].sprite, &v5);
        Sprite_SetAffineZRotation(v6->unk_18[v0].sprite, CalcAngleRotationIdx_Wraparound(0));

        v2 = (v6->unk_04 % (v1 * 10)) / v1;

        Sprite_SetAnim(v6->unk_18[v0].sprite, v2);
        Sprite_RestartAnim(v6->unk_18[v0].sprite);
    }

    v6->unk_10 = v0;
    return 1;
}

static void ov101_021D7984(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D7984 *v1 = param1;

    for (v0 = 0; v0 < v1->unk_10; v0++) {
        SlotsMinigame_DeleteSprite(&v1->unk_18[v0]);
    }
}

static void ov101_021D79A8(OverworldAnimManager *param0, void *param1)
{
    int v0;
    UnkStruct_ov101_021D7984 *v1 = param1;

    v1->unk_0C++;

    if (v1->unk_0C >= 45) {
        OverworldAnimManager_Finish(param0);
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D9240 = {
    sizeof(UnkStruct_ov101_021D7984),
    ov101_021D7810,
    ov101_021D7984,
    ov101_021D79A8,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs SlotsMinigame_Play_WinLineAnimationFunctions;

OverworldAnimManager *SlotsMinigame_Play_InitBonusPayoutNumber(Overlay101State *param0, u32 param1)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { (FX32_ONE * 128), ((FX32_ONE * 192) + (FX32_ONE * 32)), 0 };

    if (param1 > 999) {
        param1 = 999;
    }

    v0 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &SlotsMinigame_Play_WinLineAnimationFunctions, &v1, param1, param0, 142);
    return v0;
}

static int SlotsMinigame_Play_WinLineAnimation_Init(OverworldAnimManager *animationManager, void *param1)
{
    int v0;
    u32 v1, v2, v3;
    VecFx32 v4;
    UnkStruct_ov101_021D7A00 *v5 = param1;

    v5->unk_08 = (Overlay101State *)OverworldAnimManager_GetUserData(animationManager);
    v1 = OverworldAnimManager_GetUserInt(animationManager);

    OverworldAnimManager_GetPosition(animationManager, &v4);

    if (v1 >= 100) {
        v2 = 100;
        v5->unk_04 = 3;
        v4.x -= (FX32_ONE * 16);
    } else if (v1 >= 10) {
        v2 = 10;
        v5->unk_04 = 2;
        v4.x -= (FX32_ONE * 8);
    } else {
        v2 = 1;
        v5->unk_04 = 1;
    }

    for (v0 = 0; v0 < v5->unk_04; v0++, v4.x += (FX32_ONE * 16), v2 /= 10) {
        SlotsMinigame_SpriteResourceManager_CreateSprite(v5->unk_08->spriteResourceManager, &v5->unk_0C[v0], &v4, (NNS_G2D_VRAM_TYPE_2DSUB), 0, 9, 7, 9, 9, 2, 3);

        v3 = (v1 % (v2 * 10)) / v2;
        Sprite_SetAnim(v5->unk_0C[v0].sprite, v3);
    }

    return 1;
}

static void SlotsMinigame_Play_WinLineAnimation_DeleteSprites(OverworldAnimManager *animationManager, void *param1)
{
    UnkStruct_ov101_021D7A00 *v0 = param1;
    int v1;

    for (v1 = 0; v1 < v0->unk_04; v1++) {
        SlotsMinigame_DeleteSprite(&v0->unk_0C[v1]);
    }
}

static void SlotsMinigame_Play_WinLineAnimation_Free(OverworldAnimManager *animationManager, void *param1)
{
    int v0;
    UnkStruct_ov101_021D7A00 *v1 = param1;

    v1->unk_00++;

    if (v1->unk_00 >= 60) {
        OverworldAnimManager_Finish(animationManager);
    }
}

static const OverworldAnimManagerFuncs SlotsMinigame_Play_WinLineAnimationFunctions = {
    sizeof(UnkStruct_ov101_021D7A00),
    SlotsMinigame_Play_WinLineAnimation_Init,
    SlotsMinigame_Play_WinLineAnimation_DeleteSprites,
    SlotsMinigame_Play_WinLineAnimation_Free,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs SlotsMinigame_Play_RenderFunctions;

OverworldAnimManager *SlotsMinigame_Play_InitWinLineAnimationManager(Overlay101State *overlayState)
{
    VecFx32 v0 = { 0, 0, 0 };
    OverworldAnimManager *v1 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &SlotsMinigame_Play_RenderFunctions, &v0, 0, overlayState, 140);

    return v1;
}

static const VecFx32 Unk_ov101_021D9424[SLOTSMINIGAME_PAYLINE_05][3] = {
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
    },
    {
        { (FX32_ONE * 68), ((FX32_ONE * 16) + (FX32_ONE * (32 * 3))), 0x0 },
        { (FX32_ONE * 128), ((FX32_ONE * 16) + (FX32_ONE * (32 * 2))), 0x0 },
        { (FX32_ONE * 188), ((FX32_ONE * 16) + (FX32_ONE * (32 * 1))), 0x0 },
    },
};

static int ov101_021D7B34(OverworldAnimManager *param0, void *param1)
{
    u32 v0;
    SlotsMinigame_Play_State *v1 = param1;

    v1->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    v1->winningSymbol = v1->overlayState->winningSymbol;

    v0 = v1->overlayState->winningLines;

    do {
        if (v0 & 0x1) {
            break;
        }

        v0 >>= 1;
        v1->winningLine++;
    } while (v1->winningLine < SLOTSMINIGAME_PAYLINE_05);

    GF_ASSERT(v1->winningLine < SLOTSMINIGAME_PAYLINE_05);

    SlotsMinigame_Play_InitVBlankCallbacks(v1);
    return 1;
}

static void SlotsMinigame_Play_RenderFunction_FreeSprite(OverworldAnimManager *animationManager, void *playStatePointer)
{
    int v0;
    SlotsMinigame_Play_State *v1 = playStatePointer;

    if (v1->finished == 0) {
        for (v0 = 0; v0 < 3; v0++) {
            if (v1->spriteArray[v0].sprite != NULL) {
                SlotsMinigame_DeleteSprite(&v1->spriteArray[v0]);
            }
        }

        SlotsMinigame_SpriteResourceManager_FreeAll(v1->overlayState->spriteResourceManager, 10, 8, 10, 10);
    }
}

static void ov101_021D7BB4(OverworldAnimManager *param0, void *param1)
{
    int v0, v1;
    VecFx32 v2;
    SlotsMinigame_Play_State *v3 = param1;

    switch (v3->state) {
    case 0:
        if (v3->vblankStage != 2) {
            break;
        }

        for (v0 = 0; v0 < 3; v0++) {
            v2 = Unk_ov101_021D9424[v3->winningLine][v0];
            SlotsMinigame_SpriteResourceManager_CreateSprite(v3->overlayState->spriteResourceManager, &v3->spriteArray[v0], &v2, (NNS_G2D_VRAM_TYPE_2DBOTH), 0, 10, 0, 10, 10, 1, 0);
            Sprite_SetAnimateFlag(v3->spriteArray[v0].sprite, 1);
        }

        v3->state++;
        break;
    case 1:
        for (v0 = 0, v1 = 0; v0 < 3; v0++) {
            SlotsMinigame_Sprite_GetPosition(v3->spriteArray[v0].sprite, &v2);
            v2.y += (FX32_ONE * 4);

            if (v2.y >= ((FX32_ONE * 192) + (FX32_ONE * 48))) {
                v2.y = ((FX32_ONE * 192) + (FX32_ONE * 48));
            } else {
                v1 = 1;
            }

            Sprite_SetPosition(v3->spriteArray[v0].sprite, &v2);
        }

        if (v1 == 0) {
            v3->state++;
        }
        break;
    case 2:
        v3->frameCounter++;

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->state++;
        }
        break;
    case 3:
        v3->frameCounter++;

        if (v3->frameCounter < 12) {
            v1 = 0;
        } else {
            v1 = 1;
        }

        for (v0 = 0; v0 < 3; v0++) {
            Sprite_SetDrawFlag(v3->spriteArray[v0].sprite, v1);
        }

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->blinkCount++;

            if (v3->blinkCount >= 3) {
                v3->blinkCount = 0;
                v3->state++;
            }
        }
        break;
    case 4:
        v3->frameCounter++;

        if (v3->frameCounter >= 30) {
            v3->frameCounter = 0;
            v3->state++;
        }
        break;
    case 5:
        for (v0 = 0; v0 < 3; v0++) {
            SlotsMinigame_DeleteSprite(&v3->spriteArray[v0]);
        }

        SlotsMinigame_SpriteResourceManager_FreeAll(v3->overlayState->spriteResourceManager, 10, 8, 10, 10);

        v3->state++;
        v3->done = 1;
        v3->finished = 1;
    }
}

static const OverworldAnimManagerFuncs SlotsMinigame_Play_RenderFunctions = {
    sizeof(SlotsMinigame_Play_State),
    ov101_021D7B34,
    SlotsMinigame_Play_RenderFunction_FreeSprite,
    ov101_021D7BB4,
    OverworldAnimManager_DummyRenderFunc
};

static void SlotsMinigame_Play_OnVBlankTaskCallback(SysTask *task, void *param1)
{
    SlotsMinigame_Play_State *v0 = param1;
    Overlay101State *v1 = v0->overlayState;

    SlotsMinigame_SpriteResourceManager_RequestChar(v1->spriteResourceManager, 10);
    v0->vblankStage = 1;
    SysTask_Done(task);
}

static void SlotsMinigame_Play_AfterVBlankTaskCallback(SysTask *task, void *param1)
{
    SlotsMinigame_Play_State *v0 = param1;
    Overlay101State *v1 = v0->overlayState;

    if (v0->vblankStage == 1) {
        SlotsMinigame_SpriteResourceManager_FreeChar(v1->spriteResourceManager, 10);
        v0->vblankStage = 2;
        SysTask_Done(task);
    }
}

static void SlotsMinigame_Play_InitVBlankCallbacks(SlotsMinigame_Play_State *param0)
{
    SysTask *v0;
    Overlay101State *v1 = param0->overlayState;

    if (param0->winningSymbol == 0) {
        SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DBOTH), v1->narc, 14, 10);
        SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 15, 10);
        SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 16, 10);
    } else {
        SlotsMinigame_SpriteResourceManager_LoadTiles(v1->spriteResourceManager, (NNS_G2D_VRAM_TYPE_2DBOTH), v1->narc, 17, 10);
        SlotsMinigame_SpriteResourceManager_LoadCells(v1->spriteResourceManager, v1->narc, 18, 10);
        SlotsMinigame_SpriteResourceManager_LoadAnimations(v1->spriteResourceManager, v1->narc, 19, 10);
    }

    v0 = SysTask_ExecuteOnVBlank(SlotsMinigame_Play_OnVBlankTaskCallback, param0, 257);
    GF_ASSERT(v0 != NULL);
    v0 = SysTask_ExecuteAfterVBlank(SlotsMinigame_Play_AfterVBlankTaskCallback, param0, 257);
    GF_ASSERT(v0 != NULL);
}

static const int Unk_ov101_021D927C[6] = {
    0x0,
    0x1,
    0x2,
    0x3,
    0x4,
    0x5
};

static const fx32 Unk_ov101_021D937C[10] = {
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0)
};

static const fx32 Unk_ov101_021D9354[10] = {
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0),
    (FX32_ONE * 0)
};

static const UnkStruct_ov101_021D93D4 Unk_ov101_021D93D4[SLOTSMINIGAME_SYMBOL_VARIANT_05] = {
    { 0x18, 0x1B, 0x19, 0x1A },
    { 0x1C, 0x1F, 0x1D, 0x1E },
    { 0x20, 0x23, 0x21, 0x22 },
    { 0x24, 0x27, 0x25, 0x26 },
    { 0x28, 0x2B, 0x29, 0x2A }
};

static const UnkStruct_ov101_021D93D4 Unk_ov101_021D93A4[SLOTSMINIGAME_CLEFAIRY_VARIANT_03] = {
    { 0x30, 0x33, 0x31, 0x32 },
    { 0x34, 0x33, 0x35, 0x36 },
    { 0x30, 0x37, 0x31, 0x32 }
};
