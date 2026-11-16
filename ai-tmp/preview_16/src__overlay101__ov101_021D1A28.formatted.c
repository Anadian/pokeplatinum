#include "overlay101/ov101_021D1A28.h"

#include <nitro.h>
#include <string.h>

#include "constants/species.h"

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
#include "overlay101/ov101_021D0D80.h"
#include "overlay101/ov101_021D59AC.h"
#include "overlay101/struct_ov101_021D13C8.h"
#include "overlay101/struct_ov101_021D2D88.h"
#include "overlay101/struct_ov101_021D4714.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D4F58.h"
#include "overlay101/struct_ov101_021D95C8.h"
#include "overlay101/struct_ov101_021D9784.h"
#include "overlay101/struct_ov101_021D9934.h"
#include "overlay101/struct_ov101_021D9AE4.h"

#include "bg_window.h"
#include "enums.h"
#include "heap.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

#include "cno_debug.h"

typedef struct {
    u16 unk_00_0 : 5;
    u16 unk_00_5 : 5;
    u16 unk_00_10 : 5;
    u16 unk_00_15 : 1;
} UnkStruct_ov101_021D4EC0;

typedef struct {
    u32 unk_00[3];
    SlotsMinigame_ClefairyState unk_0C[3];
} UnkStruct_ov101_021D87A8;

typedef struct {
    SlotsMinigame_Payline payline;
    u32 payout;
    Overlay101State *overlayState;
} SlotsMinigame_PlayTask_AnimationManager_UserData;

typedef struct {
    int state;
    int step;
    int done;
    int vblankStage;
    SlotsMinigame_Payline payline;
    u32 payout;
    fx32 yOffset;
    Overlay101State *overlayState;
    SlotsMinigame_RawPalletData *rawPaletteData;
} SlotsMinigame_AnimationManager_Context;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    fx32 unk_0C;
    SlotsMinigame_Payline unk_10;
    fx32 unk_14[5];
    Overlay101State *unk_28;
    SlotsMinigame_RawPalletData *unk_2C;
} UnkStruct_ov101_021D5388;

typedef struct {
    u32 unk_00;
    fx32 unk_04;
    fx32 unk_08;
    fx32 unk_0C;
} UnkStruct_ov101_021D8938;

typedef struct {
    int unk_00;
    fx32 unk_04;
    int unk_08;
    Overlay101State *unk_0C;
} UnkStruct_ov101_021D53B0;

static void ov101_021D1A68(Overlay101State *param0);
static void SlotsMinigame_InitReelTasks(Overlay101State *param0);
static void SlotsMinigame_DoneReelTasks(Overlay101State *param0);
static void SlotsMinigame_StartReelStop(Overlay101State *param0, SlotsMinigame_ReelIndex param1);
static void SlotsMinigame_SetReelTaskState(Overlay101State *param0, SlotsMinigame_ReelIndex param1);
static int SlotsMinigame_IsReelTaskDone(Overlay101State *param0, SlotsMinigame_ReelIndex param1);
static void SlotsMinigame_ReelTaskCallback(SysTask *param0, void *param1);
static int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2);
static int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2);
static int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2);
static int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2);
static int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2);
static void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D3AF0(Overlay101State *param0, int param1);
static int ov101_021D3B34(Overlay101State *param0, int param1, SlotsMinigame_ReelSymbol param2);
static int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D38E4(Overlay101State *param0);
static int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int *param2, int *param3, int *param4);
static void ov101_021D3FE8(Overlay101State *param0, SlotsMinigame_ReelIndex param1, fx32 param2);
static fx32 ov101_021D4024(Overlay101State *param0, SlotsMinigame_ReelIndex param1, fx32 param2);
static u32 SlotsMinigame_RandMod100(Overlay101State *param0);
static int SlotsMinigame_UnderflowRandByWeight(u32 weight, u32 *randPointer);
static int SlotsMinigame_IsVariantChanceHit(Overlay101State *param0);
static int SlotsMinigame_SelectSymbolFlagsFromLCRNG(Overlay101State *overlayState);
static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState);
static void SlotsMinigame_SelectReelStopPattern(Overlay101State *overlayState);
static void SlotsMinigame_SelectClefairyVariant(Overlay101State *param0);
static int SlotsMinigame_IsLowThresholdHit(Overlay101State *overlayState);
static void SlotsMinigame_SelectSymbolFlags(Overlay101State *overlayState);
static int SlotsMinigame_IsChance3_5_7Hit(Overlay101State *overlayState);
static int SlotsMinigame_IsChance1_3_5Hit(Overlay101State *overlayState);
static int SlotsMinigame_IsChance50_70_90Hit(Overlay101State *overlayState);
static void SlotsMinigame_ReduceChanceThreshold(Overlay101State *overlayState);
static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_SelectProbabilityOutcome(Overlay101State *overlayState);
static void Overlay101State_SetNextRandOf6(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_StartTask(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_DoneTask(Overlay101State *param0);
static void SlotsMinigame_PlayTask_StartPayoutCollection(Overlay101State *param0);
static int SlotsMinigame_PlayTask_IsPayoutCollected(Overlay101State *param0);
static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args);
static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs);
static void SlotsMinigame_InitAnimationManagerTask(Overlay101State *param0);
static void SlotsMinigame_DoneAnimationManagerTask(Overlay101State *param0);
static void SlotsMinigame_SetAnimationState(Overlay101State *param0, u32 param1);
static int SlotsMinigame_IsAnimationDone(Overlay101State *param0);
static void SlotsMinigame_InitBonusDisplays(Overlay101State *param0);
static void SlotsMinigame_FinishBonusDisplays(Overlay101State *param0);
static void ov101_021D4D38(Overlay101State *param0);
static void ov101_021D4EA4(Overlay101State *param0);
static void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2);
static void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3);
static void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3);
static void ov101_021D4F40(Overlay101State *param0, u32 param1, int param2, u16 *param3);
static void ov101_021D4F58(Overlay101State *param0, SlotsMinigame_Payline param1);
static void ov101_021D4F78(Overlay101State *param0, SlotsMinigame_Payline param1);
static void ov101_021D4FB8(Overlay101State *param0, SlotsMinigame_Payline param1);
static void ov101_021D4FF8(Overlay101State *param0);
static void ov101_021D5010(Overlay101State *param0);
static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_Payline play_1_0_state, u32 param2);
static int ov101_021D505C(OverworldAnimManager *param0);
static void ov101_021D5200(Overlay101State *param0);
static void ov101_021D5244(Overlay101State *param0);
static void ov101_021D53B0(Overlay101State *param0);
static void ov101_021D53D4(Overlay101State *param0);
static void ov101_021D53F8(Overlay101State *param0, int param1);
static int SlotsMinigame_GetButtonPressState(u32 param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckTopPayline(Overlay101State *param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckMiddlePayline(Overlay101State *param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckBottomPayline(Overlay101State *param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalDownPayline(Overlay101State *param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalUpPayline(Overlay101State *param0);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetWinningLines(Overlay101State *param0, u32 param1, u32 *param2);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetMiddleLineWin(Overlay101State *param0, u32 param1, u32 *param2);
static SlotsMinigame_SymbolVariant SlotsMinigame_GetSymbolVariantFromFlags(u32 param0);
static void SlotsMinigame_ClearInputSequence(Overlay101State *param0);
static void SlotsMinigame_AppendInputSequence(Overlay101State *param0, u32 param1);
static int SlotsMinigame_IsInputSequenceCorrect(Overlay101State *param0);
static int SlotsMinigame_IsInputSequenceCorrectForRandom(Overlay101State *param0);
static void SlotsMinigame_SetReelWindowHighlighted(Overlay101State *param0, SlotsMinigame_ReelIndex param1);
static void SlotsMinigame_SetReelWindowNormal(Overlay101State *param0, SlotsMinigame_ReelIndex param1);
static u32 SlotsMinigame_GetPayout(Overlay101State *param0);
static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr);
static void ov101_021D542C(SysTask *param0, void *param1);
static void ov101_021D548C(SysTask *param0, void *param1);
static void ov101_021D54EC(SysTask *param0, void *param1);

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];
static const int Unk_ov101_021D8740[3][2];
static int (*const Unk_ov101_021D8838[64])(Overlay101State *);
static int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, Overlay101State *);
static int (*const *const SlotsMinigame_PointerToPointerToAnimationFunction[13])(Overlay101_AnimationManager *);

void ov101_021D1A28(Overlay101State *overlayState)
{
    LOG("%s/StartReelAnimation?: %u", __func__, overlayState);
    ov101_021D1A68(overlayState);
    SlotsMinigame_InitReelTasks(overlayState);
    SlotsMinigame_PlayTask_StartTask(overlayState);
    SlotsMinigame_InitAnimationManagerTask(overlayState);
    ov101_021D4D38(overlayState);
}

void ov101_021D1A4C(Overlay101State *overlayState)
{
    LOG("%s/FinishReelAnimation?: %u", __func__, overlayState);
    SlotsMinigame_DoneReelTasks(overlayState);
    SlotsMinigame_PlayTask_DoneTask(overlayState);
    SlotsMinigame_DoneAnimationManagerTask(overlayState);
    ov101_021D4EA4(overlayState);
}

static void ov101_021D1A68(Overlay101State *param0)
{
    LOG("%s/LCRNGOffset?: %u", __func__, param0);
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        param0->reelOffsets[v0] = v1;
        param0->reelPositions[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        param0->reelPositions[v0] %= (FX32_ONE * (21 * 32));
    }
}

int ov101_021D1AAC(Overlay101State *overlayState)
{
    LOG("%s/ReelSpinMain?: %u", __func__, overlayState);
    int v0;

    do {
        v0 = Unk_ov101_021D8838[overlayState->state](overlayState);
    } while (v0 == 1);

    if (v0 == 2) {
        RET_LOG1(1);
        return 1;
    }

    RET_LOG1(0);
    return 0;
}

static int ov101_021D1AD0(Overlay101State *param0)
{
    LOG("%s/ReelState?: %u", __func__, param0);
    param0->currentPayout = 0;
    param0->unused_68 = 0;
    param0->reelSpeed = (FX32_ONE * 16);
    param0->symbolSelectionFlags = 0;
    param0->isBonusSpin = 0;
    param0->state = 1;

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);

    if (param0->coins == 0) {
        param0->state = 60;
        param0->nextState = 63;
    } else if (param0->coins < 3) {
        param0->state = 59;
        param0->nextState = 63;
    } else if (param0->coins >= 50000) {
        param0->state = 61;
        param0->nextState = 1;
    }

    RET_LOG1(1);
    return 1;
}

static int ov101_021D1B40(Overlay101State *param0)
{
    LOG("%s/Input received %u", __func__, param0);
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        ov101_021D5244(param0);
        param0->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->coinsSpent += 3;
        param0->state = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D1B9C(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->state = 3;
        return 1;
    }

    return 0;
}

static int ov101_021D1BD0(Overlay101State *param0)
{
    SlotsMinigame_SelectSymbolFlagsFromLCRNG(param0);

    param0->spinCount++;
    param0->singleCoinSpinCount++;
    param0->hasWin = 0;

    if (param0->symbolSelectionFlags & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->hasWin = 1;
    }

    param0->skillStopActive = 0;

    if (param0->symbolSelectionFlags != 0) {
        if (SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(param0) == 0) {
            param0->animationManager.symbolVariant = SLOTSMINIGAME_SYMBOL_VARIANT_04;
        } else {
            param0->animationManager.symbolVariant = SlotsMinigame_GetSymbolVariantFromFlags(param0->symbolSelectionFlags);
            param0->symbolVariantRollCount++;
        }

        param0->skillStopActive = 1;
        SlotsMinigame_SetAnimationState(param0, 1);
    }

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D5010(param0);

    SlotsMinigame_StartReelStop(param0, 0);
    SlotsMinigame_StartReelStop(param0, 1);
    SlotsMinigame_StartReelStop(param0, 2);
    SlotsMinigame_ClearInputSequence(param0);

    param0->buttonStates[0] = 1;
    param0->buttonStates[1] = 1;
    param0->buttonStates[2] = 1;
    param0->stateTimer = 0;
    param0->state = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int ov101_021D1C9C(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->state = 5;
        return 1;
    }

    return 0;
}

static int ov101_021D1CBC(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 0);
        SlotsMinigame_SetReelTaskState(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->buttonStates[1] = 2;

        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 1);
        SlotsMinigame_SetReelTaskState(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 2);
        SlotsMinigame_SetReelTaskState(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->buttonStates[0] == 2) && (param0->buttonStates[1] == 2) && (param0->buttonStates[2] == 2)) {
        param0->state = 6;
    }

    return 0;
}

static int ov101_021D1DB4(Overlay101State *param0)
{
    if ((SlotsMinigame_IsReelTaskDone(param0, 0) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 1) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->state = 7;
    return 1;
}

static int ov101_021D1DEC(Overlay101State *param0)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(param0, param0->symbolSelectionFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        if (param0->symbolSelectionFlags & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
            param0->state = 16;
            return 1;
        }

        if (param0->symbolSelectionFlags != 0) {
            param0->state = 10;
            return 1;
        }

        param0->state = 8;
        return 1;
    }

    if (param0->symbolSelectionFlags & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
        if (param0->symbolSelectionFlags & (1 << 1)) {
            param0->state = 21;
        } else {
            param0->state = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        param0->state = 14;
        return 1;
    }

    param0->state = 12;
    return 1;
}

static int ov101_021D1E54(Overlay101State *param0)
{
    ov101_021D4FF8(param0);

    param0->stateTimer = 0;
    param0->state = 9;

    return 1;
}

static int ov101_021D1E68(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->state = 0;
    }

    return 0;
}

static int ov101_021D1E84(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    SlotsMinigame_SetAnimationState(param0, 2);
    param0->state = 11;

    return 0;
}

static int ov101_021D1E9C(Overlay101State *param0)
{
    if (SlotsMinigame_IsAnimationDone(param0) == 1) {
        SlotsMinigame_SetAnimationState(param0, 0);
        param0->state = 0;
        return 1;
    }

    return 0;
}

static int ov101_021D1EBC(Overlay101State *param0)
{
    param0->currentPayout = SlotsMinigame_GetPayout(param0);
    param0->totalPayout += param0->currentPayout;
    param0->stateTimer = 0;
    param0->state = 13;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 11);

    return 0;
}

static int ov101_021D1EEC(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SetAnimationState(param0, 2);
    } else if (param0->stateTimer > (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) && (SlotsMinigame_IsAnimationDone(param0) == 1)) {
            SlotsMinigame_SetAnimationState(param0, 0);
            param0->stateTimer = 0;
            param0->state = 0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1F34(Overlay101State *param0)
{
    param0->currentPayout = 0;
    param0->stateTimer = 0;
    param0->state = 15;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 11);

    return 0;
}

static int ov101_021D1F54(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 15)) {
        SlotsMinigame_SetAnimationState(param0, 2);
    } else if (param0->stateTimer > (FX32_ONE * 15)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) && (SlotsMinigame_IsAnimationDone(param0) == 1)) {
            SlotsMinigame_SetAnimationState(param0, 0);
            param0->stateTimer = 0;
            param0->state = 3;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1FA0(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    SlotsMinigame_SelectReelStopPattern(param0);
    SlotsMinigame_SelectClefairyVariant(param0);
    SlotsMinigame_SetAnimationState(param0, 11);

    param0->stateTimer = 0;
    param0->state = 17;

    return 0;
}

static int ov101_021D1FC8(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(param0, 3);
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
        param0->state = 18;
    }

    return 0;
}

static int ov101_021D1FF4(Overlay101State *param0)
{
    if (SlotsMinigame_IsAnimationDone(param0) == 1) {
        param0->state = 23;
        return 1;
    }

    return 0;
}

static int ov101_021D200C(Overlay101State *param0)
{
    param0->currentPayout = SlotsMinigame_GetPayout(param0);
    param0->stateTimer = 0;
    param0->state = 20;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SelectReelStopPattern(param0);
    SlotsMinigame_SelectClefairyVariant(param0);
    SlotsMinigame_SetAnimationState(param0, 11);

    return 0;
}

static int ov101_021D203C(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
        SlotsMinigame_SetAnimationState(param0, 3);
    } else if (param0->stateTimer >= (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) && (SlotsMinigame_IsAnimationDone(param0) == 1)) {
            param0->stateTimer = 0;
            param0->state = 23;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D2088(Overlay101State *param0)
{
    param0->stateTimer = 0;
    param0->state = 22;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 11);
    SlotsMinigame_SelectReelStopPattern(param0);
    SlotsMinigame_SelectClefairyVariant(param0);

    return 0;
}

static int ov101_021D20B0(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer == (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(param0, 3);
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
    } else if (param0->stateTimer >= (FX32_ONE * 8)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) && (SlotsMinigame_IsAnimationDone(param0) == 1)) {
            param0->stateTimer = 0;
            param0->state = 24;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D20FC(Overlay101State *param0)
{
    GF_ASSERT(param0->winningSymbolIndex < SLOTSMINIGAME_SYMBOL_06); // <6
    param0->state = 25;
    return 1;
}

static int ov101_021D2114(Overlay101State *param0)
{
    GF_ASSERT(param0->winningSymbolIndex < SLOTSMINIGAME_SYMBOL_06); // -6
    param0->state = 28;

    return 1;
}

static int ov101_021D212C(Overlay101State *param0)
{
    param0->currentPayout = 0;
    param0->unused_68 = 0;
    param0->state = 26;
    param0->symbolSelectionFlags = 0;

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    SlotsMinigame_SetAnimationState(param0, 7);

    if (param0->coins == 0) {
        param0->state = 60;
        param0->nextState = 63;
    } else if (param0->coins < 3) {
        param0->state = 59;
        param0->nextState = 63;
    } else if (param0->coins >= 50000) {
        param0->state = 61;
        param0->nextState = 26;
    }

    return 1;
}

static int ov101_021D2198(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        param0->state = 63;
        ov101_021D5244(param0);
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->coinsSpent += 3;
        param0->state = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D21F4(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->state = 28;
        return 1;
    }

    return 0;
}

static int ov101_021D2228(Overlay101State *param0)
{
    SlotsMinigame_SelectSymbolFlags(param0);

    param0->spinCount++;
    param0->threeCoinSpinCount++;
    param0->hasWin = 0;

    if (param0->symbolSelectionFlags & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->hasWin = 1;
    }

    param0->skillStopActive = 0;

    if (param0->symbolSelectionFlags != 0) {
        param0->skillStopActive = 1;
    }

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D5010(param0);

    SlotsMinigame_StartReelStop(param0, 0);
    SlotsMinigame_StartReelStop(param0, 1);
    SlotsMinigame_StartReelStop(param0, 2);
    SlotsMinigame_ClearInputSequence(param0);

    SlotsMinigame_SetAnimationState(param0, 9);

    param0->buttonStates[0] = 1;
    param0->buttonStates[1] = 1;
    param0->buttonStates[2] = 1;
    param0->stateTimer = 0;
    param0->state = 29;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int ov101_021D22D0(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->state = 30;

        return 1;
    }

    return 0;
}

static int ov101_021D22F0(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->buttonStates[0] = 2;

        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 0);
        SlotsMinigame_SetReelTaskState(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 1);
        SlotsMinigame_SetReelTaskState(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(param0) == 0) {
            param0->hasWin = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 2);
        SlotsMinigame_SetReelTaskState(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->buttonStates[0] == 2) && (param0->buttonStates[1] == 2) && (param0->buttonStates[2] == 2)) {
        param0->state = 31;
    }

    return 0;
}

static int ov101_021D23E8(Overlay101State *param0)
{
    if ((SlotsMinigame_IsReelTaskDone(param0, 0) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 1) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->state = 32;
    return 1;
}

static int ov101_021D2420(Overlay101State *param0)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(param0, param0->symbolSelectionFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        param0->state = 33;
        return 1;
    }

    if (param0->symbolSelectionFlags & ((1 << 8) | (1 << 9))) {
        param0->state = 39;
        return 1;
    }

    if (v0 == 2) {
        param0->state = 37;
        return 1;
    }

    param0->state = 35;
    return 1;
}

static int ov101_021D2464(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    SlotsMinigame_SetAnimationState(param0, 7);

    param0->stateTimer = 0;
    param0->state = 34;

    return 1;
}

static int ov101_021D2480(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->state = 25;

        return 1;
    }

    return 0;
}

static int ov101_021D24A0(Overlay101State *param0)
{
    param0->currentPayout = SlotsMinigame_GetPayout(param0);
    param0->totalPayout += param0->currentPayout;
    param0->stateTimer = 0;
    param0->state = 36;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 10);

    return 0;
}

static int ov101_021D24D0(Overlay101State *param0)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) {
        SlotsMinigame_SetAnimationState(param0, 7);
        param0->state = 25;
        return 1;
    }

    return 0;
}

static int ov101_021D24F0(Overlay101State *param0)
{
    param0->currentPayout = 0;
    param0->stateTimer = 0;
    param0->state = 38;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 10);

    return 0;
}

static int ov101_021D2510(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer > (FX32_ONE * 15)) {
        if (SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) {
            SlotsMinigame_SetAnimationState(param0, 7);
            ov101_021D4FF8(param0);

            param0->stateTimer = 0;
            param0->state = 28;

            return 1;
        }
    }

    return 0;
}

static int ov101_021D254C(Overlay101State *param0)
{
    param0->currentPayout = SlotsMinigame_GetPayout(param0);
    param0->totalPayout += param0->currentPayout;
    param0->stateTimer = 0;
    param0->state = 40;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 10);
    ov101_021D53B0(param0);
    SlotsMinigame_SoundSequence_StartChange(param0, BGM_00ATARI);

    param0->overworldAnimationManager = SlotsMinigame_Play_InitWinLineAnimationManager(param0);

    return 0;
}

static int ov101_021D2598(Overlay101State *param0)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 1) {
        OverworldAnimManager_Finish(param0->overworldAnimationManager);
        SlotsMinigame_SetAnimationState(param0, 7);
        param0->state = 41;
        return 1;
    }

    return 0;
}

static int ov101_021D25C4(Overlay101State *param0)
{
    SlotsMinigame_InitBonusDisplays(param0);

    param0->bonusPayoutCounter = 0;
    param0->bonusPayout = 0;
    param0->isBonusSpin = 1;
    param0->state = 42;

    return 1;
}

static int ov101_021D25DC(Overlay101State *param0)
{
    param0->bonusSpinCount++;
    param0->bonusPayoutCounter++;

    if (param0->bonusPayoutCounter > 999) {
        param0->bonusPayoutCounter = 999;
    }

    SlotsMinigame_Play_InitBonusPayoutNumber(param0, param0->bonusPayoutCounter);

    param0->remainingBonusSpins = 15 + 1;
    param0->isBonusSpin = 1;
    param0->bonusMissFlag = 0;
    param0->bonusWinFlag = 0;
    param0->bonusChanceFailed = 0;

    if (SlotsMinigame_IsChance50_70_90Hit(param0) == 0) {
        param0->bonusChanceFailed = 1;
    }

    param0->state = 43;
    return 1;
}

static int ov101_021D2628(Overlay101State *param0)
{
    param0->remainingBonusSpins--;
    GF_ASSERT((int)param0->remainingBonusSpins >= 1);

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    SlotsMinigame_SetAnimationState(param0, 7);

    param0->state = 44;

    if (param0->coins == 0) {
        param0->state = 60;
        param0->nextState = 63;
    } else if (param0->coins < 1) {
        param0->state = 60;
        param0->nextState = 63;
    } else if (param0->coins >= 50000) {
        param0->state = 61;
        param0->nextState = 44;
    }

    return 1;
}

static int ov101_021D269C(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        param0->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        param0->coins -= 1;
        param0->bonusPayout -= 1;
        param0->coinsSpent += 1;

        if ((int)param0->bonusPayout < 0) {
            param0->bonusPayout = 0;
        }

        param0->state = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D4FB8(param0, SLOTSMINIGAME_PAYLINE_00);

        return 0;
    }

    return 0;
}

static int ov101_021D2704(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        param0->coins += 1;
        param0->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->state = 46;
        return 1;
    }

    return 0;
}

static int ov101_021D2738(Overlay101State *param0)
{
    param0->spinCount++;
    param0->bonusSpinStatCount++;
    param0->symbolSelectionFlags = (1 << 0);
    param0->skillStopActive = 1;
    param0->hasWin = 1;

    SlotsMinigame_SetReelWindowNormal(param0, 0);
    SlotsMinigame_SetReelWindowNormal(param0, 1);
    SlotsMinigame_SetReelWindowNormal(param0, 2);
    ov101_021D4FB8(param0, SLOTSMINIGAME_PAYLINE_00);

    SlotsMinigame_StartReelStop(param0, 0);
    SlotsMinigame_StartReelStop(param0, 1);
    SlotsMinigame_StartReelStop(param0, 2);
    SlotsMinigame_ClearInputSequence(param0);
    Overlay101State_SetNextRandOf6(param0);

    param0->buttonStates[0] = 1;
    param0->buttonStates[1] = 1;
    param0->buttonStates[2] = 1;
    param0->stateTimer = 0;
    param0->state = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    if ((param0->bonusMissFlag == 0) && (param0->bonusWinFlag == 0)) {
        if (SlotsMinigame_IsChance3_5_7Hit(param0) == 1) {
            param0->bonusWinFlag = 1;
            param0->bonusWinFlagCount++;
        }

        if (param0->bonusWinFlag == 1) {
            ov101_021D53F8(param0, 1);
        }
    }

    if ((param0->bonusMissFlag == 0) && (param0->bonusWinFlag == 0)) {
        if (SlotsMinigame_IsChance1_3_5Hit(param0) == 1) {
            param0->bonusMissFlag = 1;
            param0->bonusMissFlagCount++;
        }

        if (param0->bonusMissFlag == 1) {
            ov101_021D53F8(param0, 0);
        }
    }

    return 1;
}

static int ov101_021D2828(Overlay101State *param0)
{
    param0->stateTimer += FX32_ONE;

    if (param0->stateTimer >= (FX32_ONE * 8)) {
        param0->stateTimer = 0;
        param0->state = 48;
        SlotsMinigame_SetAnimationState(param0, 6);
        return 1;
    }

    return 0;
}

static int ov101_021D2850(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(param0) == 0) {
            param0->hasWin = 0;
            param0->skillStopActive = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 0);
        SlotsMinigame_SetReelTaskState(param0, 0);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(param0) == 0) {
            param0->hasWin = 0;
            param0->skillStopActive = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 1);
        SlotsMinigame_SetReelTaskState(param0, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(param0, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(param0) == 0) {
            param0->hasWin = 0;
            param0->skillStopActive = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(param0, 2);
        SlotsMinigame_SetReelTaskState(param0, 2);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    }

    if ((param0->buttonStates[0] == 2) && (param0->buttonStates[1] == 2) && (param0->buttonStates[2] == 2)) {
        param0->state = 49;
    }

    return 0;
}

static int ov101_021D2950(Overlay101State *param0)
{
    if ((SlotsMinigame_IsReelTaskDone(param0, 0) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 1) == 1) || (SlotsMinigame_IsReelTaskDone(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->state = 50;
    return 1;
}

static int ov101_021D2988(Overlay101State *param0)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetMiddleLineWin(param0, param0->symbolSelectionFlags, &param0->winningLines);

    param0->winningSymbol = v0;

    if (v0 == 6) {
        if (param0->bonusWinFlag == 1) {
            param0->bonusWinFlag = 3;
        }

        param0->state = 51;
        return 1;
    }

    if (param0->bonusWinFlag == 1) {
        param0->bonusWinFlag = 2;
    }

    param0->state = 52;

    return 1;
}

static int ov101_021D29C0(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    SlotsMinigame_SetAnimationState(param0, 7);

    if ((int)param0->remainingBonusSpins <= 1) {
        param0->state = 54;
    } else {
        param0->state = 43;
    }

    return 0;
}

static int ov101_021D29E4(Overlay101State *param0)
{
    param0->currentPayout = sSlotsMinigame_BonusLinePayouts[param0->winningSymbol];
    param0->totalPayout += param0->currentPayout;

    SlotsMinigame_PlayTask_StartPayoutCollection(param0);
    SlotsMinigame_SetAnimationState(param0, 10);

    param0->stateTimer = 0;
    param0->state = 53;

    return 0;
}

static int ov101_021D2A18(Overlay101State *param0)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(param0) == 0) {
        return 0;
    }

    SlotsMinigame_SetAnimationState(param0, 7);

    if ((int)param0->remainingBonusSpins <= 1) {
        param0->state = 54;
    } else {
        param0->state = 43;
    }

    return 1;
}

static int ov101_021D2A44(Overlay101State *param0)
{
    param0->remainingBonusSpins--;
    GF_ASSERT(param0->remainingBonusSpins == 0);

    if ((param0->bonusChanceFailed == 1) && (param0->bonusMissFlag == 0)) {
        SlotsMinigame_SetAnimationState(param0, 8);
        param0->state = 58;
        return 0;
    }

    param0->state = 55;
    return 1;
}

static int ov101_021D2A78(Overlay101State *param0)
{
    SlotsMinigame_RandUnderflowedByWeight v0;

    SlotsMinigame_ReduceChanceThreshold(param0);
    v0 = SlotsMinigame_SelectProbabilityOutcome(param0);

    if (param0->bonusMissFlag == 1) {
        v0 = SLOTSMINIGAME_NO_UNDERFLOW;
    }

    if (v0 == SLOTSMINIGAME_NO_UNDERFLOW) {
        SlotsMinigame_SetAnimationState(param0, 5);
        param0->state = 56;
        return 0;
    }

    if (v0 == SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1) {
        SlotsMinigame_SetAnimationState(param0, 12);
        param0->state = 57;
        return 0;
    }

    Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    param0->state = 42;
    return 0;
}

static int ov101_021D2AC8(Overlay101State *param0)
{
    if (SlotsMinigame_IsAnimationDone(param0) == 0) {
        return 0;
    }

    param0->state = 42;
    return 1;
}

static int ov101_021D2AE0(Overlay101State *param0)
{
    if (SlotsMinigame_IsAnimationDone(param0) == 0) {
        return 0;
    }

    param0->state = 42;
    return 1;
}

static int ov101_021D2AF8(Overlay101State *param0)
{
    if (SlotsMinigame_IsAnimationDone(param0) == 0) {
        return 0;
    }

    if (param0->bonusPayoutCounter > param0->bonusRounds) {
        param0->bonusRounds = param0->bonusPayoutCounter;
    }

    SlotsMinigame_SoundSequence_StartChange(param0, BGM_FIELD);
    ov101_021D53D4(param0);
    param0->state = 0;

    return 1;
}

static int ov101_021D2B28(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 0);
    param0->state = 62;
    return 0;
}

static int ov101_021D2B3C(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 2);
    param0->state = 62;
    return 0;
}

static int ov101_021D2B50(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 1);
    param0->state = 62;
    return 0;
}

static int ov101_021D2B64(Overlay101State *param0)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_A | PAD_BUTTON_B)) {
        SlotsMinigame_FreeMessageBox(param0);
        param0->state = param0->nextState;
    }

    return 0;
}

static int SlotsMinigame_Play_Exit(Overlay101State *param0)
{
    ov101_021D5244(param0);
    return 2;
}

static int (*const Unk_ov101_021D8838[64])(Overlay101State *) = {
    ov101_021D1AD0,
    ov101_021D1B40,
    ov101_021D1B9C,
    ov101_021D1BD0,
    ov101_021D1C9C,
    ov101_021D1CBC,
    ov101_021D1DB4,
    ov101_021D1DEC,
    ov101_021D1E54,
    ov101_021D1E68,
    ov101_021D1E84,
    ov101_021D1E9C,
    ov101_021D1EBC,
    ov101_021D1EEC,
    ov101_021D1F34,
    ov101_021D1F54,
    ov101_021D1FA0,
    ov101_021D1FC8,
    ov101_021D1FF4,
    ov101_021D200C,
    ov101_021D203C,
    ov101_021D2088,
    ov101_021D20B0,
    ov101_021D20FC,
    ov101_021D2114,
    ov101_021D212C,
    ov101_021D2198,
    ov101_021D21F4,
    ov101_021D2228,
    ov101_021D22D0,
    ov101_021D22F0,
    ov101_021D23E8,
    ov101_021D2420,
    ov101_021D2464,
    ov101_021D2480,
    ov101_021D24A0,
    ov101_021D24D0,
    ov101_021D24F0,
    ov101_021D2510,
    ov101_021D254C,
    ov101_021D2598,
    ov101_021D25C4,
    ov101_021D25DC,
    ov101_021D2628,
    ov101_021D269C,
    ov101_021D2704,
    ov101_021D2738,
    ov101_021D2828,
    ov101_021D2850,
    ov101_021D2950,
    ov101_021D2988,
    ov101_021D29C0,
    ov101_021D29E4,
    ov101_021D2A18,
    ov101_021D2A44,
    ov101_021D2A78,
    ov101_021D2AC8,
    ov101_021D2AE0,
    ov101_021D2AF8,
    ov101_021D2B28,
    ov101_021D2B3C,
    ov101_021D2B50,
    ov101_021D2B64,
    SlotsMinigame_Play_Exit
};

static void SlotsMinigame_InitReelTasks(Overlay101State *param0)
{
    u32 v0 = 0;
    UnkStruct_ov101_021D2D88 *v1 = param0->reelTasks;

    do {
        v1->state = 0;
        v1->reelIndex = v0;
        v1->overlayState = param0;
        v1->task = SysTask_Start(SlotsMinigame_ReelTaskCallback, &param0->reelTasks[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_DoneReelTasks(Overlay101State *param0)
{
    u32 v0 = 0;

    do {
        SysTask_Done(param0->reelTasks[v0].task);
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_StartReelStop(Overlay101State *param0, SlotsMinigame_ReelIndex param1)
{
    param0->reelTasks[param1].state = 1;
    param0->reelTasks[param1].done = 1;
}

static void SlotsMinigame_SetReelTaskState(Overlay101State *param0, SlotsMinigame_ReelIndex param1)
{
    param0->reelTasks[param1].state = 2;
}

static int SlotsMinigame_IsReelTaskDone(Overlay101State *param0, SlotsMinigame_ReelIndex param1)
{
    return param0->reelTasks[param1].done;
}

static void SlotsMinigame_ReelTaskCallback(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D2D88 *v0 = param1;
    Overlay101State *v1 = v0->overlayState;

    while (Unk_ov101_021D86C4[v0->state](v0, v1) == 1) {
        (void)0;
    }
}

static int SlotsMinigame_ReelTask_Idle(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    return 0;
}

static int SlotsMinigame_ReelTask_Spin(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    ov101_021D3FE8(param1, param0->reelIndex, param1->reelSpeed);
    return 0;
}

static int SlotsMinigame_ReelTask_Stop(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    param0->state++;
    param0->targetOffset = 0;
    param0->remainingSteps = 0;

    if (param1->skillStopActive == 1) {
        if (param1->isBonusSpin == 0) {
            if (ov101_021D2D88(param0, param1) == 0) {
                ov101_021D3780(param0, param1);
                param1->skillStopActive = 0;
            }
        } else {
            if (ov101_021D2DC0(param0, param1) == 0) {
                ov101_021D3830(param0, param1);
                param1->skillStopActive = 0;
            }
        }
    } else {
        if (param1->isBonusSpin == 0) {
            ov101_021D3780(param0, param1);
        } else {
            ov101_021D3830(param0, param1);
        }
    }

    return 1;
}

static int SlotsMinigame_ReelTask_Bounce(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    fx32 v0, v1;
    int v2 = param0->reelIndex;
    int v3 = 0;

    v0 = param1->reelPositions[v2] % (FX32_ONE * 32);

    if (v0) {
        v3 = 1;
        v1 = param1->reelSpeed;

        if (v0 < v1) {
            v1 = v0;
        }

        v0 = ov101_021D4024(param1, v2, v1);
    } else if (param0->remainingSteps) {
        v3 = 1;
        param0->remainingSteps--;
        ov101_021D3FE8(param1, v2, param1->reelSpeed);
        v0 = param1->reelPositions[v2] % (FX32_ONE * 32);
    }

    if ((v0 == 0) && (param0->remainingSteps == 0)) {
        fx32 v4[5] = { (FX32_ONE * 4), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 16) };
        s32 v5 = param0->remainingSteps;

        if (v5 > 4) {
            v5 = 4;
        }

        param0->bounceOffset = v4[v5];
        param0->bounceFrame = 0;
        param0->state++;

        if (v3 == 0) {
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_Done(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    int v0 = param0->reelIndex;

    param1->reelYOffsets[v0] = param0->bounceOffset;
    param0->bounceOffset = -param0->bounceOffset;
    param0->bounceFrame++;

    if ((param0->bounceFrame & 0x1) == 0) {
        param0->bounceOffset >>= 2;
    }

    if (param0->bounceOffset == 0) {
        param0->state = 0;
        param0->done = 0;
        param1->reelYOffsets[v0] = 0;
    }

    return 0;
}

static int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, Overlay101State *) = {
    SlotsMinigame_ReelTask_Idle,
    SlotsMinigame_ReelTask_Spin,
    SlotsMinigame_ReelTask_Stop,
    SlotsMinigame_ReelTask_Bounce,
    SlotsMinigame_ReelTask_Done,
};

static int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    if (param1->symbolSelectionFlags == 0) {
        return 0;
    }

    switch (param0->reelIndex) {
    case 0:
        return ov101_021D2DE0(param0, param1);
    case 1:
        return ov101_021D2E1C(param0, param1);
    case 2:
        return ov101_021D2E58(param0, param1);
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    if (param1->symbolSelectionFlags == 0) {
        return 0;
    }

    {
        SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(param1->symbolSelectionFlags);
        return ov101_021D3738(param0, param1, v0);
    }
}

static int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(param1->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D2E94(param0, param1, v0);
    }

    return ov101_021D2FAC(param0, param1, v0);
}

static int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(param1->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

static int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(param1->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

static int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2)
{
    int v0, v1, v2, v3, v4;
    int v5 = param0->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v5, v0) == param2) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (ov101_021D3B34(param1, v1, param2) == 1) {
                    param0->targetOffset = v0 + v1;
                    param0->remainingSteps = v1;
                    return 1;
                }
            }
        }
    }

    v2 = 4;

    if (param1->hasWin == 1) {
        v2 = 21;
    }

    v4 = (int)param1->reelOffsets[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v5, 1 - v0) == param2) {
            for (v1 = 0; v1 < 3; v1++) {
                if (ov101_021D3B34(param1, v0 + v1, param2) == 1) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->targetOffset = 3;
                            param0->remainingSteps = v0 + 2;
                            return 1;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->targetOffset = 3;
                            param0->remainingSteps = v0 + 2;
                            return 1;
                        }
                    }

                    param0->targetOffset = 1 + v1;
                    param0->remainingSteps = v0 + v1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = param0->reelIndex;

    if (ov101_021D394C(param0, param1, &v2, &v3, &v4) == 0) {
        return 0;
    }

    if (ov101_021D3B34(param1, 0, param2) == 1) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2) == param2) {
            param0->targetOffset = v2;
            param0->remainingSteps = 0;
            return 1;
        }

        if ((v3 != 0) && (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3) == param2)) {
            param0->targetOffset = v3;
            param0->remainingSteps = 0;
            return 1;
        }

        if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v4) == param2)) {
            param0->targetOffset = v4;
            param0->remainingSteps = 0;
            return 1;
        }
    }

    v5 = 4;

    if (param1->hasWin == 1) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v2;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->targetOffset = v2;
                        param0->remainingSteps = v0;
                        return 1;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->targetOffset = v3;
                        param0->remainingSteps = v0;
                        return 1;
                    }
                }
            } else {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->targetOffset = v3;
                        param0->remainingSteps = v0;
                        return 1;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->targetOffset = v2;
                        param0->remainingSteps = v0;
                        return 1;
                    }
                }
            }
        }

        return 0;
    }

    for (v0 = 1; v0 <= v5; v0++) {
        int v7 = v0 & 0x3;

        if (v7 == 0) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v2;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v3;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v4;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        } else if (v7 == 1) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v3;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v2;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        } else {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v4;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v2;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->targetOffset = v3;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2)
{
    int v0, v1, v2;
    int v3 = param0->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v3, v0) == param2) {
            param0->targetOffset = v0;
            param0->remainingSteps = 0;
            return 1;
        }
    }

    v2 = 4;

    if (param1->hasWin == 1) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v3, 1 - v0) == param2) {
            v1 = v0 % 4;

            if (v1 == 1) {
                param0->targetOffset = 3;
                param0->remainingSteps = v0 + 2;
                return 1;
            }

            if ((v1 == 2) || (v1 == 3)) {
                param0->targetOffset = 2;
                param0->remainingSteps = v0 + 1;
                return 1;
            }

            param0->targetOffset = 1;
            param0->remainingSteps = v0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = param0->reelIndex;

    if (ov101_021D394C(param0, param1, &v3, &v4, &v5) == 0) {
        return 0;
    }

    if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3) == param2) {
        param0->targetOffset = v3;
        param0->remainingSteps = 0;
        return 1;
    }

    if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4) == param2)) {
        param0->targetOffset = v4;
        param0->remainingSteps = 0;
        return 1;
    }

    if ((v5 != 0) && (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v5) == param2)) {
        param0->targetOffset = v5;
        param0->remainingSteps = 0;
        return 1;
    }

    v6 = 4;

    if (param1->hasWin == 1) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->targetOffset = v3;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        return 0;
    }

    v2 = (int)param1->reelOffsets[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                    param0->targetOffset = v3;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                    param0->targetOffset = v4;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                    param0->targetOffset = v4;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                    param0->targetOffset = v3;
                    param0->remainingSteps = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->targetOffset = v3;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->targetOffset = v4;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->targetOffset = v5;
                param0->remainingSteps = v0;
                return 1;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->targetOffset = v4;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->targetOffset = v5;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->targetOffset = v3;
                param0->remainingSteps = v0;
                return 1;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v5 - v0) == param2) {
                param0->targetOffset = v5;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v3 - v0) == param2) {
                param0->targetOffset = v3;
                param0->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, v7, v4 - v0) == param2) {
                param0->targetOffset = v4;
                param0->remainingSteps = v0;
                return 1;
            }
        }
    }

    return 0;
}

static int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, SlotsMinigame_ReelSymbol param2)
{
    int v0, v1, v2;
    int v3 = param0->reelIndex;

    v2 = 4;

    if (param1->hasWin == 1) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(param1, v3, 2 - v0) == param2) {
            param0->targetOffset = 2;
            param0->remainingSteps = v0;
            return 1;
        }
    }

    return 0;
}

static void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3AF0(param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (param0->reelIndex) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3B50(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3C9C(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3DD4(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        break;
    }

    GF_ASSERT(FALSE);
}

static void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - v0) != 3) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (param0->reelIndex) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D3F0C(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3F58(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3FA0(param0, param1, v0) == 0) {
                param0->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    GF_ASSERT(FALSE);
}

static int ov101_021D38E4(Overlay101State *param0)
{
    int v0 = 0, v1 = 0;

    do {
        if (param0->buttonStates[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

static int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    switch (param0->reelIndex) {
    case 0:
        if ((param1->buttonStates[1] != 1) || (param1->buttonStates[2] != 1)) {
            return 0;
        }

        break;
    case 1:
        if ((param1->buttonStates[0] != 1) || (param1->buttonStates[2] != 1)) {
            return 0;
        }

        break;
    case 2:
        if ((param1->buttonStates[0] != 1) || (param1->buttonStates[1] != 1)) {
            return 0;
        }

        break;
    }

    return 1;
}

static int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int *param2, int *param3, int *param4)
{
    SlotsMinigame_ButtonState v0 = param1->buttonStates[0];
    SlotsMinigame_ButtonState v1 = param1->buttonStates[1];
    SlotsMinigame_ButtonState v2 = param1->buttonStates[2];
    UnkStruct_ov101_021D2D88 *v3 = &param1->reelTasks[0];
    UnkStruct_ov101_021D2D88 *v4 = &param1->reelTasks[1];
    UnkStruct_ov101_021D2D88 *v5 = &param1->reelTasks[2];
    int v6 = v3->targetOffset;
    int v7 = v4->targetOffset;
    int v8 = v5->targetOffset;

    *param2 = 0;
    *param3 = 0;
    *param4 = 0;

    switch (param0->reelIndex) {
    case 0:
        if ((v1 != 1) && (v2 != 1)) {
            if (v7 == v8) {
                *param2 = v7;
                return 1;
            }

            if (v8 == 1) {
                *param2 = 3;
                return 1;
            }

            *param2 = 1;
            return 1;
        }

        if (v1 != 1) {
            if (v7 == 2) {
                *param2 = 1;
                *param3 = 2;
                *param4 = 3;
                return 1;
            }

            *param2 = v7;
            return 1;
        }

        if (v8 == 2) {
            *param2 = v8;
            return 1;
        }

        *param2 = 1;
        *param3 = 3;
        return 1;
    case 1:
        if ((v0 != 1) && (v2 != 1)) {
            if (v6 == v8) {
                *param2 = v6;
                return 1;
            }

            *param2 = 2;
            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 1;
                *param3 = 2;
                return 1;
            }

            *param2 = 2;
            *param3 = 3;
            return 1;
        }

        if (v8 == 2) {
            *param2 = 2;
            return 1;
        }

        if (v8 == 1) {
            *param2 = 1;
            *param3 = 2;
            return 1;
        }

        *param2 = 2;
        *param3 = 3;
        return 1;
    case 2:
        if ((v0 != 1) && (v1 != 1)) {
            if (v6 == v7) {
                *param2 = v6;
                return 1;
            }

            if (v6 == 1) {
                *param2 = 3;
            } else {
                *param2 = 1;
            }

            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *param2 = 2;
                return 1;
            }

            *param2 = 1;
            *param3 = 3;
            return 1;
        }

        if (v7 == 2) {
            *param2 = 1;
            *param3 = 2;
            *param4 = 3;
            return 1;
        }

        *param2 = v7;
        return 1;
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int ov101_021D3AF0(Overlay101State *param0, int param1)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 1 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 2 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 3 - param1);

    if (v0 == 3) {
        return 1;
    }

    return 0;
}

static int ov101_021D3B34(Overlay101State *param0, int param1, SlotsMinigame_ReelSymbol param2)
{
    if (param2 == 3) {
        return 1;
    }

    if (ov101_021D3AF0(param0, param1) == 0) {
        return 1;
    }

    return 0;
}

static int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[1].remainingSteps;
    int v4 = param1->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 1 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 3 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    return 0;
}

static int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[0].remainingSteps;
    int v4 = param1->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 1 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 3 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[0].remainingSteps;
    int v4 = param1->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 1 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 3 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[1].remainingSteps;
    int v4 = param1->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - param2);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[0].remainingSteps;
    int v4 = param1->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - param2);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->reelTasks[0].remainingSteps;
    int v4 = param1->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(param1, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(param1, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static void ov101_021D3FE8(Overlay101State *param0, SlotsMinigame_ReelIndex param1, fx32 param2)
{
    param0->reelPositions[param1] += param2;
    param0->reelPositions[param1] %= (FX32_ONE * (21 * 32));
    param0->reelOffsets[param1] = 21 - (((param0->reelPositions[param1]) / FX32_ONE) / 32);
}

static fx32 ov101_021D4024(Overlay101State *param0, SlotsMinigame_ReelIndex param1, fx32 param2)
{
    fx32 v0;

    v0 = param0->reelPositions[param1] % (FX32_ONE * 32);

    if (v0) {
        if (v0 < param2) {
            param2 = v0;
        }

        ov101_021D3FE8(param0, param1, param2);
        v0 = param0->reelPositions[param1] % (FX32_ONE * 32);
    }

    return v0;
}

static u32 SlotsMinigame_RandMod100(Overlay101State *param0)
{
    REC_LOG1(param0);
    u32 v0 = ((u32)LCRNG_Next()) % 100;
    RET_LOG1(v0);
    return v0;
}

static int SlotsMinigame_UnderflowRandByWeight(u32 weight, u32 *randPointer) // Some sort of countdown function maybe?
{
    REC_LOG2(weight, *randPointer);
    u32 v0 = *randPointer;

    (*randPointer) -= weight; // Subtract weight from value stored at Param1

    if ((int)(*randPointer) < 0) { // Underflow check?
        (*randPointer) = 0; // Set value at randPointer to 0 if an underflow occurred.
    }

    if (v0 < weight) { // If original value is less than decrease magnitude, return 1.
        RET_LOG1(1);
        return 1;
    }
    RET_LOG1(0);
    return 0; // Else, return 0?
}

static int SlotsMinigame_IsVariantChanceHit(Overlay101State *param0)
{
    REC_LOG1(param0);
    u32 v0 = SlotsMinigame_RandMod100(param0);
    u32 v1 = sSlotsMinigame_VariantChanceThresholds[param0->slotMachineVariant];

    if (v1 > v0) {
        RET_LOG1(1);
        return 1;
    }

    RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_SelectSymbolFlagsFromLCRNG(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    overlayState->symbolSelectionFlags = 0;

    if (SlotsMinigame_IsVariantChanceHit(overlayState) == 1) {
        u32 rand_u32 = SlotsMinigame_RandMod100(overlayState); // Decreased by the weights in sSlotsMinigame_SymbolFlagPairs
        const Struct_u16x2x4 *v1 = &sSlotsMinigame_SymbolFlagPairs[overlayState->slotMachineVariant];

        overlayState->symbolFlagRollCount++;

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_00.unk_00, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 3); // Set bit 3
            overlayState->symbolFlagBit3Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_00.unk_02, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 2); // Set bit 2
            overlayState->symbolFlagBit2Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_04.unk_00, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 7); // Set bit 7
            overlayState->symbolFlagBit7Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_04.unk_02, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 6); // Set bit 6
            overlayState->symbolFlagBit6Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_08.unk_00, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 5); // Set bit 5
            overlayState->symbolFlagBit5Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_08.unk_02, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 4); // Set bit 4
            overlayState->symbolFlagBit4Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->unk_0C.unk_00, &rand_u32)) {
            overlayState->symbolSelectionFlags |= (1 << 1); // Set bit 1
            overlayState->symbolFlagBit1Count++;
            return 1;
        }

        overlayState->symbolSelectionFlags |= (1 << 0); // Set bit 0
        overlayState->symbolFlagBit0Count++;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_VariantThresholds[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_SelectReelStopPattern(Overlay101State *overlayState)
{
    int v0;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigame_5To50x7x4 *v2 = sSlotsMinigame_SymbolCombinationWeights[overlayState->slotMachineVariant];

    for (v0 = 0; v0 < SLOTSMINIGAME_SYMBOL_06; v0++) { // [0,6)
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].probability5To50, &v1) == 1) { // if any of the probability5To50 cause an underflow
            overlayState->winningSymbolIndex = v2[v0].enum0To6;
            overlayState->reelStopPattern = v2[v0].enum0To3;
            overlayState->winChanceThreshold = sSlotsMinigame_CombinationChances[overlayState->winningSymbolIndex];

            switch (overlayState->reelStopPattern) {
            case SLOTSMINIGAME_REEL_STOP_PATTERN_00:
                overlayState->reelStopPatternCount0++;
                break;
            case SLOTSMINIGAME_REEL_STOP_PATTERN_01:
                overlayState->reelStopPatternCount1++;
                break;
            case SLOTSMINIGAME_REEL_STOP_PATTERN_02:
                overlayState->reelStopPatternCount2++;
                break;
            }

            return;
        }
    } // Crashes if none of the probabilities underflow?

    v0--; // Set it back to 5

    overlayState->winningSymbolIndex = v2[v0].enum0To6;
    overlayState->reelStopPattern = v2[v0].enum0To3;
    overlayState->winChanceThreshold = sSlotsMinigame_CombinationChances[overlayState->winningSymbolIndex];

    GF_ASSERT(FALSE); // Error condition?
}

static void SlotsMinigame_SelectClefairyVariant(Overlay101State *param0)
{
    u32 v0 = 0, v1 = SlotsMinigame_RandMod100(param0);
    const UnkStruct_ov101_021D9784 *v2 = sSlotsMinigame_AnimationVariants[param0->slotMachineVariant][param0->reelStopPattern];

    do {
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].unk_00, &v1) == 1) {
            param0->animationManager.clefairyVariant = v2[v0].unk_04; // v0=0

            switch (param0->animationManager.clefairyVariant) {
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_00:
                param0->animationVariantCount0++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_01:
                param0->animationVariantCount1++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_02:
                param0->animationVariantCount2++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < SLOTSMINIGAME_CLEFAIRY_VARIANT_03);

    param0->animationManager.clefairyVariant = SLOTSMINIGAME_CLEFAIRY_VARIANT_01;
    GF_ASSERT(FALSE);
}

static int SlotsMinigame_IsLowThresholdHit(Overlay101State *overlayState)
{
    u32 v0 = sSlotsMinigame_VariantChances[overlayState->slotMachineVariant];
    u32 v1 = SlotsMinigame_RandMod100(overlayState);

    if (v1 < v0) { // If LCRNG [0,100) less than [25,35]
        return 1;
    }

    return 0;
}

static void SlotsMinigame_SelectSymbolFlags(Overlay101State *overlayState)
{
    u32 v0;
    const u32 *v1 = sSlotsMinigame_SymbolFlagWeights[overlayState->slotMachineVariant]; // Effectively useless as all 6 variants if the same set of values: { 5, 15, 30, 50 }
    u32 v2 = SlotsMinigame_RandMod100(overlayState);

    overlayState->symbolSelectionFlags = 0; // 0s bitflag

    if (SlotsMinigame_IsLowThresholdHit(overlayState) == 0) { // LCRNG !< 25|30|35
        overlayState->lowThresholdMissCount++;

        switch (overlayState->winningSymbolIndex) {
        case SLOTSMINIGAME_SYMBOL_00:
        case SLOTSMINIGAME_SYMBOL_01:
        case SLOTSMINIGAME_SYMBOL_02:
            overlayState->symbolSelectionFlags |= (1 << 9); // If variant < 3, set bit 9
            overlayState->symbolFlagBit9Count++;
            return;
        case SLOTSMINIGAME_SYMBOL_03:
        case SLOTSMINIGAME_SYMBOL_04:
        case SLOTSMINIGAME_SYMBOL_05:
            overlayState->symbolSelectionFlags |= (1 << 8); // Else, set bit 8
            overlayState->symbolFlagBit8Count++;
            return;
        }

        GF_ASSERT(FALSE);
        overlayState->symbolSelectionFlags |= (1 << 9);
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[0], &v2) == 1) {
        overlayState->symbolSelectionFlags |= (1 << 2); // Set bit 2 if subtracting by 5 causes an underflow.
        overlayState->symbolFlagBit2Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == 1) {
        overlayState->symbolSelectionFlags |= (1 << 6); // Set bit 6 if subtracting by 15 causes an underflow.
        overlayState->symbolFlagBit6Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == 1) {
        overlayState->symbolSelectionFlags |= (1 << 4); // Set bit 4 if subtracting by 15 causes an underflow.

        overlayState->symbolFlagBit4Count++;
        return;
    }

    overlayState->symbolSelectionFlags = (1 << 0); // Set bit 0 if subtracting 35 still hasn't caused an underflow.
    overlayState->symbolFlagBit0Count++;
}

static int SlotsMinigame_IsChance1_3_5Hit(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_MissChanceThresholds[overlayState->slotMachineVariant];

    if (v0 < v1) { // < 3|5|7
        return 1;
    }

    return 0;
}

static int SlotsMinigame_IsChance3_5_7Hit(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_WinChanceThresholds[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_IsChance50_70_90Hit(Overlay101State *overlayState)
{
    u32 v0 = overlayState->winChanceThreshold;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);

    if (v1 < v0) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_ReduceChanceThreshold(Overlay101State *overlayState)
{
    u32 prob_50_70_90 = overlayState->winChanceThreshold;
    u32 rand = SlotsMinigame_RandMod100(overlayState);
    const u32 *weight_pair = sSlotsMinigame_ChanceReductionWeights[overlayState->slotMachineVariant];

    if (overlayState->bonusWinFlag == 2) {
        prob_50_70_90 -= 10;
    } else {
        if (SlotsMinigame_UnderflowRandByWeight(weight_pair[0], &rand) == 1) {
            prob_50_70_90 -= 10;
        } else if (SlotsMinigame_UnderflowRandByWeight(weight_pair[1], &rand) == 1) {
            prob_50_70_90 -= 5;
        }
    }

    if ((int)prob_50_70_90 < 0) {
        prob_50_70_90 = 0; // Check underflow, should never happen
    }

    overlayState->winChanceThreshold = prob_50_70_90;
}

static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_SelectProbabilityOutcome(Overlay101State *overlayState)
{
    int prob_enum_index;
    u32 current_prob = overlayState->winChanceThreshold;
    u32 rand = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigame_ProbEnum_ProbVec3D *v3 = sSlotsMinigame_ProbabilityOutcomeTable[overlayState->slotMachineVariant];

    for (prob_enum_index = 0; prob_enum_index < SLOTSMINIGAME_PROBABILITY_COUNT; prob_enum_index++) {
        if (current_prob >= v3[prob_enum_index].cutoffThreshold) {
            if (SlotsMinigame_UnderflowRandByWeight(v3[prob_enum_index].weight1, &rand) == 1) {
                return SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1;
            }

            if (SlotsMinigame_UnderflowRandByWeight(v3[prob_enum_index].weight2, &rand) == 1) {
                return SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_2;
            }

            return SLOTSMINIGAME_NO_UNDERFLOW;
        }
    }

    GF_ASSERT(FALSE); // Should be unreachable
    return SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_2;
}

static void Overlay101State_SetNextRandOf6(Overlay101State *overlayState)
{
    overlayState->inputSequenceVariant = LCRNG_Next() % 6;
}

static void SlotsMinigame_PlayTask_StartTask(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    SlotsMinigame_Play_TaskArgs *v0 = &overlayState->playTaskArgs;

    v0->state = 0;
    v0->payoutCollected = 0;
    v0->overlayState = overlayState;
    v0->task = SysTask_Start(SlotsMinigame_Play_TaskCallback, v0, 138);
    RET_LOG0();
}

static void SlotsMinigame_PlayTask_DoneTask(Overlay101State *param0)
{
    SysTask_Done(param0->playTaskArgs.task);
}

static void SlotsMinigame_PlayTask_StartPayoutCollection(Overlay101State *param0)
{
    param0->playTaskArgs.payoutCollected = 0;
    param0->playTaskArgs.payoutFrameCounter = 0;
    param0->playTaskArgs.state = 1;
}

static int SlotsMinigame_PlayTask_IsPayoutCollected(Overlay101State *param0)
{
    return param0->playTaskArgs.payoutCollected;
}

static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args)
{
    int v0;
    SlotsMinigame_Play_TaskArgs *v1 = args;
    Overlay101State *v2 = v1->overlayState;

    switch (v1->state) {
    case 0:
        break;
    case 1:
        SlotsMinigame_PlayTask_InitAnimationManagers(v1);
        v1->state++;
        break;
    case 2:
        if (((v1->overworldAnimationManager1 != NULL) && (ov101_021D505C(v1->overworldAnimationManager1) != 1)) || ((v1->overworldAnimationManager2 != NULL) && (ov101_021D505C(v1->overworldAnimationManager2) != 1))) {
            break;
        }

        v1->state++;
    case 3:
        if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) || (v2->currentPayout == 0)) {
            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);
            v2->coins += v2->currentPayout;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            if (v2->isBonusSpin == 1) {
                v2->bonusPayout += v2->currentPayout;
            }

            v2->currentPayout = 0;

            if (v1->overworldAnimationManager1 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager1);
                v1->overworldAnimationManager1 = NULL;
            }

            if (v1->overworldAnimationManager2 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager2);
                v1->overworldAnimationManager2 = NULL;
            }

            v1->payoutCollected = 1;
            v1->state = 0;

            return;
        }

        v0 = 0x3;

        if (gSystem.heldKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            v0 = 0x1;
        }

        v1->payoutFrameCounter++;

        if ((v1->payoutFrameCounter & v0) == 0) {
            v2->currentPayout--;
            v2->coins++;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);

            if (v2->isBonusSpin == 1) {
                v2->bonusPayout++;
            }
        }
    }
}

static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs)
{
    int v0;
    Overlay101State *v1 = taskArgs->overlayState;
    u32 v2 = v1->winningLines;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < SLOTSMINIGAME_PAYLINE_05; v0++, v2 >>= 1) {
        if (v2 & 0x1) { // bit 1 of unk_48
            if (taskArgs->overworldAnimationManager1 == NULL) {
                taskArgs->overworldAnimationManager1 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->currentPayout);
            } else if (taskArgs->overworldAnimationManager2 == NULL) {
                taskArgs->overworldAnimationManager2 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->currentPayout);
            } else {
                GF_ASSERT(FALSE);
            }
        }
    }
}

static void SlotsMinigame_InitAnimationManagerTask(Overlay101State *param0)
{
    REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->animationManager;

    v0->animationState = 0;
    v0->step = 0;
    v0->overlayState = param0;
    v0->task = SysTask_Start(SlotsMinigame_SystemTask_IterateAnimationFunctions, v0, 132);
    RET_LOG0();
}

static void SlotsMinigame_DoneAnimationManagerTask(Overlay101State *param0)
{
    REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->animationManager;
    SysTask_Done(v0->task);
    RET_LOG0();
}

static void SlotsMinigame_SetAnimationState(Overlay101State *param0, u32 param1)
{
    REC_LOG2(param0, param1);
    Overlay101_AnimationManager *v0 = &param0->animationManager;

    v0->animationState = param1;
    v0->step = 0;
    v0->done = 0;
    v0->frameCounter = 0;
    RET_LOG0();
}

static int SlotsMinigame_IsAnimationDone(Overlay101State *param0)
{
    REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->animationManager;
    RET_LOG1(v0->done);
    return v0->done;
}

static void SlotsMinigame_InitBonusDisplays(Overlay101State *param0)
{
    REC_LOG1(param0);
    param0->animationManager.hideDisplays = 0;
    param0->animationManager.leftIndicatorManager = SlotsMinigame_Play_InitLeftIndicatorManager(param0);
    param0->animationManager.rightIndicatorManager = SlotsMinigame_Play_InitRightIndicatorManager(param0);
    param0->animationManager.remainingSpinsCounter = SlotsMinigame_Play_InitRemainingSpinsCounter(param0);
    param0->animationManager.bonusPayoutCounter = SlotsMinigame_Play_InitBonusPayoutCounter(param0);
    RET_LOG0();
}

static void SlotsMinigame_FinishBonusDisplays(Overlay101State *param0)
{
    REC_LOG1(param0);
    param0->animationManager.hideDisplays = 1;

    OverworldAnimManager_Finish(param0->animationManager.leftIndicatorManager);
    OverworldAnimManager_Finish(param0->animationManager.rightIndicatorManager);
    OverworldAnimManager_Finish(param0->animationManager.remainingSpinsCounter);
    OverworldAnimManager_Finish(param0->animationManager.bonusPayoutCounter);
    RET_LOG0();
}

static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr)
{
    int v0;
    Overlay101_AnimationManager *v1 = aniManPtr;

    int (*const *v2)(Overlay101_AnimationManager *);

    do {
        v2 = SlotsMinigame_PointerToPointerToAnimationFunction[v1->animationState];
        v0 = v2[v1->step](v1);
    } while (v0 == 1);
}

static int ov101_021D4844(Overlay101_AnimationManager *param0)
{
    REC_LOG1(param0);
    param0->winSymbolPopupManager = SlotsMinigame_Play_InitWinSymbolPopupManager(param0->overlayState, param0->symbolVariant);
    param0->step++;

    RET_LOG1(0);
    return 0;
}

static int ov101_021D485C(Overlay101_AnimationManager *param0)
{
    REC_LOG1(param0);
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 0) {
        return 0;
    }

    SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_01);
    param0->step++;

    RET_LOG1(0);
    return 0;
}

static int ov101_021D4880(Overlay101_AnimationManager *param0)
{
    REC_LOG1(param0);
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 0) {
        return 0;
    }

    SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_05);
    param0->done = 1;
    param0->step++;

    RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_ReturnZero(Overlay101_AnimationManager *param0)
{
    REC_LOG1(param0);
    RET_LOG1(0);
    return 0;
}

static int (*const Unk_ov101_021D8648[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_ReturnZero,
};

static int (*const Unk_ov101_021D8690[])(Overlay101_AnimationManager *) = {
    ov101_021D4844,
    ov101_021D485C,
    ov101_021D4880,
    SlotsMinigame_ReturnZero,
};

static int Overlay101_AnimationManager_SetPopupState4(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_04);
    param0->step++;
    return 0;
}

static int SlotsMinigame_FinishAnimationManagerOnPopupDone(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        OverworldAnimManager_Finish(param0->winSymbolPopupManager);
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8678[])(Overlay101_AnimationManager *work) = {
    Overlay101_AnimationManager_SetPopupState4,
    SlotsMinigame_FinishAnimationManagerOnPopupDone,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D48E8(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_02);
    param0->step++;
    return 0;
}

static int ov101_021D4900(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        param0->leverManager = SlotsMinigame_Play_InitLeverManager(param0->overlayState);
        param0->clefairyManager = SlotsMinigame_Play_InitClefairyManager(param0->overlayState, param0->clefairyVariant);
        param0->step++;
    }

    return 0;
}

static int ov101_021D492C(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_01);
        SlotsMinigame_Play_SetWinSymbolPopupVisible(param0->winSymbolPopupManager, 1);
        param0->step++;
    }

    return 0;
}

static int ov101_021D4954(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        OverworldAnimManager_Finish(param0->leverManager);
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8714[])(Overlay101_AnimationManager *) = {
    ov101_021D48E8,
    ov101_021D4900,
    ov101_021D492C,
    ov101_021D4954,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4978(Overlay101_AnimationManager *param0)
{
    param0->leverManager = SlotsMinigame_Play_InitLeverManager(param0->overlayState);
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_02);
    param0->step++;
    return 0;
}

static int ov101_021D4998(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        OverworldAnimManager_Finish(param0->clefairyManager);
        OverworldAnimManager_Finish(param0->leverManager);
        SlotsMinigame_Play_SetWinSymbolPopupVisible(param0->winSymbolPopupManager, 0);
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_03);
        param0->step++;
    }

    return 0;
}

static int ov101_021D49CC(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_04);
        param0->step++;
    }

    return 0;
}

static int ov101_021D49EC(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        OverworldAnimManager_Finish(param0->winSymbolPopupManager);
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D86EC[])(Overlay101_AnimationManager *) = {
    ov101_021D4978,
    ov101_021D4998,
    ov101_021D49CC,
    ov101_021D49EC,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4A10(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_03);
    param0->curtainManager = SlotsMinigame_Play_InitCurtainManager(param0->overlayState);
    param0->frameCounter = 0;
    param0->step++;
    return 0;
}

static int ov101_021D4A30(Overlay101_AnimationManager *param0)
{
    param0->frameCounter++;

    if (param0->frameCounter >= 48) {
        param0->frameCounter = 0;
        param0->step++;
        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
        SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_04);
    }

    return 0;
}

static int ov101_021D4A5C(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsCurtainDone(param0->curtainManager) == 1) {
        SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_03);
        OverworldAnimManager_Finish(param0->curtainManager);
        param0->step++;
        param0->frameCounter = 0;
        param0->done = 1;
    }

    return 0;
}

static int (*const Unk_ov101_021D86A0[])(Overlay101_AnimationManager *) = {
    ov101_021D4A10,
    ov101_021D4A30,
    ov101_021D4A5C,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4A8C(Overlay101_AnimationManager *param0)
{
    const UnkStruct_ov101_021D87A8 *v0 = &Unk_ov101_021D87A8[param0->overlayState->inputSequenceVariant];

    param0->step++;
    param0->inputIndex = 0;

    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, v0->unk_0C[param0->inputIndex]);

    return 0;
}

static int ov101_021D4AB8(Overlay101_AnimationManager *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (param0->overlayState->buttonStates[v0] != 1) {
            v1++;
        }
    }

    if ((param0->inputIndex < 2) && (param0->inputIndex != v1)) {
        const UnkStruct_ov101_021D87A8 *v2 = &Unk_ov101_021D87A8[param0->overlayState->inputSequenceVariant];

        param0->inputIndex = v1;
        SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, v2->unk_0C[param0->inputIndex]);
    }

    return 0;
}

static int (*const Unk_ov101_021D8684[])(Overlay101_AnimationManager *) = {
    ov101_021D4A8C,
    ov101_021D4AB8,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4AFC(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_03);
    param0->step++;
    return 0;
}

static int (*const Unk_ov101_021D8654[])(Overlay101_AnimationManager *) = {
    ov101_021D4AFC,
    SlotsMinigame_ReturnZero
};

static int ov101_021D4B14(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_FinishBonusDisplays(param0->overlayState);
    param0->leverManager = SlotsMinigame_Play_InitLeverManager(param0->overlayState);
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_02);
    param0->step++;
    return 0;
}

static int ov101_021D4B38(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        OverworldAnimManager_Finish(param0->clefairyManager);
        OverworldAnimManager_Finish(param0->leverManager);
        SlotsMinigame_Play_SetWinSymbolPopupVisible(param0->winSymbolPopupManager, 0);
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_03);
        param0->step++;
    }

    return 0;
}

static int ov101_021D4B6C(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        SlotsMinigame_Play_InitWinTextEffect(param0->overlayState);
        SlotsMinigame_Play_InitBonusTextEffect(param0->overlayState);
        SlotsMinigame_Play_InitNumberDisplay(param0->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_00);
        SlotsMinigame_Play_InitNumberDisplay(param0->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_01);
        param0->step++;
    }

    return 0;
}

static int ov101_021D4BA0(Overlay101_AnimationManager *param0)
{
    param0->frameCounter++;

    if (param0->frameCounter >= 45) {
        param0->frameCounter = 0;
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_04);
        param0->step++;
    }

    return 0;
}

static int ov101_021D4BC4(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        OverworldAnimManager_Finish(param0->winSymbolPopupManager);
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8728[])(Overlay101_AnimationManager *) = {
    ov101_021D4B14,
    ov101_021D4B38,
    ov101_021D4B6C,
    ov101_021D4BA0,
    ov101_021D4BC4,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4BE8(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_04);
    param0->done = 1;
    param0->step++;
    return 0;
}

static int (*const Unk_ov101_021D8664[])(Overlay101_AnimationManager *) = {
    ov101_021D4BE8,
    SlotsMinigame_ReturnZero
};

static int ov101_021D4C04(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_08);
    param0->done = 1;
    param0->step++;
    return 0;
}

static int (*const Unk_ov101_021D865C[])(Overlay101_AnimationManager *) = {
    ov101_021D4C04,
    SlotsMinigame_ReturnZero,
};

static int ov101_021D4C20(Overlay101_AnimationManager *param0)
{
    SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_06);
    param0->step++;
    param0->done = 1;
    return 0;
}

static int (*const Unk_ov101_021D864C[])(Overlay101_AnimationManager *) = {
    ov101_021D4C20,
    SlotsMinigame_ReturnZero
};

static int ov101_021D4C3C(Overlay101_AnimationManager *param0)
{
    param0->leverManager = SlotsMinigame_Play_InitLeverManager(param0->overlayState);
    SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_02);
    param0->hideDisplays = 1;
    param0->step++;
    return 0;
}

static int ov101_021D4C60(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        OverworldAnimManager_Finish(param0->leverManager);
        OverworldAnimManager_Finish(param0->clefairyManager);
        SlotsMinigame_Play_SetWinSymbolPopupVisible(param0->winSymbolPopupManager, 0);
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_03);
        param0->frameCounter = 0;
        param0->step++;
    }

    return 0;
}

static int ov101_021D4C98(Overlay101_AnimationManager *param0)
{
    param0->frameCounter++;

    if (param0->frameCounter >= 30) {
        param0->frameCounter = 0;
        param0->step++;
        SlotsMinigame_Play_SetWinSymbolPopupState(param0->winSymbolPopupManager, SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_02);
    }

    return 0;
}

static int ov101_021D4CBC(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsWinSymbolPopupDone(param0->winSymbolPopupManager) == 1) {
        param0->leverManager = SlotsMinigame_Play_InitLeverManager(param0->overlayState);
        param0->clefairyManager = SlotsMinigame_Play_InitClefairyManager(param0->overlayState, param0->clefairyVariant);
        param0->hideDisplays = 0;
        param0->step++;
    }

    return 0;
}

static int ov101_021D4CEC(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        SlotsMinigame_Play_SetClefairyState(param0->clefairyManager, SLOTSMINIGAME_CLEFAIRY_STATE_01);
        SlotsMinigame_Play_SetWinSymbolPopupVisible(param0->winSymbolPopupManager, 1);
        param0->step++;
    }

    return 0;
}

static int ov101_021D4D14(Overlay101_AnimationManager *param0)
{
    if (SlotsMinigame_Play_IsClefairyDone(param0->clefairyManager) == 1) {
        OverworldAnimManager_Finish(param0->leverManager);
        param0->done = 1;
        param0->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8758[])(Overlay101_AnimationManager *) = {
    ov101_021D4C3C,
    ov101_021D4C60,
    ov101_021D4C98,
    ov101_021D4CBC,
    ov101_021D4CEC,
    ov101_021D4D14,
    SlotsMinigame_ReturnZero
};

static int (*const *const SlotsMinigame_PointerToPointerToAnimationFunction[13])(Overlay101_AnimationManager *) = {
    Unk_ov101_021D8648,
    Unk_ov101_021D8690,
    Unk_ov101_021D8678,
    Unk_ov101_021D8714,
    Unk_ov101_021D86EC,
    Unk_ov101_021D86A0,
    Unk_ov101_021D8684,
    Unk_ov101_021D8654,
    Unk_ov101_021D8728,
    Unk_ov101_021D8664,
    Unk_ov101_021D865C,
    Unk_ov101_021D864C,
    Unk_ov101_021D8758,
};

static void ov101_021D4D38(Overlay101State *param0)
{
    void *v0;
    NNSG2dPaletteData *v1;
    SlotsMinigame_RawPalletData *v2 = &param0->rawPaletteData;

    v2->overlayState = param0;
    v0 = SlotsMinigame_CopyArchive(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    ov101_021D4EA8(v1, 0x1, v2->unk_04);
    ov101_021D4EA8(v1, 0x2, v2->unk_A4[SLOTSMINIGAME_PAYLINE_00]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[SLOTSMINIGAME_PAYLINE_01]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[SLOTSMINIGAME_PAYLINE_02]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[SLOTSMINIGAME_PAYLINE_03]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[SLOTSMINIGAME_PAYLINE_04]);

    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 5, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_24);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 6, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_44);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 7, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_64);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 74, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[SLOTSMINIGAME_PAYLINE_00]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[SLOTSMINIGAME_PAYLINE_01]);
    ov101_021D4EA8(v1, 0, v2->unk_144[SLOTSMINIGAME_PAYLINE_02]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[SLOTSMINIGAME_PAYLINE_03]);
    ov101_021D4EA8(v1, 0, v2->unk_144[SLOTSMINIGAME_PAYLINE_04]);
    Heap_Free(v0);
}

static void ov101_021D4EA4(Overlay101State *param0)
{
    return;
}

static void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2)
{
    int v0;
    u16 *v1 = param0->pRawData;

    v1 = &v1[param1 * 16];

    for (v0 = 0; v0 < 16; v0++) {
        param2[v0] = v1[v0];
    }
}

static void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3)
{
    const UnkStruct_ov101_021D4EC0 *v0 = (UnkStruct_ov101_021D4EC0 *)&param0;
    const UnkStruct_ov101_021D4EC0 *v1 = (UnkStruct_ov101_021D4EC0 *)&param1;

    if (param2 > 16) {
        param2 = 16;
    }

    (*param3) = (v0->unk_00_0 + ((v1->unk_00_0 - v0->unk_00_0) * param2 >> 4)) | ((v0->unk_00_5 + ((v1->unk_00_5 - v0->unk_00_5) * param2 >> 4)) << 5) | ((v0->unk_00_10 + ((v1->unk_00_10 - v0->unk_00_10) * param2 >> 4)) << 10);
}

static void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3)
{
    int v0 = 0;

    do {
        ov101_021D4EC0(param0[v0], param1[v0], param2, &param3[v0]);
        v0++;
    } while (v0 < 16);
}

static void ov101_021D4F40(Overlay101State *param0, u32 param1, int param2, u16 *param3)
{
    LOG("%s/LoadPalette?", __func__);
    Bg_LoadPalette(param1, param3, PALETTE_SIZE_BYTES, PLTT_OFFSET(param2));
}

static int Unk_ov101_021D9E60[SLOTSMINIGAME_PAYLINE_05] = {
    0x2,
    0x3,
    0xc,
    0x4,
    0xb,
};

static void ov101_021D4F58(Overlay101State *param0, SlotsMinigame_Payline param1)
{
    LOG("%s/PaletteData?");
    SlotsMinigame_RawPalletData *v0 = &param0->rawPaletteData;
    int v1 = Unk_ov101_021D9E60[param1];

    ov101_021D4F40(param0, 1, v1, v0->unk_A4[param1]);
}

static void ov101_021D4F78(Overlay101State *param0, SlotsMinigame_Payline param1)
{
    SlotsMinigame_RawPalletData *v0 = &param0->rawPaletteData;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 10, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FB8(Overlay101State *param0, SlotsMinigame_Payline param1)
{
    SlotsMinigame_RawPalletData *v0 = &param0->rawPaletteData;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 12, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FF8(Overlay101State *param0)
{
    LOG("%s/PayoutLoop");
    int v0 = SLOTSMINIGAME_PAYLINE_00;

    do {
        ov101_021D4F58(param0, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_05);
}

static void ov101_021D5010(Overlay101State *param0)
{
    int v0 = SLOTSMINIGAME_PAYLINE_00;

    do {
        ov101_021D4F78(param0, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_05);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_Payline play_1_0_state, u32 param2)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    SlotsMinigame_PlayTask_AnimationManager_UserData v2;

    v2.payline = play_1_0_state;
    v2.payout = param2;
    v2.overlayState = overlayState;

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &Unk_ov101_021D86B0, &v1, 0, &v2, 143);

    return v0;
}

static int ov101_021D505C(OverworldAnimManager *param0)
{
    SlotsMinigame_AnimationManager_Context *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->vblankStage;
}

static int ov101_021D5068(OverworldAnimManager *param0, void *param1)
{
    const SlotsMinigame_PlayTask_AnimationManager_UserData *v0;
    SlotsMinigame_AnimationManager_Context *v1 = param1;

    v0 = (const SlotsMinigame_PlayTask_AnimationManager_UserData *)OverworldAnimManager_GetUserData(param0);
    v1->overlayState = v0->overlayState;
    v1->payline = v0->payline;
    v1->payout = v0->payout;
    v1->rawPaletteData = &v1->overlayState->rawPaletteData;

    return 1;
}

static void ov101_021D508C(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_AnimationManager_Context *v0 = param1;
    ov101_021D4F58(v0->overlayState, v0->payline);
}

static void ov101_021D5098(OverworldAnimManager *param0, void *param1)
{
    int v0;
    SlotsMinigame_AnimationManager_Context *v1 = param1;
    int v2 = Unk_ov101_021D9E60[v1->payline];
    u16 *v3 = v1->rawPaletteData->unk_1E4[v1->payline];
    const u16 *v4 = v1->rawPaletteData->unk_A4[v1->payline];
    const u16 *v5 = v1->rawPaletteData->unk_144[v1->payline];

    switch (v1->state) {
    case 0:
        v1->yOffset += 0x4000;

        if (v1->yOffset > (FX32_ONE * 16)) {
            v1->yOffset = (FX32_ONE * 16);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 16) {
            v1->state++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 1:
        v1->yOffset -= 0x4000;

        if (v1->yOffset < (FX32_ONE * 0)) {
            v1->yOffset = (FX32_ONE * 0);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 0) {
            v1->step++;

            if (v1->step >= 4) {
                if (v1->payout) {
                    v1->state++;
                    v1->vblankStage = 1;
                } else {
                    v1->state = 4;
                    v1->vblankStage = 1;
                }
            } else {
                v1->state--;
            }
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 2:
        v1->yOffset += 0x8000;

        if (v1->yOffset > (FX32_ONE * 16)) {
            v1->yOffset = (FX32_ONE * 16);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 16) {
            v1->state++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 3:
        v1->yOffset -= 0x8000;

        if (v1->yOffset < (FX32_ONE * 0)) {
            v1->yOffset = (FX32_ONE * 0);
        }

        v0 = ((v1->yOffset) / FX32_ONE);

        if (v0 == 0) {
            v1->state--;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 4:
        break;
    }
}

static const OverworldAnimManagerFuncs Unk_ov101_021D86B0 = {
    sizeof(SlotsMinigame_AnimationManager_Context),
    ov101_021D5068,
    ov101_021D508C,
    ov101_021D5098,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs Unk_ov101_021D8700;

static void ov101_021D5200(Overlay101State *param0)
{
    VecFx32 v0 = { 0, 0, 0 };

    GF_ASSERT(param0->playTaskArgs.overworldAnimationManager1 == NULL);
    param0->playTaskArgs.overworldAnimationManager1 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D8700, &v0, 0, param0, 143);
}

static void ov101_021D5244(Overlay101State *param0)
{
    LOG("%s/ExitOnStartPressed", __func__);
    if (param0->playTaskArgs.overworldAnimationManager1 != NULL) {
        OverworldAnimManager_Finish(param0->playTaskArgs.overworldAnimationManager1);
        param0->playTaskArgs.overworldAnimationManager1 = NULL;
    }

    ov101_021D4FF8(param0);
}

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

static const UnkStruct_ov101_021D8938 Unk_ov101_021D8938[] = {
    { LB_WAIT_DATA(30) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3) | (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1) | (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 4), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 4), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(8) },
    { (1 << 2), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 2), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 0), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 0), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 1), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 1), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(2) },
    { (1 << 3), (FX32_ONE * 0), (FX32_ONE * 14), 0x4000 },
    { LB_WAIT_DATA(1) },
    { (1 << 3), (FX32_ONE * 14), (FX32_ONE * 0), 0x4000 },
    { LB_WAIT_DATA(16) },
    { (1 << 6), 1, 0, 0 },
};

static void ov101_021D5268(UnkStruct_ov101_021D5388 *param0)
{
    u32 v0;
    int v1, v2, v3;
    u16 *v4;
    const u16 *v5, *v6;
    const UnkStruct_ov101_021D8938 *v7 = &Unk_ov101_021D8938[param0->unk_04];

    for (v1 = 0, v2 = 1, v0 = (1 << 0); v0 <= (1 << 4); v1++, v0 <<= 1) {
        if (v7->unk_00 & v0) {
            if (param0->unk_08 == 0) {
                param0->unk_14[v1] = v7->unk_04;
                v2 = 0;
            } else {
                if (v7->unk_04 < v7->unk_08) {
                    param0->unk_14[v1] += v7->unk_0C;

                    if (param0->unk_14[v1] >= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                } else {
                    param0->unk_14[v1] -= v7->unk_0C;

                    if (param0->unk_14[v1] <= v7->unk_08) {
                        param0->unk_14[v1] = v7->unk_08;
                    } else {
                        v2 = 0;
                    }
                }
            }

            v3 = Unk_ov101_021D9E60[v1];
            v5 = param0->unk_2C->unk_A4[v1];
            v6 = param0->unk_2C->unk_144[v1];
            v4 = param0->unk_2C->unk_1E4[v1];

            ov101_021D4F18(v5, v6, ((param0->unk_14[v1]) / FX32_ONE), v4);
            ov101_021D4F40(param0->unk_28, 1, v3, v4);
        }
    }

    for (; v0 <= (1 << 5); v0 <<= 1) {
        if (v7->unk_00 & (1 << 5)) {
            param0->unk_0C += FX32_ONE;

            if (param0->unk_0C >= v7->unk_04) {
                param0->unk_0C = 0;
            } else {
                v2 = 0;
            }
        }
    }

    param0->unk_08 = 1;

    if (v2 == 1) {
        param0->unk_08 = 0;
        param0->unk_04++;
        v7 = &Unk_ov101_021D8938[param0->unk_04];

        if (v7->unk_00 == (1 << 6)) {
            param0->unk_04 = (int)v7->unk_04;
            param0->unk_04 = 0;
        }
    }
}

static int ov101_021D5388(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;

    v0->unk_28 = (Overlay101State *)OverworldAnimManager_GetUserData(param0);
    v0->unk_2C = &v0->unk_28->rawPaletteData;

    return 1;
}

static void ov101_021D53A0(OverworldAnimManager *param0, void *param1)
{
    return;
}

static void ov101_021D53A4(OverworldAnimManager *param0, void *param1)
{
    UnkStruct_ov101_021D5388 *v0 = param1;
    ov101_021D5268(v0);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D8700 = {
    sizeof(UnkStruct_ov101_021D5388),
    ov101_021D5388,
    ov101_021D53A0,
    ov101_021D53A4,
    OverworldAnimManager_DummyRenderFunc
};

static void ov101_021D53B0(Overlay101State *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D542C, v0, 143);
}

static void ov101_021D53D4(Overlay101State *param0)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D548C, v0, 143);
}

static void ov101_021D53F8(Overlay101State *param0, int param1)
{
    UnkStruct_ov101_021D53B0 *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(UnkStruct_ov101_021D53B0));

    v0->unk_00 = 0;
    v0->unk_08 = param1;
    v0->unk_04 = (FX32_ONE * 8);
    v0->unk_0C = param0;

    SysTask_Start(ov101_021D54EC, v0, 143);
    Sound_PlayEffect(SEQ_SE_DP_025_sseq);
}

static void ov101_021D542C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->rawPaletteData;
    const u16 *v2 = v1->unk_04;
    const u16 *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D548C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->rawPaletteData;
    const u16 *v2 = v1->unk_24;
    const u16 *v3 = v1->unk_04;
    u16 *v4 = v1->unk_84;
    u16 v5;

    v0->unk_04 += 0x800;
    v5 = ((v0->unk_04) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    ov101_021D4F18(v2, v3, v5, v4);
    ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

    if ((v5 == 16) || (v0->unk_0C->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D54EC(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->rawPaletteData;
    const u16 *v2, *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    int v5;

    if (v0->unk_0C->state == 63) {
        Heap_Free(v0);
        SysTask_Done(param0);
        return;
    }

    if (v0->unk_08 == 0) {
        v2 = v1->unk_44;
    } else {
        v2 = v1->unk_64;
    }

    switch (v0->unk_00) {
    case 0:
        v0->unk_04 += 0x1000;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 > 16) {
            v5 = 16;
            v0->unk_00++;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);
        break;
    case 1:
        v0->unk_04 -= 0x400;
        v5 = ((v0->unk_04) / FX32_ONE);

        if (v5 < 0) {
            v5 = 0;
        }

        ov101_021D4F18(v3, v2, v5, v4);
        ov101_021D4F40(v0->unk_0C, 7, 0x1, v4);

        if (v5 == 0) {
            Heap_Free(v0);
            SysTask_Done(param0);
        }
    }
}

SlotsMinigame_ReelSymbol SlotsMinigame_GetReelSymbolAtOffset(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset)
{
    int v0 = (overlayState->reelOffsets[reelIndex] + offset) % 21;

    if (v0 < 0) {
        v0 = 21 + v0;
    }

    return sSlotsMinigame_ReelStrips[reelIndex][v0];
}

SlotsMinigame_ReelSymbol SlotsMinigame_GetVisibleReelSymbol(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, int offset)
{
    int v0 = 0;

    if (overlayState->reelPositions[reelIndex] % (FX32_ONE * 32)) {
        v0--;
    }

    return SlotsMinigame_GetReelSymbolAtOffset(overlayState, reelIndex, offset + v0);
}

static int SlotsMinigame_GetButtonPressState(u32 param0)
{
    u32 v0 = gSystem.pressedKeys & param0;

    if (v0 == param0) {
        return 2;
    }

    if (v0 & param0) {
        return 1;
    }

    return 0;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 param0)
{
    if (param0 & ((1 << 0) | (1 << 1))) {
        return 2;
    }

    if (param0 & ((1 << 2) | (1 << 3))) {
        return 3;
    }

    if (param0 & ((1 << 4) | (1 << 5))) {
        return 4;
    }

    if (param0 & ((1 << 6) | (1 << 7))) {
        return 5;
    }

    if (param0 & (1 << 8)) {
        return 1;
    }

    if (param0 & (1 << 9)) {
        return 0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckTopPayline(Overlay101State *param0)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(param0, 1, 1);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckMiddlePayline(Overlay101State *param0)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 2);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(param0, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(param0, 2, 2);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckBottomPayline(Overlay101State *param0)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(param0, 1, 3);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalDownPayline(Overlay101State *param0)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(param0, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalUpPayline(Overlay101State *param0)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(param0, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(param0, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetWinningLines(Overlay101State *param0, u32 param1, u32 *param2)
{
    u32 v0, v1;

    *param2 = 0;

    v1 = 6;
    v0 = SlotsMinigame_CheckTopPayline(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 1);
    }

    v0 = SlotsMinigame_CheckMiddlePayline(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 0);
    }

    v0 = SlotsMinigame_CheckBottomPayline(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 2);
    }

    v0 = SlotsMinigame_CheckDiagonalDownPayline(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 3);
    }

    v0 = SlotsMinigame_CheckDiagonalUpPayline(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 4);
    }

    return v1;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetMiddleLineWin(Overlay101State *param0, u32 param1, u32 *param2)
{
    u32 v0;

    *param2 = 0;
    v0 = SlotsMinigame_CheckMiddlePayline(param0);

    if (v0 != 6) {
        GF_ASSERT(v0 == 2);
        *param2 |= (1 << 0);
    }

    return v0;
}

static SlotsMinigame_SymbolVariant SlotsMinigame_GetSymbolVariantFromFlags(u32 param0)
{
    if (param0 & ((1 << 0) | (1 << 1))) {
        return SLOTSMINIGAME_SYMBOL_VARIANT_01;
    }

    if (param0 & ((1 << 2) | (1 << 3))) {
        return SLOTSMINIGAME_SYMBOL_VARIANT_00;
    }

    if (param0 & ((1 << 4) | (1 << 5))) {
        return SLOTSMINIGAME_SYMBOL_VARIANT_02;
    }

    if (param0 & ((1 << 6) | (1 << 7))) {
        return SLOTSMINIGAME_SYMBOL_VARIANT_03;
    }

    GF_ASSERT(FALSE);
    return SLOTSMINIGAME_SYMBOL_VARIANT_04;
}

static void SlotsMinigame_ClearInputSequence(Overlay101State *param0)
{
    int v0 = 0;

    do {
        param0->inputSequence[v0] = 0;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_AppendInputSequence(Overlay101State *param0, u32 param1)
{
    int v0 = 0;

    do {
        if (param0->inputSequence[v0] == 0) {
            break;
        }

        v0++;
    } while (v0 < 3);

    GF_ASSERT(v0 < 3);
    param0->inputSequence[v0] = param1;
}

static int SlotsMinigame_IsInputSequenceCorrect(Overlay101State *param0)
{
    int v0 = 0;
    u32 v1[3] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A };

    do {
        if ((param0->inputSequence[v0] != 0) && (param0->inputSequence[v0] != v1[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static int SlotsMinigame_IsInputSequenceCorrectForRandom(Overlay101State *param0)
{
    int v0 = 0;
    const UnkStruct_ov101_021D87A8 *v1 = &Unk_ov101_021D87A8[param0->inputSequenceVariant];

    do {
        if ((param0->inputSequence[v0] != 0) && (param0->inputSequence[v0] != v1->unk_00[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static void SlotsMinigame_SetReelWindowHighlighted(Overlay101State *param0, SlotsMinigame_ReelIndex param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->bgConfig, 1, v0[0], v0[1], 3, 2, 6);
    Bg_ScheduleTilemapTransfer(param0->bgConfig, 1);
}

static void SlotsMinigame_SetReelWindowNormal(Overlay101State *param0, SlotsMinigame_ReelIndex param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->bgConfig, 1, v0[0], v0[1], 3, 2, 5);
    Bg_ScheduleTilemapTransfer(param0->bgConfig, 1);
}

static u32 SlotsMinigame_GetPayout(Overlay101State *param0)
{
    int v0, v1;
    SlotsMinigame_ReelSymbol v2 = param0->winningSymbol;
    u32 v3 = param0->winningLines;

    GF_ASSERT(v2 != 6);

    for (v0 = 0, v1 = 0; v0 < SLOTSMINIGAME_PAYLINE_05; v0++, v3 >>= 1) {
        if (v3 & 0x1) {
            v1 += sSlotsMinigame_NormalLinePayouts[v2];
        }
    }

    return v1;
}

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_STATE_06, SLOTSMINIGAME_CLEFAIRY_STATE_05, SLOTSMINIGAME_CLEFAIRY_STATE_07 },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_STATE_06, SLOTSMINIGAME_CLEFAIRY_STATE_07, SLOTSMINIGAME_CLEFAIRY_STATE_05 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_STATE_05, SLOTSMINIGAME_CLEFAIRY_STATE_06, SLOTSMINIGAME_CLEFAIRY_STATE_07 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_STATE_05, SLOTSMINIGAME_CLEFAIRY_STATE_07, SLOTSMINIGAME_CLEFAIRY_STATE_06 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_STATE_07, SLOTSMINIGAME_CLEFAIRY_STATE_06, SLOTSMINIGAME_CLEFAIRY_STATE_05 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_STATE_07, SLOTSMINIGAME_CLEFAIRY_STATE_05, SLOTSMINIGAME_CLEFAIRY_STATE_06 },
    },
};

static const int Unk_ov101_021D8740[3][2] = {
    { 0x7, 0x11 },
    { 0xf, 0x11 },
    { 0x16, 0x11 },
};
