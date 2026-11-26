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
#include "cno_debug.h"
#include "enums.h"
#include "heap.h"
#include "math_util.h"
#include "overworld_anim_manager.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"

typedef struct {
    u16 red : 5;
    u16 green : 5;
    u16 blue : 5;
    u16 unused : 1;
} SlotsMinigame_Color555;

typedef struct {
    u32 buttons[3];
    SlotsMinigame_ClefairyAnimation clefairyAnimations[3];
} SlotsMinigame_InputSequenceVariant;

typedef struct {
    SlotsMinigame_PaylineIndex payline;
    u32 payout;
    Overlay101State *overlayState;
} SlotsMinigame_PlayTask_AnimationManager_UserData;

typedef struct {
    int state;
    int step;
    int done;
    int vblankStage;
    SlotsMinigame_PaylineIndex payline;
    u32 payout;
    fx32 yOffset;
    Overlay101State *overlayState;
    SlotsMinigame_RawPaletteData *rawPaletteData;
} SlotsMinigame_AnimationManager_Context;

typedef struct {
    int unused_00;
    int keyframeIndex;
    int initialized;
    fx32 waitTimer;
    SlotsMinigame_PaylineIndex unusedPayline;
    fx32 blendAmounts[5];
    Overlay101State *overlayState;
    SlotsMinigame_RawPaletteData *rawPaletteData;
} SlotsMinigame_PaylinePaletteAnimationContext;

typedef struct {
    u32 paylineMask;
    fx32 startValue;
    fx32 endValue;
    fx32 step;
} SlotsMinigame_PaylinePaletteKeyframe;

typedef struct {
    int state;
    fx32 blendAmount;
    int flashPaletteIndex;
    Overlay101State *overlayState;
} SlotsMinigame_PaletteFadeTask;

static void SlotsMinigame_RandomizeReelPositions(Overlay101State *overlayState);
static void SlotsMinigame_InitReelTasks(Overlay101State *overlayState);
static void SlotsMinigame_DoneReelTasks(Overlay101State *overlayState);
static void SlotsMinigame_StartReelStop(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex);
static void SlotsMinigame_SetReelTaskState(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex);
static int SlotsMinigame_IsReelTaskDone(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex);
static void SlotsMinigame_ReelTaskCallback(SysTask *task, void *reelTask);
static int SlotsMinigame_ReelTask_SelectLuckyStopTarget(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_SelectPointingRoundLuckyStopTarget(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel1(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_FindTargetSymbolForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol);
static int SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol);
static int SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol);
static int SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol);
static int SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol);
static void SlotsMinigame_ReelTask_SelectNonWinningStop(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static void SlotsMinigame_ReelTask_SelectNonWinningPointingRoundStop(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(Overlay101State *overlayState, int offset);
static int SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(Overlay101State *overlayState, int offset, SlotsMinigame_ReelSymbol symbol);
static int SlotsMinigame_ReelTask_WouldReel0StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_ReelTask_WouldReel1StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_ReelTask_WouldReel2StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset);
static int SlotsMinigame_CountStoppedReels(Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_AreOtherReelsSpinning(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState);
static int SlotsMinigame_ReelTask_GetCandidateTargetOffsets(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int *offset0, int *offset1, int *offset2);
static void SlotsMinigame_AdvanceReelPosition(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, fx32 delta);
static fx32 SlotsMinigame_AdvanceReelToSymbolBoundary(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, fx32 maxDelta);
static u32 SlotsMinigame_RandMod100(Overlay101State *overlayState);
static int SlotsMinigame_UnderflowRandByWeight(u32 weight, u32 *randPointer);
static int SlotsMinigame_IsBallBonusChanceHit(Overlay101State *overlayState);
static int SlotsMinigame_SelectSymbolFlagsFromLCRNG(Overlay101State *overlayState);
static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState);
static void SlotsMinigame_SelectPointingRoundSymbolTier(Overlay101State *overlayState);
static void SlotsMinigame_SelectClefairyVariant(Overlay101State *overlayState);
static int SlotsMinigame_IsLowBallBonusChanceHit(Overlay101State *overlayState);
static void SlotsMinigame_SelectSymbolFlags(Overlay101State *overlayState);
static int SlotsMinigame_IsChance3_5_7Hit(Overlay101State *overlayState);
static int SlotsMinigame_PointingRound_BackupContinueCheck(Overlay101State *overlayState);
static int SlotsMinigame_PointingRound_InitialContinueCheck(Overlay101State *overlayState);
static void SlotsMinigame_ReduceChanceThreshold(Overlay101State *overlayState);
static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_SelectProbabilityOutcome(Overlay101State *overlayState);
static void Overlay101State_SetNextRandOf6(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_StartTask(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_DoneTask(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_StartPayoutCollection(Overlay101State *overlayState);
static int SlotsMinigame_PlayTask_IsPayoutCollected(Overlay101State *overlayState);
static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args);
static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs);
static void SlotsMinigame_InitAnimationManagerTask(Overlay101State *overlayState);
static void SlotsMinigame_DoneAnimationManagerTask(Overlay101State *overlayState);
static void SlotsMinigame_SetAnimationState(Overlay101State *overlayState, u32 animationState);
static int SlotsMinigame_IsAnimationDone(Overlay101State *overlayState);
static void SlotsMinigame_InitPointingRoundDisplays(Overlay101State *overlayState);
static void SlotsMinigame_FinishPointingRoundDisplays(Overlay101State *overlayState);
static void SlotsMinigame_LoadRawPaletteData(Overlay101State *overlayState);
static void ov101_021D4EA4(Overlay101State *param0);
static void SlotsMinigame_CopyPaletteBank(NNSG2dPaletteData *paletteData, int bank, u16 *outPalette);
static void SlotsMinigame_BlendColor555(u16 colorA, u16 colorB, u16 blend, u16 *outColor);
static void SlotsMinigame_BlendPalette(const u16 *paletteA, const u16 *paletteB, u16 blend, u16 *outPalette);
static void SlotsMinigame_LoadPalette(Overlay101State *overlayState, u32 paletteSlot, int vramOffset, u16 *palette);
static void SlotsMinigame_LoadPaylinePaletteNormal(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline);
static void SlotsMinigame_LoadPaylinePaletteHighlighted(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline);
static void SlotsMinigame_LoadPaylinePalettePointingRound(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline);
static void SlotsMinigame_LoadAllPaylinePalettesNormal(Overlay101State *overlayState);
static void SlotsMinigame_LoadAllPaylinePalettesHighlighted(Overlay101State *overlayState);
static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_PaylineIndex play_1_0_state, u32 payout);
static int SlotsMinigame_PaylinePaletteAnimation_IsDone(OverworldAnimManager *animationManager);
static void SlotsMinigame_StartPaylinePaletteKeyframeAnimation(Overlay101State *overlayState);
static void SlotsMinigame_StopPaylinePaletteKeyframeAnimation(Overlay101State *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFadeIn(Overlay101State *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFadeOut(Overlay101State *overlayState);
static void SlotsMinigame_StartReelWindowPaletteFlash(Overlay101State *overlayState, int flashPaletteIndex);
static int SlotsMinigame_GetButtonPressState(u32 buttonMask);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 symbolFlags);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckTopPayline(Overlay101State *overlayState);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckMiddlePayline(Overlay101State *overlayState);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckBottomPayline(Overlay101State *overlayState);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalDownPayline(Overlay101State *overlayState);
static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalUpPayline(Overlay101State *overlayState);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetWinningLines(Overlay101State *overlayState, u32 symbolFlags, u32 *winningPaylineMask);
static SlotsMinigame_ReelSymbol SlotsMinigame_GetMiddleLineWin(Overlay101State *overlayState, u32 symbolFlags, u32 *winningPaylineMask);
static SlotsMinigame_Ball SlotsMinigame_GetBallFromFlags(u32 symbolFlags);
static void SlotsMinigame_ClearInputSequence(Overlay101State *overlayState);
static void SlotsMinigame_AppendInputSequence(Overlay101State *overlayState, u32 button);
static int SlotsMinigame_IsInputSequenceCorrect(Overlay101State *overlayState);
static int SlotsMinigame_IsInputSequenceCorrectForRandom(Overlay101State *overlayState);
static void SlotsMinigame_SetReelWindowHighlighted(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex);
static void SlotsMinigame_SetReelWindowNormal(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex);
static u32 SlotsMinigame_GetPayout(Overlay101State *overlayState);
static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr);
static void SlotsMinigame_ReelWindowPaletteFadeInTask(SysTask *task, void *context);
static void SlotsMinigame_ReelWindowPaletteFadeOutTask(SysTask *task, void *context);
static void SlotsMinigame_ReelWindowPaletteFlashTask(SysTask *task, void *context);

static const SlotsMinigame_InputSequenceVariant sSlotsMinigame_InputSequenceVariants[SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT];
static const int sSlotsMinigame_ReelWindowTilemapCoords[3][2];
static int (*const sSlotsMinigame_PlayStateFuncs[64])(Overlay101State *);
static int (*const sSlotsMinigame_ReelTaskFuncs[5])(SlotsMinigame_ReelTask *, Overlay101State *);
static int (*const *const SlotsMinigame_PointerToPointerToAnimationFunction[13])(Overlay101_AnimationManager *);

void SlotsMinigame_Play_Start(Overlay101State *overlayState)
{
    LOG("%s: %u", __func__, overlayState);
    SlotsMinigame_RandomizeReelPositions(overlayState);
    SlotsMinigame_InitReelTasks(overlayState);
    SlotsMinigame_PlayTask_StartTask(overlayState);
    SlotsMinigame_InitAnimationManagerTask(overlayState);
    SlotsMinigame_LoadRawPaletteData(overlayState);
}

void SlotsMinigame_Play_End(Overlay101State *overlayState)
{
    LOG("%s: %u", __func__, overlayState);
    SlotsMinigame_DoneReelTasks(overlayState);
    SlotsMinigame_PlayTask_DoneTask(overlayState);
    SlotsMinigame_DoneAnimationManagerTask(overlayState);
    ov101_021D4EA4(overlayState);
}

static void SlotsMinigame_RandomizeReelPositions(Overlay101State *overlayState)
{
    LOG("%s: %u", __func__, overlayState);
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        overlayState->reelOffsets[v0] = v1;
        overlayState->reelPositions[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        overlayState->reelPositions[v0] %= (FX32_ONE * (21 * 32));
    }
}

int SlotsMinigame_Play_Update(Overlay101State *overlayState)
{
    int v0;

    do {
        v0 = sSlotsMinigame_PlayStateFuncs[overlayState->state](overlayState);
    } while (v0 == 1);

    if (v0 == 2) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_InitRound(Overlay101State *overlayState)
{
    LOG("%s/ReelState?: %u", __func__, overlayState);
    overlayState->currentPayout = 0;
    overlayState->unused_68 = 0;
    overlayState->reelSpeed = (FX32_ONE * 16);
    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_FAILURE;
    overlayState->isPointingRoundSpin = 0;
    overlayState->state = 1;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 3) {
        overlayState->state = 59;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 1;
    }

    RET_LOG1(1);
    return 1;
}

static int SlotsMinigame_PlayState_WaitForWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 3;
        overlayState->coinsSpent += 3;
        overlayState->state = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 3;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 3;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartSpin(Overlay101State *overlayState)
{
    SlotsMinigame_SelectSymbolFlagsFromLCRNG(overlayState);

    overlayState->spinCount++;
    overlayState->singleCoinSpinCount++;
    overlayState->fullReelTargetSearch = 0;

    if (overlayState->symbolSelectionFlags & (SLOTSMINIGAME_PAYLINE_REPLAY | SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS)) {
        overlayState->fullReelTargetSearch = 1;
    }

    overlayState->luckyStopActive = 0;

    if (overlayState->symbolSelectionFlags != 0) {
        if (SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(overlayState) == 0) {
            overlayState->animationManager.ball = SLOTSMINIGAME_BALL_PREMIER;
        } else {
            overlayState->animationManager.ball = SlotsMinigame_GetBallFromFlags(overlayState->symbolSelectionFlags);
            overlayState->ballBonusChanceRollCount++;
        }

        overlayState->luckyStopActive = 1;
        SlotsMinigame_SetAnimationState(overlayState, 1);
    }

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int SlotsMinigame_PlayState_WaitForLuckyStop(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 5;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_LuckyStopInput(Overlay101State *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;

        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 6;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForReels(Overlay101State *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == 1)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_ROUND_NORMAL;
    return 1;
}

static int SlotsMinigame_PlayState_NormalRound(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningPaylineMask);

    LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X lucky=%u fullReelTargetSearch=%u pointingRoundSpin=%u",
        overlayState->spinCount,
        overlayState->state,
        overlayState->symbolSelectionFlags,
        overlayState->luckyStopActive,
        overlayState->fullReelTargetSearch,
        overlayState->isPointingRoundSpin);
    LOG("SYMBOLDBG GRID spin=%u reel=0 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=1 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=2 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3));

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        if (overlayState->symbolSelectionFlags & (SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_CHERRY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS | SLOTSMINIGAME_PAYLINE_RUPEE_BONUS)) {
            overlayState->state = 16;
            return 1;
        }

        if (overlayState->symbolSelectionFlags != 0) {
            overlayState->state = 10;
            return 1;
        }

        overlayState->state = 8;
        return 1;
    }

    if (overlayState->symbolSelectionFlags & (SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_CHERRY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS | SLOTSMINIGAME_PAYLINE_RUPEE_BONUS)) {
        if (overlayState->symbolSelectionFlags & SLOTSMINIGAME_PAYLINE_REPLAY_BONUS) {
            overlayState->state = 21;
        } else {
            overlayState->state = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        overlayState->state = 14;
        return 1;
    }

    overlayState->state = 12;
    return 1;
}

static int SlotsMinigame_PlayState_NoWin(Overlay101State *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);

    overlayState->stateTimer = 0;
    overlayState->state = 9;

    return 1;
}

static int SlotsMinigame_PlayState_WaitForNoWin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_NoWinWithSymbolFlags(Overlay101State *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 2);
    overlayState->state = 11;

    return 0;
}

static int SlotsMinigame_PlayState_WaitForNoWinAnimation(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 1) {
        SlotsMinigame_SetAnimationState(overlayState, 0);
        overlayState->state = 0;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_Win(Overlay101State *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = 13;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForWinPayout(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SetAnimationState(overlayState, 2);
    } else if (overlayState->stateTimer > (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) && (SlotsMinigame_IsAnimationDone(overlayState) == 1)) {
            SlotsMinigame_SetAnimationState(overlayState, 0);
            overlayState->stateTimer = 0;
            overlayState->state = 0;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClefairyWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->stateTimer = 0;
    overlayState->state = 15;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForNormalRoundReplaySpin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 15)) {
        SlotsMinigame_SetAnimationState(overlayState, 2);
    } else if (overlayState->stateTimer > (FX32_ONE * 15)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) && (SlotsMinigame_IsAnimationDone(overlayState) == 1)) {
            SlotsMinigame_SetAnimationState(overlayState, 0);
            overlayState->stateTimer = 0;
            overlayState->state = 3;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_NoPaylineWinWithWinFlags(Overlay101State *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SelectPointingRoundSymbolTier(overlayState);
    SlotsMinigame_SelectClefairyVariant(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    overlayState->stateTimer = 0;
    overlayState->state = 17;

    return 0;
}

static int SlotsMinigame_PlayState_StartWinFlagsAnimation(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(overlayState, 3);
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
        overlayState->state = 18;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForWinFlagsAnimation(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 1) {
        overlayState->state = 23;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClefairyFlagWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_INIT;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SelectPointingRoundSymbolTier(overlayState);
    SlotsMinigame_SelectClefairyVariant(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClefairyFlagWin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 30)) {
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
        SlotsMinigame_SetAnimationState(overlayState, 3);
    } else if (overlayState->stateTimer >= (FX32_ONE * 30)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) && (SlotsMinigame_IsAnimationDone(overlayState) == 1)) {
            overlayState->stateTimer = 0;
            overlayState->state = 23;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_SymbolFlagWin(Overlay101State *overlayState)
{
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_WAIT_SKIP;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 11);
    SlotsMinigame_SelectPointingRoundSymbolTier(overlayState);
    SlotsMinigame_SelectClefairyVariant(overlayState);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForSymbolFlagWin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer == (FX32_ONE * 8)) {
        SlotsMinigame_SetAnimationState(overlayState, 3);
        SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_ATARI);
    } else if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        if ((SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) && (SlotsMinigame_IsAnimationDone(overlayState) == 1)) {
            overlayState->stateTimer = 0;
            overlayState->state = 24;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_EnterClappingRound(Overlay101State *overlayState)
{
    GF_ASSERT(overlayState->winningSymbolIndex < SLOTSMINIGAME_SYMBOL_COUNT); // <6
    overlayState->state = 25;
    return 1;
}

static int SlotsMinigame_PlayState_StartFreeClappingRound(Overlay101State *overlayState)
{
    GF_ASSERT(overlayState->winningSymbolIndex < SLOTSMINIGAME_SYMBOL_COUNT); // -6
    overlayState->state = 28;

    return 1;
}

static int SlotsMinigame_PlayState_InitClappingRound(Overlay101State *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->unused_68 = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_WAIT;
    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_FAILURE;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 3) {
        overlayState->state = 59;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 26;
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->state = 63;
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 3;
        overlayState->coinsSpent += 3;
        overlayState->state = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmClappingRoundWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 3;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 28;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartClappingRoundSpin(Overlay101State *overlayState)
{
    SlotsMinigame_SelectSymbolFlags(overlayState);

    overlayState->spinCount++;
    overlayState->clappingRoundSpinCount++;
    overlayState->fullReelTargetSearch = 0;

    if (overlayState->symbolSelectionFlags & (SLOTSMINIGAME_PAYLINE_REPLAY | SLOTSMINIGAME_PAYLINE_REPLAY_BONUS | SLOTSMINIGAME_PAYLINE_PIKACHU | SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS)) {
        overlayState->fullReelTargetSearch = 1;
    }

    overlayState->luckyStopActive = 0;

    if (overlayState->symbolSelectionFlags != 0) {
        overlayState->luckyStopActive = 1;
    }

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesHighlighted(overlayState);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);

    SlotsMinigame_SetAnimationState(overlayState, 9);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundLuckyStop(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 30;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundLuckyStopInput(Overlay101State *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;

        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrect(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 31;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundReels(Overlay101State *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == 1)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_ROUND_BONUS_CLAPPING;
    return 1;
}

static int SlotsMinigame_PlayState_BonusClappingRound(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetWinningLines(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningPaylineMask);

    LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X lucky=%u fullReelTargetSearch=%u pointingRoundSpin=%u",
        overlayState->spinCount,
        overlayState->state,
        overlayState->symbolSelectionFlags,
        overlayState->luckyStopActive,
        overlayState->fullReelTargetSearch,
        overlayState->isPointingRoundSpin);
    LOG("SYMBOLDBG GRID spin=%u reel=0 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=1 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=2 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3));

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        overlayState->state = 33;
        return 1;
    }

    if (overlayState->symbolSelectionFlags & (SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS | SLOTSMINIGAME_PAYLINE_RED7_BONUS)) {
        overlayState->state = 39;
        return 1;
    }

    if (v0 == 2) {
        overlayState->state = 37;
        return 1;
    }

    overlayState->state = 35;
    return 1;
}

static int SlotsMinigame_PlayState_ClappingRoundNoWin(Overlay101State *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_FAILURE;

    return 1;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundNoWin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = 25;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = 36;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundWinPayout(Overlay101State *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) {
        SlotsMinigame_SetAnimationState(overlayState, 7);
        overlayState->state = 25;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundClefairyWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = 0;
    overlayState->stateTimer = 0;
    overlayState->state = 38;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundReplaySpin(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer > (FX32_ONE * 15)) {
        if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) {
            SlotsMinigame_SetAnimationState(overlayState, 7);
            SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);

            overlayState->stateTimer = 0;
            overlayState->state = 28;

            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_PlayState_ClappingRoundBigWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = SlotsMinigame_GetPayout(overlayState);
    overlayState->totalPayout += overlayState->currentPayout;
    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_TRIPLE_SEVEN;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);
    SlotsMinigame_StartReelWindowPaletteFadeIn(overlayState);
    SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_00ATARI);

    overlayState->overworldAnimationManager = SlotsMinigame_Play_InitWinLineAnimationManager(overlayState);

    return 0;
}

static int SlotsMinigame_PlayState_WaitForClappingRoundBigWinPayout(Overlay101State *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 1) {
        OverworldAnimManager_Finish(overlayState->overworldAnimationManager);
        SlotsMinigame_SetAnimationState(overlayState, 7);
        overlayState->state = 41;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartPointingRound(Overlay101State *overlayState)
{
    SlotsMinigame_InitPointingRoundDisplays(overlayState);

    LOG("BONUSDBG START rounds=%u remaining=%u payoutCounter=%u payout=%u",
        overlayState->bestPointingRoundStreak,
        overlayState->remainingPointingRoundSpins,
        overlayState->pointingRoundStreak,
        overlayState->pointingRoundPayout);

    overlayState->pointingRoundStreak = 0;
    overlayState->pointingRoundPayout = 0;
    overlayState->isPointingRoundSpin = 1;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_CONTINUE;

    return 1;
}

static int SlotsMinigame_PlayState_InitPointingRound(Overlay101State *overlayState)
{
    overlayState->pointingRoundSpinCount++;
    overlayState->pointingRoundStreak++;

    if (overlayState->pointingRoundStreak > 999) {
        overlayState->pointingRoundStreak = 999;
    }

    SlotsMinigame_Play_InitPointingRoundPayoutNumber(overlayState, overlayState->pointingRoundStreak);

    overlayState->remainingPointingRoundSpins = 15 + 1;
    overlayState->isPointingRoundSpin = 1;
    overlayState->backupContinueCheck = 0;
    overlayState->pointingRoundWinCheck = 0;
    overlayState->continueCheckFailed = 0;

    if (SlotsMinigame_PointingRound_InitialContinueCheck(overlayState) == 0) {
        overlayState->continueCheckFailed = 1;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_IGNORED;
    return 1;
}

static int SlotsMinigame_PlayState_InitPointingRoundSpin(Overlay101State *overlayState)
{
    LOG("BONUSDBG INITSPIN remaining=%u payout=%u payoutCounter=%u",
        overlayState->remainingPointingRoundSpins,
        overlayState->pointingRoundPayout,
        overlayState->pointingRoundStreak);

    overlayState->remainingPointingRoundSpins--;
    GF_ASSERT((int)overlayState->remainingPointingRoundSpins >= 1);

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_StartPaylinePaletteKeyframeAnimation(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_WAIT;

    if (overlayState->coins == 0) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins < 1) {
        overlayState->state = 60;
        overlayState->nextState = 63;
    } else if (overlayState->coins >= 50000) {
        overlayState->state = 61;
        overlayState->nextState = 44;
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_X) != 0) {
        overlayState->coins -= 1;
        overlayState->pointingRoundPayout -= 1;
        overlayState->coinsSpent += 1;

        if ((int)overlayState->pointingRoundPayout < 0) {
            overlayState->pointingRoundPayout = 0;
        }

        overlayState->state = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
        SlotsMinigame_LoadPaylinePalettePointingRound(overlayState, SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE);

        return 0;
    }

    return 0;
}

static int SlotsMinigame_PlayState_ConfirmPointingRoundWager(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_START) != 0) {
        overlayState->coins += 1;
        overlayState->state = 63;
        return 0;
    }

    if (SlotsMinigame_GetButtonPressState(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        overlayState->state = 46;
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_StartPointingRoundSpin(Overlay101State *overlayState)
{
    overlayState->spinCount++;
    overlayState->pointingRoundSpinStatCount++;
    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_REPLAY;
    overlayState->luckyStopActive = 1;
    overlayState->fullReelTargetSearch = 1;

    SlotsMinigame_SetReelWindowNormal(overlayState, 0);
    SlotsMinigame_SetReelWindowNormal(overlayState, 1);
    SlotsMinigame_SetReelWindowNormal(overlayState, 2);
    SlotsMinigame_LoadPaylinePalettePointingRound(overlayState, SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE);

    SlotsMinigame_StartReelStop(overlayState, 0);
    SlotsMinigame_StartReelStop(overlayState, 1);
    SlotsMinigame_StartReelStop(overlayState, 2);
    SlotsMinigame_ClearInputSequence(overlayState);
    Overlay101State_SetNextRandOf6(overlayState);

    LOG("BONUSDBG STARTSPIN pointingRoundWinCheck=%u backupContinueCheck=%u inputVariant=%u flags=0x%X lucky=%u",
        overlayState->pointingRoundWinCheck,
        overlayState->backupContinueCheck,
        overlayState->desiredSequence,
        overlayState->symbolSelectionFlags,
        overlayState->luckyStopActive);

    overlayState->buttonStates[0] = 1;
    overlayState->buttonStates[1] = 1;
    overlayState->buttonStates[2] = 1;
    overlayState->stateTimer = 0;
    overlayState->state = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    if ((overlayState->backupContinueCheck == 0) && (overlayState->pointingRoundWinCheck == 0)) {
        if (SlotsMinigame_IsChance3_5_7Hit(overlayState) == 1) {
            overlayState->pointingRoundWinCheck = 1;
            overlayState->pointingRoundWinCheckCount++;
        }

        if (overlayState->pointingRoundWinCheck == 1) {
            SlotsMinigame_StartReelWindowPaletteFlash(overlayState, 1);
        }
    }

    if ((overlayState->backupContinueCheck == 0) && (overlayState->pointingRoundWinCheck == 0)) {
        if (SlotsMinigame_PointingRound_BackupContinueCheck(overlayState) == 1) {
            overlayState->backupContinueCheck = 1;
            overlayState->backupContinueCheckCount++;
        }

        if (overlayState->backupContinueCheck == 1) {
            SlotsMinigame_StartReelWindowPaletteFlash(overlayState, 0);
        }
    }

    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundLuckyStop(Overlay101State *overlayState)
{
    overlayState->stateTimer += FX32_ONE;

    if (overlayState->stateTimer >= (FX32_ONE * 8)) {
        overlayState->stateTimer = 0;
        overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING;
        SlotsMinigame_SetAnimationState(overlayState, 6);
        return 1;
    }

    return 0;
}

static int SlotsMinigame_PlayState_PointingRoundLuckyStopInput(Overlay101State *overlayState)
{
    u32 v0 = gSystem.pressedKeys;

    if ((overlayState->buttonStates[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        overlayState->buttonStates[0] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_Y);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=0 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0],
                overlayState->buttonStates[1],
                overlayState->buttonStates[2],
                overlayState->inputSequence[0],
                overlayState->inputSequence[1],
                overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags,
                overlayState->luckyStopActive);
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 0);
        SlotsMinigame_SetReelTaskState(overlayState, 0);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((overlayState->buttonStates[1] == 1) && (v0 & PAD_BUTTON_B)) {
        overlayState->buttonStates[1] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_B);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=1 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0],
                overlayState->buttonStates[1],
                overlayState->buttonStates[2],
                overlayState->inputSequence[0],
                overlayState->inputSequence[1],
                overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags,
                overlayState->luckyStopActive);
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 1);
        SlotsMinigame_SetReelTaskState(overlayState, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((overlayState->buttonStates[2] == 1) && (v0 & PAD_BUTTON_A)) {
        overlayState->buttonStates[2] = 2;
        SlotsMinigame_AppendInputSequence(overlayState, PAD_BUTTON_A);

        if (SlotsMinigame_IsInputSequenceCorrectForRandom(overlayState) == 0) {
            overlayState->fullReelTargetSearch = 0;
            overlayState->luckyStopActive = 0;
            LOG("BONUSDBG INPUT wrong reel=2 buttons=%u,%u,%u input=%u,%u,%u flags=0x%X lucky=%u",
                overlayState->buttonStates[0],
                overlayState->buttonStates[1],
                overlayState->buttonStates[2],
                overlayState->inputSequence[0],
                overlayState->inputSequence[1],
                overlayState->inputSequence[2],
                overlayState->symbolSelectionFlags,
                overlayState->luckyStopActive);
        }

        SlotsMinigame_SetReelWindowHighlighted(overlayState, 2);
        SlotsMinigame_SetReelTaskState(overlayState, 2);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    }

    if ((overlayState->buttonStates[0] == 2) && (overlayState->buttonStates[1] == 2) && (overlayState->buttonStates[2] == 2)) {
        overlayState->state = 49;
    }

    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundReels(Overlay101State *overlayState)
{
    if ((SlotsMinigame_IsReelTaskDone(overlayState, 0) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 1) == 1) || (SlotsMinigame_IsReelTaskDone(overlayState, 2) == 1)) {
        return 0;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    overlayState->state = SLOTSMINIGAME_PLAY_ROUND_BONUS_POINTING;
    return 1;
}

static int SlotsMinigame_PlayState_BonusPointingRound(Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetMiddleLineWin(overlayState, overlayState->symbolSelectionFlags, &overlayState->winningPaylineMask);

    LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X lucky=%u fullReelTargetSearch=%u pointingRoundSpin=%u",
        overlayState->spinCount,
        overlayState->state,
        overlayState->symbolSelectionFlags,
        overlayState->luckyStopActive,
        overlayState->fullReelTargetSearch,
        overlayState->isPointingRoundSpin);
    LOG("SYMBOLDBG GRID spin=%u reel=0 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=1 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3));
    LOG("SYMBOLDBG GRID spin=%u reel=2 top=%u mid=%u bot=%u",
        overlayState->spinCount,
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2),
        SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3));

    overlayState->winningSymbol = v0;

    if (v0 == 6) {
        if (overlayState->pointingRoundWinCheck == 1) {
            overlayState->pointingRoundWinCheck = 3;
        }

        overlayState->state = 51;
        return 1;
    }

    if (overlayState->pointingRoundWinCheck == 1) {
        overlayState->pointingRoundWinCheck = 2;
    }

    overlayState->state = 52;

    return 1;
}

static int SlotsMinigame_PlayState_PointingRoundNoWin(Overlay101State *overlayState)
{
    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 7);

    if ((int)overlayState->remainingPointingRoundSpins <= 1) {
        overlayState->state = 54;
    } else {
        overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_IGNORED;
    }

    return 0;
}

static int SlotsMinigame_PlayState_PointingRoundWin(Overlay101State *overlayState)
{
    overlayState->currentPayout = sSlotsMinigame_PointingRoundLinePayouts[overlayState->winningSymbol];
    overlayState->totalPayout += overlayState->currentPayout;

    SlotsMinigame_PlayTask_StartPayoutCollection(overlayState);
    SlotsMinigame_SetAnimationState(overlayState, 10);

    overlayState->stateTimer = 0;
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_PAYOUT;

    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundPayout(Overlay101State *overlayState)
{
    if (SlotsMinigame_PlayTask_IsPayoutCollected(overlayState) == 0) {
        return 0;
    }

    SlotsMinigame_SetAnimationState(overlayState, 7);

    if ((int)overlayState->remainingPointingRoundSpins <= 1) {
        overlayState->state = 54;
    } else {
        overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_IGNORED;
    }

    return 1;
}

static int SlotsMinigame_PlayState_EndPointingRoundSpins(Overlay101State *overlayState)
{
    overlayState->remainingPointingRoundSpins--;
    GF_ASSERT(overlayState->remainingPointingRoundSpins == 0);

    if ((overlayState->continueCheckFailed == 1) && (overlayState->backupContinueCheck == 0)) {
        SlotsMinigame_SetAnimationState(overlayState, 8);
        overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_END;
        return 0;
    }

    overlayState->state = 55;
    return 1;
}

static int SlotsMinigame_PlayState_ResolvePointingRoundContinueChance(Overlay101State *overlayState)
{
    SlotsMinigame_RandUnderflowedByWeight v0;

    LOG("BONUSDBG CHANCE continueChance=%u backupContinueCheck=%u pointingRoundWinCheck=%u continueCheckFailed=%u",
        overlayState->continueChance,
        overlayState->backupContinueCheck,
        overlayState->pointingRoundWinCheck,
        overlayState->continueCheckFailed);

    SlotsMinigame_ReduceChanceThreshold(overlayState);
    v0 = SlotsMinigame_SelectProbabilityOutcome(overlayState);

    if (overlayState->backupContinueCheck == 1) {
        v0 = SLOTSMINIGAME_NO_UNDERFLOW;
    }

    if (v0 == SLOTSMINIGAME_NO_UNDERFLOW) {
        SlotsMinigame_SetAnimationState(overlayState, 5);
        overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_PIKACHU_RALLY;
        return 0;
    }

    if (v0 == SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1) {
        SlotsMinigame_SetAnimationState(overlayState, 12);
        overlayState->state = 57;
        return 0;
    }

    Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_CONTINUE;
    return 0;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckFailure(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 0) {
        return 0;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_CONTINUE;
    return 1;
}

static int SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckSuccess(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 0) {
        return 0;
    }

    overlayState->state = SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_CONTINUE;
    return 1;
}

static int SlotsMinigame_PlayState_FinishPointingRound(Overlay101State *overlayState)
{
    if (SlotsMinigame_IsAnimationDone(overlayState) == 0) {
        return 0;
    }

    LOG("BONUSDBG FINISH rounds=%u payoutCounter=%u remaining=%u totalPayout=%u",
        overlayState->bestPointingRoundStreak,
        overlayState->pointingRoundStreak,
        overlayState->remainingPointingRoundSpins,
        overlayState->totalPayout);

    if (overlayState->pointingRoundStreak > overlayState->bestPointingRoundStreak) {
        overlayState->bestPointingRoundStreak = overlayState->pointingRoundStreak;
    }

    SlotsMinigame_SoundSequence_StartChange(overlayState, BGM_FIELD);
    SlotsMinigame_StartReelWindowPaletteFadeOut(overlayState);
    overlayState->state = 0;

    return 1;
}

static int SlotsMinigame_PlayState_ShowNeedThreeCoinsMessage(Overlay101State *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 0);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_ShowNoCoinsMessage(Overlay101State *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 2);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_ShowCoinLimitMessage(Overlay101State *overlayState)
{
    SlotsMinigame_DrawMessageBox(overlayState, 1);
    overlayState->state = 62;
    return 0;
}

static int SlotsMinigame_PlayState_WaitForMessageDismiss(Overlay101State *overlayState)
{
    if (SlotsMinigame_GetButtonPressState(PAD_BUTTON_A | PAD_BUTTON_B)) {
        SlotsMinigame_FreeMessageBox(overlayState);
        overlayState->state = overlayState->nextState;
    }

    return 0;
}

static int SlotsMinigame_Play_Exit(Overlay101State *overlayState)
{
    SlotsMinigame_StopPaylinePaletteKeyframeAnimation(overlayState);
    return 2;
}

static int (*const sSlotsMinigame_PlayStateFuncs[64])(Overlay101State *) = {
    SlotsMinigame_PlayState_InitRound,
    SlotsMinigame_PlayState_WaitForWager,
    SlotsMinigame_PlayState_ConfirmWager,
    SlotsMinigame_PlayState_StartSpin,
    SlotsMinigame_PlayState_WaitForLuckyStop,
    SlotsMinigame_PlayState_LuckyStopInput,
    SlotsMinigame_PlayState_WaitForReels,
    SlotsMinigame_PlayState_NormalRound,
    SlotsMinigame_PlayState_NoWin,
    SlotsMinigame_PlayState_WaitForNoWin,
    SlotsMinigame_PlayState_NoWinWithSymbolFlags,
    SlotsMinigame_PlayState_WaitForNoWinAnimation,
    SlotsMinigame_PlayState_Win,
    SlotsMinigame_PlayState_WaitForWinPayout,
    SlotsMinigame_PlayState_ClefairyWin,
    SlotsMinigame_PlayState_WaitForNormalRoundReplaySpin,
    SlotsMinigame_PlayState_NoPaylineWinWithWinFlags,
    SlotsMinigame_PlayState_StartWinFlagsAnimation,
    SlotsMinigame_PlayState_WaitForWinFlagsAnimation,
    SlotsMinigame_PlayState_ClefairyFlagWin,
    SlotsMinigame_PlayState_WaitForClefairyFlagWin,
    SlotsMinigame_PlayState_SymbolFlagWin,
    SlotsMinigame_PlayState_WaitForSymbolFlagWin,
    SlotsMinigame_PlayState_EnterClappingRound,
    SlotsMinigame_PlayState_StartFreeClappingRound,
    SlotsMinigame_PlayState_InitClappingRound,
    SlotsMinigame_PlayState_WaitForClappingRoundWager,
    SlotsMinigame_PlayState_ConfirmClappingRoundWager,
    SlotsMinigame_PlayState_StartClappingRoundSpin,
    SlotsMinigame_PlayState_WaitForClappingRoundLuckyStop,
    SlotsMinigame_PlayState_ClappingRoundLuckyStopInput,
    SlotsMinigame_PlayState_WaitForClappingRoundReels,
    SlotsMinigame_PlayState_BonusClappingRound,
    SlotsMinigame_PlayState_ClappingRoundNoWin,
    SlotsMinigame_PlayState_WaitForClappingRoundNoWin,
    SlotsMinigame_PlayState_ClappingRoundWin,
    SlotsMinigame_PlayState_WaitForClappingRoundWinPayout,
    SlotsMinigame_PlayState_ClappingRoundClefairyWin,
    SlotsMinigame_PlayState_WaitForClappingRoundReplaySpin,
    SlotsMinigame_PlayState_ClappingRoundBigWin,
    SlotsMinigame_PlayState_WaitForClappingRoundBigWinPayout,
    SlotsMinigame_PlayState_StartPointingRound,
    SlotsMinigame_PlayState_InitPointingRound,
    SlotsMinigame_PlayState_InitPointingRoundSpin,
    SlotsMinigame_PlayState_WaitForPointingRoundWager,
    SlotsMinigame_PlayState_ConfirmPointingRoundWager,
    SlotsMinigame_PlayState_StartPointingRoundSpin,
    SlotsMinigame_PlayState_WaitForPointingRoundLuckyStop,
    SlotsMinigame_PlayState_PointingRoundLuckyStopInput,
    SlotsMinigame_PlayState_WaitForPointingRoundReels,
    SlotsMinigame_PlayState_BonusPointingRound,
    SlotsMinigame_PlayState_PointingRoundNoWin,
    SlotsMinigame_PlayState_PointingRoundWin,
    SlotsMinigame_PlayState_WaitForPointingRoundPayout,
    SlotsMinigame_PlayState_EndPointingRoundSpins,
    SlotsMinigame_PlayState_ResolvePointingRoundContinueChance,
    SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckFailure,
    SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckSuccess,
    SlotsMinigame_PlayState_FinishPointingRound,
    SlotsMinigame_PlayState_ShowNeedThreeCoinsMessage,
    SlotsMinigame_PlayState_ShowNoCoinsMessage,
    SlotsMinigame_PlayState_ShowCoinLimitMessage,
    SlotsMinigame_PlayState_WaitForMessageDismiss,
    SlotsMinigame_Play_Exit
};

static void SlotsMinigame_InitReelTasks(Overlay101State *overlayState)
{
    u32 v0 = 0;
    SlotsMinigame_ReelTask *v1 = overlayState->reelTasks;

    do {
        v1->state = 0;
        v1->reelIndex = v0;
        v1->overlayState = overlayState;
        v1->task = SysTask_Start(SlotsMinigame_ReelTaskCallback, &overlayState->reelTasks[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_DoneReelTasks(Overlay101State *overlayState)
{
    u32 v0 = 0;

    do {
        SysTask_Done(overlayState->reelTasks[v0].task);
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_StartReelStop(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex)
{
    overlayState->reelTasks[reelIndex].state = 1;
    overlayState->reelTasks[reelIndex].done = 1;
}

static void SlotsMinigame_SetReelTaskState(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex)
{
    overlayState->reelTasks[reelIndex].state = 2;
}

static int SlotsMinigame_IsReelTaskDone(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex)
{
    return overlayState->reelTasks[reelIndex].done;
}

static void SlotsMinigame_ReelTaskCallback(SysTask *task, void *reelTask)
{
    SlotsMinigame_ReelTask *v0 = reelTask;
    Overlay101State *v1 = v0->overlayState;

    while (sSlotsMinigame_ReelTaskFuncs[v0->state](v0, v1) == 1) {
        (void)0;
    }
}

static int SlotsMinigame_ReelTask_Idle(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    return 0;
}

static int SlotsMinigame_ReelTask_Spin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    SlotsMinigame_AdvanceReelPosition(overlayState, reelTask->reelIndex, overlayState->reelSpeed);
    return 0;
}

static int SlotsMinigame_ReelTask_Stop(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    reelTask->state++;
    reelTask->targetOffset = 0;
    reelTask->remainingSteps = 0;

    if (overlayState->luckyStopActive == 1) {
        if (overlayState->isPointingRoundSpin == 0) {
            if (SlotsMinigame_ReelTask_SelectLuckyStopTarget(reelTask, overlayState) == 0) {
                SlotsMinigame_ReelTask_SelectNonWinningStop(reelTask, overlayState);
                overlayState->luckyStopActive = 0;
            }
        } else {
            if (SlotsMinigame_ReelTask_SelectPointingRoundLuckyStopTarget(reelTask, overlayState) == 0) {
                SlotsMinigame_ReelTask_SelectNonWinningPointingRoundStop(reelTask, overlayState);
                overlayState->luckyStopActive = 0;
            }
        }
    } else {
        if (overlayState->isPointingRoundSpin == 0) {
            SlotsMinigame_ReelTask_SelectNonWinningStop(reelTask, overlayState);
        } else {
            SlotsMinigame_ReelTask_SelectNonWinningPointingRoundStop(reelTask, overlayState);
        }
    }

    return 1;
}

static int SlotsMinigame_ReelTask_Bounce(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    fx32 v0, v1;
    int v2 = reelTask->reelIndex;
    int v3 = 0;

    v0 = overlayState->reelPositions[v2] % (FX32_ONE * 32);

    if (v0) {
        v3 = 1;
        v1 = overlayState->reelSpeed;

        if (v0 < v1) {
            v1 = v0;
        }

        v0 = SlotsMinigame_AdvanceReelToSymbolBoundary(overlayState, v2, v1);
    } else if (reelTask->remainingSteps) {
        v3 = 1;
        reelTask->remainingSteps--;
        SlotsMinigame_AdvanceReelPosition(overlayState, v2, overlayState->reelSpeed);
        v0 = overlayState->reelPositions[v2] % (FX32_ONE * 32);
    }

    if ((v0 == 0) && (reelTask->remainingSteps == 0)) {
        fx32 v4[5] = { (FX32_ONE * 4), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 16) };
        s32 v5 = reelTask->remainingSteps;

        if (v5 > 4) {
            v5 = 4;
        }

        reelTask->bounceOffset = v4[v5];
        reelTask->bounceFrame = 0;
        reelTask->state++;

        if (v3 == 0) {
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_Done(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    int v0 = reelTask->reelIndex;

    overlayState->reelYOffsets[v0] = reelTask->bounceOffset;
    reelTask->bounceOffset = -reelTask->bounceOffset;
    reelTask->bounceFrame++;

    if ((reelTask->bounceFrame & 0x1) == 0) {
        reelTask->bounceOffset >>= 2;
    }

    if (reelTask->bounceOffset == 0) {
        reelTask->state = 0;
        reelTask->done = 0;
        overlayState->reelYOffsets[v0] = 0;
    }

    return 0;
}

static int (*const sSlotsMinigame_ReelTaskFuncs[5])(SlotsMinigame_ReelTask *, Overlay101State *) = {
    SlotsMinigame_ReelTask_Idle,
    SlotsMinigame_ReelTask_Spin,
    SlotsMinigame_ReelTask_Stop,
    SlotsMinigame_ReelTask_Bounce,
    SlotsMinigame_ReelTask_Done,
};

static int SlotsMinigame_ReelTask_SelectLuckyStopTarget(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    if (overlayState->symbolSelectionFlags == 0) {
        return 0;
    }

    switch (reelTask->reelIndex) {
    case 0:
        return SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel0(reelTask, overlayState);
    case 1:
        return SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel1(reelTask, overlayState);
    case 2:
        return SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel2(reelTask, overlayState);
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int SlotsMinigame_ReelTask_SelectPointingRoundLuckyStopTarget(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    if (overlayState->symbolSelectionFlags == 0) {
        return 0;
    }

    {
        SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->symbolSelectionFlags);
        return SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(reelTask, overlayState, v0);
    }
}

static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == 1) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel0(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(reelTask, overlayState, v0);
}

static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel1(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == 1) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(reelTask, overlayState, v0);
}

static int SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    SlotsMinigame_ReelSymbol v0 = SlotsMinigame_GetSymbolFromFlags(overlayState->symbolSelectionFlags);

    if (v0 == 6) {
        return 0;
    }

    if (SlotsMinigame_ReelTask_AreOtherReelsSpinning(reelTask, overlayState) == 1) {
        return SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(reelTask, overlayState, v0);
    }

    return SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(reelTask, overlayState, v0);
}

static int SlotsMinigame_ReelTask_FindTargetSymbolForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol)
{
    int v0, v1, v2, v3, v4;
    int v5 = reelTask->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v5, v0) == symbol) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v1, symbol) == 1) {
                    reelTask->targetOffset = v0 + v1;
                    reelTask->remainingSteps = v1;
                    return 1;
                }
            }
        }
    }

    v2 = 4;

    if (overlayState->fullReelTargetSearch == 1) {
        v2 = 21;
    }

    v4 = (int)overlayState->reelOffsets[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v5, 1 - v0) == symbol) {
            for (v1 = 0; v1 < 3; v1++) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + v1, symbol) == 1) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + 2, symbol) == 1)) {
                            reelTask->targetOffset = 3;
                            reelTask->remainingSteps = v0 + 2;
                            return 1;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0 + 2, symbol) == 1)) {
                            reelTask->targetOffset = 3;
                            reelTask->remainingSteps = v0 + 2;
                            return 1;
                        }
                    }

                    reelTask->targetOffset = 1 + v1;
                    reelTask->remainingSteps = v0 + v1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = reelTask->reelIndex;

    if (SlotsMinigame_ReelTask_GetCandidateTargetOffsets(reelTask, overlayState, &v2, &v3, &v4) == 0) {
        return 0;
    }

    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, 0, symbol) == 1) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2) == symbol) {
            reelTask->targetOffset = v2;
            reelTask->remainingSteps = 0;
            return 1;
        }

        if ((v3 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3) == symbol)) {
            reelTask->targetOffset = v3;
            reelTask->remainingSteps = 0;
            return 1;
        }

        if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4) == symbol)) {
            reelTask->targetOffset = v4;
            reelTask->remainingSteps = 0;
            return 1;
        }
    }

    v5 = 4;

    if (overlayState->fullReelTargetSearch == 1) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                        reelTask->targetOffset = v2;
                        reelTask->remainingSteps = v0;
                        return 1;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                        reelTask->targetOffset = v3;
                        reelTask->remainingSteps = v0;
                        return 1;
                    }
                }
            } else {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                        reelTask->targetOffset = v3;
                        reelTask->remainingSteps = v0;
                        return 1;
                    }
                }

                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                    if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                        reelTask->targetOffset = v2;
                        reelTask->remainingSteps = v0;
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
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        } else if (v7 == 1) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        } else {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v4 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v2 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v2;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v6, v3 - v0) == symbol) {
                if (SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(overlayState, v0, symbol) == 1) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol)
{
    int v0, v1, v2;
    int v3 = reelTask->reelIndex;

    for (v0 = 1; v0 <= 3; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, v0) == symbol) {
            reelTask->targetOffset = v0;
            reelTask->remainingSteps = 0;
            return 1;
        }
    }

    v2 = 4;

    if (overlayState->fullReelTargetSearch == 1) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, 1 - v0) == symbol) {
            v1 = v0 % 4;

            if (v1 == 1) {
                reelTask->targetOffset = 3;
                reelTask->remainingSteps = v0 + 2;
                return 1;
            }

            if ((v1 == 2) || (v1 == 3)) {
                reelTask->targetOffset = 2;
                reelTask->remainingSteps = v0 + 1;
                return 1;
            }

            reelTask->targetOffset = 1;
            reelTask->remainingSteps = v0;
            return 1;
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = reelTask->reelIndex;

    if (SlotsMinigame_ReelTask_GetCandidateTargetOffsets(reelTask, overlayState, &v3, &v4, &v5) == 0) {
        return 0;
    }

    if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3) == symbol) {
        reelTask->targetOffset = v3;
        reelTask->remainingSteps = 0;
        return 1;
    }

    if ((v4 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4) == symbol)) {
        reelTask->targetOffset = v4;
        reelTask->remainingSteps = 0;
        return 1;
    }

    if ((v5 != 0) && (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5) == symbol)) {
        reelTask->targetOffset = v5;
        reelTask->remainingSteps = 0;
        return 1;
    }

    v6 = 4;

    if (overlayState->fullReelTargetSearch == 1) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        return 0;
    }

    v2 = (int)overlayState->reelOffsets[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                    reelTask->targetOffset = v4;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                    reelTask->targetOffset = v3;
                    reelTask->remainingSteps = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v5 - v0) == symbol) {
                reelTask->targetOffset = v5;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v3 - v0) == symbol) {
                reelTask->targetOffset = v3;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v7, v4 - v0) == symbol) {
                reelTask->targetOffset = v4;
                reelTask->remainingSteps = v0;
                return 1;
            }
        }
    }

    return 0;
}

static int SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, SlotsMinigame_ReelSymbol symbol)
{
    int v0, v1, v2;
    int v3 = reelTask->reelIndex;

    v2 = 4;

    if (overlayState->fullReelTargetSearch == 1) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (SlotsMinigame_GetVisibleReelSymbol(overlayState, v3, 2 - v0) == symbol) {
            reelTask->targetOffset = 2;
            reelTask->remainingSteps = v0;
            return 1;
        }
    }

    return 0;
}

static void SlotsMinigame_ReelTask_SelectNonWinningStop(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    int v0, v1;

    v1 = SlotsMinigame_CountStoppedReels(overlayState);

    if ((reelTask->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((reelTask->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (reelTask->reelIndex) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel0StopWin(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel1StopWin(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel2StopWin(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        break;
    }

    GF_ASSERT(FALSE);
}

static void SlotsMinigame_ReelTask_SelectNonWinningPointingRoundStop(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    int v0, v1;

    v1 = SlotsMinigame_CountStoppedReels(overlayState);

    if ((reelTask->reelIndex != 0) && (v1 < 2)) {
        return;
    }

    if ((reelTask->reelIndex == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v0) != 3) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (reelTask->reelIndex) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(reelTask, overlayState, v0) == 0) {
                reelTask->remainingSteps = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    GF_ASSERT(FALSE);
}

static int SlotsMinigame_CountStoppedReels(Overlay101State *overlayState)
{
    int v0 = 0, v1 = 0;

    do {
        if (overlayState->buttonStates[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

static int SlotsMinigame_ReelTask_AreOtherReelsSpinning(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState)
{
    switch (reelTask->reelIndex) {
    case 0:
        if ((overlayState->buttonStates[1] != 1) || (overlayState->buttonStates[2] != 1)) {
            return 0;
        }

        break;
    case 1:
        if ((overlayState->buttonStates[0] != 1) || (overlayState->buttonStates[2] != 1)) {
            return 0;
        }

        break;
    case 2:
        if ((overlayState->buttonStates[0] != 1) || (overlayState->buttonStates[1] != 1)) {
            return 0;
        }

        break;
    }

    return 1;
}

static int SlotsMinigame_ReelTask_GetCandidateTargetOffsets(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int *offset0, int *offset1, int *offset2)
{
    SlotsMinigame_ButtonState v0 = overlayState->buttonStates[0];
    SlotsMinigame_ButtonState v1 = overlayState->buttonStates[1];
    SlotsMinigame_ButtonState v2 = overlayState->buttonStates[2];
    SlotsMinigame_ReelTask *v3 = &overlayState->reelTasks[0];
    SlotsMinigame_ReelTask *v4 = &overlayState->reelTasks[1];
    SlotsMinigame_ReelTask *v5 = &overlayState->reelTasks[2];
    int v6 = v3->targetOffset;
    int v7 = v4->targetOffset;
    int v8 = v5->targetOffset;

    *offset0 = 0;
    *offset1 = 0;
    *offset2 = 0;

    switch (reelTask->reelIndex) {
    case 0:
        if ((v1 != 1) && (v2 != 1)) {
            if (v7 == v8) {
                *offset0 = v7;
                return 1;
            }

            if (v8 == 1) {
                *offset0 = 3;
                return 1;
            }

            *offset0 = 1;
            return 1;
        }

        if (v1 != 1) {
            if (v7 == 2) {
                *offset0 = 1;
                *offset1 = 2;
                *offset2 = 3;
                return 1;
            }

            *offset0 = v7;
            return 1;
        }

        if (v8 == 2) {
            *offset0 = v8;
            return 1;
        }

        *offset0 = 1;
        *offset1 = 3;
        return 1;
    case 1:
        if ((v0 != 1) && (v2 != 1)) {
            if (v6 == v8) {
                *offset0 = v6;
                return 1;
            }

            *offset0 = 2;
            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *offset0 = 2;
                return 1;
            }

            if (v6 == 1) {
                *offset0 = 1;
                *offset1 = 2;
                return 1;
            }

            *offset0 = 2;
            *offset1 = 3;
            return 1;
        }

        if (v8 == 2) {
            *offset0 = 2;
            return 1;
        }

        if (v8 == 1) {
            *offset0 = 1;
            *offset1 = 2;
            return 1;
        }

        *offset0 = 2;
        *offset1 = 3;
        return 1;
    case 2:
        if ((v0 != 1) && (v1 != 1)) {
            if (v6 == v7) {
                *offset0 = v6;
                return 1;
            }

            if (v6 == 1) {
                *offset0 = 3;
            } else {
                *offset0 = 1;
            }

            return 1;
        }

        if (v0 != 1) {
            if (v6 == 2) {
                *offset0 = 2;
                return 1;
            }

            *offset0 = 1;
            *offset1 = 3;
            return 1;
        }

        if (v7 == 2) {
            *offset0 = 1;
            *offset1 = 2;
            *offset2 = 3;
            return 1;
        }

        *offset0 = v7;
        return 1;
    }

    GF_ASSERT(FALSE);
    return 0;
}

static int SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(Overlay101State *overlayState, int offset)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - offset);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - offset);

    if (v0 == 3) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - offset);

    if (v0 == 3) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid(Overlay101State *overlayState, int offset, SlotsMinigame_ReelSymbol symbol)
{
    if (symbol == 3) {
        return 1;
    }

    if (SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window(overlayState, offset) == 0) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel0StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[1].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel1StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel2StopWin(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[1].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - targetOffset);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v3);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[2].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - targetOffset);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine(SlotsMinigame_ReelTask *reelTask, Overlay101State *overlayState, int targetOffset)
{
    u32 v0, v1, v2;
    int v3 = overlayState->reelTasks[0].remainingSteps;
    int v4 = overlayState->reelTasks[1].remainingSteps;

    v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2 - v3);
    v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2 - v4);
    v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2 - targetOffset);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_AdvanceReelPosition(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, fx32 delta)
{
    overlayState->reelPositions[reelIndex] += delta;
    overlayState->reelPositions[reelIndex] %= (FX32_ONE * (21 * 32));
    overlayState->reelOffsets[reelIndex] = 21 - (((overlayState->reelPositions[reelIndex]) / FX32_ONE) / 32);
}

static fx32 SlotsMinigame_AdvanceReelToSymbolBoundary(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex, fx32 maxDelta)
{
    fx32 v0;

    v0 = overlayState->reelPositions[reelIndex] % (FX32_ONE * 32);

    if (v0) {
        if (v0 < maxDelta) {
            maxDelta = v0;
        }

        SlotsMinigame_AdvanceReelPosition(overlayState, reelIndex, maxDelta);
        v0 = overlayState->reelPositions[reelIndex] % (FX32_ONE * 32);
    }

    return v0;
}

static u32 SlotsMinigame_RandMod100(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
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

static int SlotsMinigame_IsBallBonusChanceHit(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_BallBonusChance[overlayState->slotMachineVariant];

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
    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_FAILURE;

    if (SlotsMinigame_IsBallBonusChanceHit(overlayState) == 1) {
        u32 rand_u32 = SlotsMinigame_RandMod100(overlayState); // Decreased by the weights in sSlotsMinigame_SymbolFlagPairs
        const SlotsMinigame_SymbolFlagWeights *v1 = &sSlotsMinigame_SymbolFlagPairs[overlayState->slotMachineVariant];

        overlayState->symbolFlagRollCount++;

        if (SlotsMinigame_UnderflowRandByWeight(v1->cherryWeights.highBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_CHERRY_BONUS; // Set bit 3
            overlayState->symbolFlagBit3Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->cherryWeights.lowBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_CHERRY; // Set bit 2
            overlayState->symbolFlagBit2Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->rupeeWeights.highBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_RUPEE_BONUS; // Set bit 7
            overlayState->symbolFlagBit7Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->rupeeWeights.lowBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_RUPEE; // Set bit 6
            overlayState->symbolFlagBit6Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->pikachuWeights.highBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS; // Set bit 5
            overlayState->symbolFlagBit5Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->pikachuWeights.lowBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU; // Set bit 4
            overlayState->symbolFlagBit4Count++;
            return 1;
        }

        if (SlotsMinigame_UnderflowRandByWeight(v1->replayWeights.highBitWeight, &rand_u32)) {
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_REPLAY_BONUS; // Set bit 1
            overlayState->symbolFlagBit1Count++;
            return 1;
        }

        overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_REPLAY; // Set bit 0
        overlayState->symbolFlagBit0Count++;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_VariantChance[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_SelectPointingRoundSymbolTier(Overlay101State *overlayState)
{
    int v0;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigame_SymbolStopReelComboChance *v2 = sSlotsMinigame_SymbolCombinationWeights[overlayState->slotMachineVariant];

    for (v0 = 0; v0 < SLOTSMINIGAME_SYMBOL_COUNT; v0++) { // [0,6)
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].probability5To50, &v1) == 1) { // if any of the probability5To50 cause an underflow
            overlayState->winningSymbolIndex = v2[v0].symbol;
            overlayState->pointingRoundSymbolTier = v2[v0].pointingRoundSymbolTier;
            overlayState->continueChance = sSlotsMinigame_CombinationChance[overlayState->winningSymbolIndex];

            switch (overlayState->pointingRoundSymbolTier) {
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00:
                overlayState->pointingRoundSymbolTierCount0++;
                break;
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01:
                overlayState->pointingRoundSymbolTierCount1++;
                break;
            case SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02:
                overlayState->pointingRoundSymbolTierCount2++;
                break;
            }

            return;
        }
    } // Crashes if none of the probabilities underflow?

    v0--; // Set it back to 5

    overlayState->winningSymbolIndex = v2[v0].symbol;
    overlayState->pointingRoundSymbolTier = v2[v0].pointingRoundSymbolTier;
    overlayState->continueChance = sSlotsMinigame_CombinationChance[overlayState->winningSymbolIndex];

    GF_ASSERT(FALSE); // Error condition?
}

static void SlotsMinigame_SelectClefairyVariant(Overlay101State *overlayState)
{
    u32 v0 = 0, v1 = SlotsMinigame_RandMod100(overlayState);
    const SlotsMinigame_ClefairyVariantWeight *v2 = sSlotsMinigame_ClefairyVariantWeights[overlayState->slotMachineVariant][overlayState->pointingRoundSymbolTier];

    do {
        if (SlotsMinigame_UnderflowRandByWeight(v2[v0].weight, &v1) == 1) {
            overlayState->animationManager.clefairyVariant = v2[v0].clefairyVariant; // v0=0

            switch (overlayState->animationManager.clefairyVariant) {
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR:
                overlayState->animationVariantCount0++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO:
                overlayState->animationVariantCount1++;
                break;
            case SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY:
                overlayState->animationVariantCount2++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT);

    overlayState->animationManager.clefairyVariant = SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO;
    GF_ASSERT(FALSE);
}

static int SlotsMinigame_IsLowBallBonusChanceHit(Overlay101State *overlayState)
{
    u32 v0 = sSlotsMinigame_BallBonusChances[overlayState->slotMachineVariant];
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

    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_FAILURE; // 0s bitflag

    if (SlotsMinigame_IsLowBallBonusChanceHit(overlayState) == 0) { // LCRNG !< 25|30|35
        overlayState->lowThresholdMissCount++;

        switch (overlayState->winningSymbolIndex) {
        case SLOTSMINIGAME_SYMBOL_RED7:
        case SLOTSMINIGAME_SYMBOL_GALACTIC:
        case SLOTSMINIGAME_SYMBOL_REPLAY:
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_RED7_BONUS; // If variant < 3, set bit 9
            overlayState->symbolFlagBit9Count++;
            return;
        case SLOTSMINIGAME_SYMBOL_CHERRY:
        case SLOTSMINIGAME_SYMBOL_PIKACHU:
        case SLOTSMINIGAME_SYMBOL_RUPEE:
            overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS; // Else, set bit 8
            overlayState->symbolFlagBit8Count++;
            return;
        }

        GF_ASSERT(FALSE);
        overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_RED7_BONUS;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[0], &v2) == 1) {
        overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_CHERRY; // Set bit 2 if subtracting by 5 causes an underflow.
        overlayState->symbolFlagBit2Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == 1) {
        overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_RUPEE; // Set bit 6 if subtracting by 15 causes an underflow.
        overlayState->symbolFlagBit6Count++;
        return;
    }

    if (SlotsMinigame_UnderflowRandByWeight(v1[1], &v2) == 1) {
        overlayState->symbolSelectionFlags |= SLOTSMINIGAME_PAYLINE_PIKACHU; // Set bit 4 if subtracting by 15 causes an underflow.

        overlayState->symbolFlagBit4Count++;
        return;
    }

    overlayState->symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_REPLAY; // Set bit 0 if subtracting 35 still hasn't caused an underflow.
    overlayState->symbolFlagBit0Count++;
}

static int SlotsMinigame_PointingRound_BackupContinueCheck(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_RandMod100(overlayState);
    u32 v1 = sSlotsMinigame_PointingRound_BackupContinueChance[overlayState->slotMachineVariant];

    if (v0 < v1) {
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

static int SlotsMinigame_PointingRound_InitialContinueCheck(Overlay101State *overlayState)
{
    u32 v0 = overlayState->continueChance;
    u32 v1 = SlotsMinigame_RandMod100(overlayState);

    if (v1 < v0) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_ReduceChanceThreshold(Overlay101State *overlayState)
{
    u32 prob_50_70_90 = overlayState->continueChance;
    u32 rand = SlotsMinigame_RandMod100(overlayState);
    const u32 *weight_pair = sSlotsMinigame_ChanceReductionWeights[overlayState->slotMachineVariant];

    if (overlayState->pointingRoundWinCheck == 2) {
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

    overlayState->continueChance = prob_50_70_90;
}

static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_SelectProbabilityOutcome(Overlay101State *overlayState)
{
    int prob_enum_index;
    u32 current_prob = overlayState->continueChance;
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
    overlayState->desiredSequence = LCRNG_Next() % SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT;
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

static void SlotsMinigame_PlayTask_DoneTask(Overlay101State *overlayState)
{
    SysTask_Done(overlayState->playTaskArgs.task);
}

static void SlotsMinigame_PlayTask_StartPayoutCollection(Overlay101State *overlayState)
{
    overlayState->playTaskArgs.payoutCollected = 0;
    overlayState->playTaskArgs.payoutFrameCounter = 0;
    overlayState->playTaskArgs.state = 1;
}

static int SlotsMinigame_PlayTask_IsPayoutCollected(Overlay101State *overlayState)
{
    return overlayState->playTaskArgs.payoutCollected;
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
        if (((v1->overworldAnimationManager1 != NULL) && (SlotsMinigame_PaylinePaletteAnimation_IsDone(v1->overworldAnimationManager1) != 1)) || ((v1->overworldAnimationManager2 != NULL) && (SlotsMinigame_PaylinePaletteAnimation_IsDone(v1->overworldAnimationManager2) != 1))) {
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

            if (v2->isPointingRoundSpin == 1) {
                v2->pointingRoundPayout += v2->currentPayout;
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

            if (v2->isPointingRoundSpin == 1) {
                v2->pointingRoundPayout++;
            }
        }
    }
}

static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs)
{
    int v0;
    Overlay101State *v1 = taskArgs->overlayState;
    u32 v2 = v1->winningPaylineMask;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT; v0++, v2 >>= 1) {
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

static void SlotsMinigame_InitAnimationManagerTask(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    Overlay101_AnimationManager *v0 = &overlayState->animationManager;

    v0->animationState = 0;
    v0->step = 0;
    v0->overlayState = overlayState;
    v0->task = SysTask_Start(SlotsMinigame_SystemTask_IterateAnimationFunctions, v0, 132);
    RET_LOG0();
}

static void SlotsMinigame_DoneAnimationManagerTask(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    Overlay101_AnimationManager *v0 = &overlayState->animationManager;
    SysTask_Done(v0->task);
    RET_LOG0();
}

static void SlotsMinigame_SetAnimationState(Overlay101State *overlayState, u32 animationState)
{
    REC_LOG2(overlayState, animationState);
    Overlay101_AnimationManager *v0 = &overlayState->animationManager;

    v0->animationState = animationState;
    v0->step = 0;
    v0->done = 0;
    v0->frameCounter = 0;
    RET_LOG0();
}

static int SlotsMinigame_IsAnimationDone(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    Overlay101_AnimationManager *v0 = &overlayState->animationManager;
    RET_LOG1(v0->done);
    return v0->done;
}

static void SlotsMinigame_InitPointingRoundDisplays(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    overlayState->animationManager.hideDisplays = 0;
    overlayState->animationManager.leftIndicatorManager = SlotsMinigame_Play_InitLeftIndicatorManager(overlayState);
    overlayState->animationManager.rightIndicatorManager = SlotsMinigame_Play_InitRightIndicatorManager(overlayState);
    overlayState->animationManager.remainingSpinsCounter = SlotsMinigame_Play_InitRemainingSpinsCounter(overlayState);
    overlayState->animationManager.pointingRoundPayoutCounter = SlotsMinigame_Play_InitPointingRoundPayoutCounter(overlayState);
    RET_LOG0();
}

static void SlotsMinigame_FinishPointingRoundDisplays(Overlay101State *overlayState)
{
    REC_LOG1(overlayState);
    overlayState->animationManager.hideDisplays = 1;

    OverworldAnimManager_Finish(overlayState->animationManager.leftIndicatorManager);
    OverworldAnimManager_Finish(overlayState->animationManager.rightIndicatorManager);
    OverworldAnimManager_Finish(overlayState->animationManager.remainingSpinsCounter);
    OverworldAnimManager_Finish(overlayState->animationManager.pointingRoundPayoutCounter);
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

static int SlotsMinigame_Animation_StartSpin_InitBallBonusChance(Overlay101_AnimationManager *animationManager)
{
    REC_LOG1(animationManager);
    animationManager->ballBonusChanceManager = SlotsMinigame_Play_InitBallBonusChanceManager(animationManager->overlayState, animationManager->ball);
    animationManager->step++;

    RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_Animation_StartSpin_SetPopupState1(Overlay101_AnimationManager *animationManager)
{
    REC_LOG1(animationManager);
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 0) {
        return 0;
    }

    SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_RISE);
    animationManager->step++;

    RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_Animation_StartSpin_SetPopupState5(Overlay101_AnimationManager *animationManager)
{
    REC_LOG1(animationManager);
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 0) {
        return 0;
    }

    SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SHAKE);
    animationManager->done = 1;
    animationManager->step++;

    RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_ReturnZero(Overlay101_AnimationManager *animationManager)
{
    return 0;
}

static int (*const sSlotsMinigame_Animation_IdleSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_ReturnZero,
};

static int (*const sSlotsMinigame_Animation_StartSpinSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_StartSpin_InitBallBonusChance,
    SlotsMinigame_Animation_StartSpin_SetPopupState1,
    SlotsMinigame_Animation_StartSpin_SetPopupState5,
    SlotsMinigame_ReturnZero,
};

static int Overlay101_AnimationManager_SetPopupState4(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_DESCEND);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_FinishAnimationManagerOnPopupDone(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        OverworldAnimManager_Finish(animationManager->ballBonusChanceManager);
        animationManager->done = 1;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_HideWinPopupSteps[])(Overlay101_AnimationManager *work) = {
    Overlay101_AnimationManager_SetPopupState4,
    SlotsMinigame_FinishAnimationManagerOnPopupDone,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_Win_SetPopupState2(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_IDLE);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_Win_InitPokeBallEffectAndClefairy(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
        animationManager->clefairyManager = SlotsMinigame_Play_InitClefairyManager(animationManager->overlayState, animationManager->clefairyVariant);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_Win_SetClefairyState1(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT);
        SlotsMinigame_Play_SetBallBonusChanceVisible(animationManager->ballBonusChanceManager, 1);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_Win_Finish(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        animationManager->done = 1;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_WinSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_Win_SetPopupState2,
    SlotsMinigame_Animation_Win_InitPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_Win_SetClefairyState1,
    SlotsMinigame_Animation_Win_Finish,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_WinNoPopup_InitPokeBallEffect(Overlay101_AnimationManager *animationManager)
{
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_WinNoPopup_FinishPokeBallEffectAndClefairy(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        SlotsMinigame_Play_SetBallBonusChanceVisible(animationManager->ballBonusChanceManager, 0);
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_BOUNCE);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_WinNoPopup_SetPopupState4(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_DESCEND);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_WinNoPopup_FinishPopup(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        OverworldAnimManager_Finish(animationManager->ballBonusChanceManager);
        animationManager->done = 1;
        animationManager->step++;
    }

    return 0;
}

static int (*const Unk_ov101_021D86EC[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_WinNoPopup_InitPokeBallEffect,
    SlotsMinigame_Animation_WinNoPopup_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_WinNoPopup_SetPopupState4,
    SlotsMinigame_Animation_WinNoPopup_FinishPopup,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_PointingRoundContinueCheckFailed_InitPikachuRally(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
    animationManager->pikachuRallyManager = SlotsMinigame_Play_InitPikachuRallyManager(animationManager->overlayState);
    animationManager->frameCounter = 0;
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckFailed_WaitForCry(Overlay101_AnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 48) {
        animationManager->frameCounter = 0;
        animationManager->step++;
        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING);
    }

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckFailed_FinishPikachuRally(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsPikachuRallyDone(animationManager->pikachuRallyManager) == 1) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
        OverworldAnimManager_Finish(animationManager->pikachuRallyManager);
        animationManager->step++;
        animationManager->frameCounter = 0;
        animationManager->done = 1;
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_PointingRoundContinueCheckFailedSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_PointingRoundContinueCheckFailed_InitPikachuRally,
    SlotsMinigame_Animation_PointingRoundContinueCheckFailed_WaitForCry,
    SlotsMinigame_Animation_PointingRoundContinueCheckFailed_FinishPikachuRally,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_PointingRoundInputSequence_Init(Overlay101_AnimationManager *animationManager)
{
    const SlotsMinigame_InputSequenceVariant *v0 = &sSlotsMinigame_InputSequenceVariants[animationManager->overlayState->desiredSequence];

    animationManager->step++;
    animationManager->inputIndex = 0;

    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, v0->clefairyAnimations[animationManager->inputIndex]);

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundInputSequence_Update(Overlay101_AnimationManager *animationManager)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (animationManager->overlayState->buttonStates[v0] != 1) {
            v1++;
        }
    }

    if ((animationManager->inputIndex < 2) && (animationManager->inputIndex != v1)) {
        const SlotsMinigame_InputSequenceVariant *v2 = &sSlotsMinigame_InputSequenceVariants[animationManager->overlayState->desiredSequence];

        animationManager->inputIndex = v1;
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, v2->clefairyAnimations[animationManager->inputIndex]);
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_PointingRoundInputSequenceSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_PointingRoundInputSequence_Init,
    SlotsMinigame_Animation_PointingRoundInputSequence_Update,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_IdleClefairy_SetClefairyState3(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING);
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigame_Animation_IdleClefairySteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_IdleClefairy_SetClefairyState3,
    SlotsMinigame_ReturnZero
};

static int SlotsMinigame_Animation_FinishPointingRound_FinishDisplays(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_FinishPointingRoundDisplays(animationManager->overlayState);
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_FinishPokeBallEffectAndClefairy(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        SlotsMinigame_Play_SetBallBonusChanceVisible(animationManager->ballBonusChanceManager, 0);
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_BOUNCE);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_InitTextAndDisplays(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        SlotsMinigame_Play_InitWinTextEffect(animationManager->overlayState);
        SlotsMinigame_Play_InitPointingRoundTextEffect(animationManager->overlayState);
        SlotsMinigame_Play_InitNumberDisplay(animationManager->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_00);
        SlotsMinigame_Play_InitNumberDisplay(animationManager->overlayState, SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_01);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_WaitForPopup(Overlay101_AnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 45) {
        animationManager->frameCounter = 0;
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_DESCEND);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_FinishPointingRound_FinishPopup(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        OverworldAnimManager_Finish(animationManager->ballBonusChanceManager);
        animationManager->done = 1;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_FinishPointingRoundSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_FinishPointingRound_FinishDisplays,
    SlotsMinigame_Animation_FinishPointingRound_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_FinishPointingRound_InitTextAndDisplays,
    SlotsMinigame_Animation_FinishPointingRound_WaitForPopup,
    SlotsMinigame_Animation_FinishPointingRound_FinishPopup,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_ClappingRoundSpinStart_SetClefairyState4(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING);
    animationManager->done = 1;
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigame_Animation_ClappingRoundSpinStartSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_ClappingRoundSpinStart_SetClefairyState4,
    SlotsMinigame_ReturnZero
};

static int SlotsMinigame_Animation_ClappingRoundWin_SetClefairyState8(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_CELEBRATING);
    animationManager->done = 1;
    animationManager->step++;
    return 0;
}

static int (*const sSlotsMinigame_Animation_ClappingRoundWinSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_ClappingRoundWin_SetClefairyState8,
    SlotsMinigame_ReturnZero,
};

static int SlotsMinigame_Animation_BallBonusChance_SetPopupState6(Overlay101_AnimationManager *animationManager)
{
    SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SETTLE);
    animationManager->step++;
    animationManager->done = 1;
    return 0;
}

static int (*const sSlotsMinigame_Animation_BallBonusChanceSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_BallBonusChance_SetPopupState6,
    SlotsMinigame_ReturnZero
};

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_InitPokeBallEffectAndClefairy(Overlay101_AnimationManager *animationManager)
{
    animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
    SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT);
    animationManager->hideDisplays = 1;
    animationManager->step++;
    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_FinishPokeBallEffectAndClefairy(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        OverworldAnimManager_Finish(animationManager->clefairyManager);
        SlotsMinigame_Play_SetBallBonusChanceVisible(animationManager->ballBonusChanceManager, 0);
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_BOUNCE);
        animationManager->frameCounter = 0;
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_WaitForPopup(Overlay101_AnimationManager *animationManager)
{
    animationManager->frameCounter++;

    if (animationManager->frameCounter >= 30) {
        animationManager->frameCounter = 0;
        animationManager->step++;
        SlotsMinigame_Play_SetBallBonusChanceState(animationManager->ballBonusChanceManager, SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_IDLE);
    }

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_InitPokeBallEffectAndClefairyAgain(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsBallBonusChanceDone(animationManager->ballBonusChanceManager) == 1) {
        animationManager->pokeBallEffectManager = SlotsMinigame_Play_InitPokeBallEffectManager(animationManager->overlayState);
        animationManager->clefairyManager = SlotsMinigame_Play_InitClefairyManager(animationManager->overlayState, animationManager->clefairyVariant);
        animationManager->hideDisplays = 0;
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_SetClefairyState1(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        SlotsMinigame_Play_SetClefairyAnimation(animationManager->clefairyManager, SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT);
        SlotsMinigame_Play_SetBallBonusChanceVisible(animationManager->ballBonusChanceManager, 1);
        animationManager->step++;
    }

    return 0;
}

static int SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_Finish(Overlay101_AnimationManager *animationManager)
{
    if (SlotsMinigame_Play_IsClefairyDone(animationManager->clefairyManager) == 1) {
        OverworldAnimManager_Finish(animationManager->pokeBallEffectManager);
        animationManager->done = 1;
        animationManager->step++;
    }

    return 0;
}

static int (*const sSlotsMinigame_Animation_PointingRoundContinueCheckSuccessSteps[])(Overlay101_AnimationManager *) = {
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_InitPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_FinishPokeBallEffectAndClefairy,
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_WaitForPopup,
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_InitPokeBallEffectAndClefairyAgain,
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_SetClefairyState1,
    SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_Finish,
    SlotsMinigame_ReturnZero
};

static int (*const *const SlotsMinigame_PointerToPointerToAnimationFunction[13])(Overlay101_AnimationManager *) = {
    sSlotsMinigame_Animation_IdleSteps,
    sSlotsMinigame_Animation_StartSpinSteps,
    sSlotsMinigame_Animation_HideWinPopupSteps,
    sSlotsMinigame_Animation_WinSteps,
    Unk_ov101_021D86EC,
    sSlotsMinigame_Animation_PointingRoundContinueCheckFailedSteps,
    sSlotsMinigame_Animation_PointingRoundInputSequenceSteps,
    sSlotsMinigame_Animation_IdleClefairySteps,
    sSlotsMinigame_Animation_FinishPointingRoundSteps,
    sSlotsMinigame_Animation_ClappingRoundSpinStartSteps,
    sSlotsMinigame_Animation_ClappingRoundWinSteps,
    sSlotsMinigame_Animation_BallBonusChanceSteps,
    sSlotsMinigame_Animation_PointingRoundContinueCheckSuccessSteps,
};

static void SlotsMinigame_LoadRawPaletteData(Overlay101State *overlayState)
{
    void *v0;
    NNSG2dPaletteData *v1;
    SlotsMinigame_RawPaletteData *v2 = &overlayState->rawPaletteData;

    v2->overlayState = overlayState;
    v0 = SlotsMinigame_CopyArchive(overlayState, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    SlotsMinigame_CopyPaletteBank(v1, 0x1, v2->reelWindowNormalPalette);
    SlotsMinigame_CopyPaletteBank(v1, 0x2, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE]);
    SlotsMinigame_CopyPaletteBank(v1, 0x3, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_TOP]);
    SlotsMinigame_CopyPaletteBank(v1, 0x3, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM]);
    SlotsMinigame_CopyPaletteBank(v1, 0x4, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN]);
    SlotsMinigame_CopyPaletteBank(v1, 0x4, v2->paylineNormalPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP]);

    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 5, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->reelWindowHighlightedPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 6, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->pointingRoundMissPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 7, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->pointingRoundWinPalette);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 74, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_TOP]);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(overlayState, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN]);
    SlotsMinigame_CopyPaletteBank(v1, 0, v2->paylineHighlightedPalettes[SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP]);
    Heap_Free(v0);
}

static void ov101_021D4EA4(Overlay101State *param0)
{
    return;
}

static void SlotsMinigame_CopyPaletteBank(NNSG2dPaletteData *paletteData, int bank, u16 *outPalette)
{
    int v0;
    u16 *v1 = paletteData->pRawData;

    v1 = &v1[bank * 16];

    for (v0 = 0; v0 < 16; v0++) {
        outPalette[v0] = v1[v0];
    }
}

static void SlotsMinigame_BlendColor555(u16 colorA, u16 colorB, u16 blend, u16 *outColor)
{
    const SlotsMinigame_Color555 *v0 = (SlotsMinigame_Color555 *)&colorA;
    const SlotsMinigame_Color555 *v1 = (SlotsMinigame_Color555 *)&colorB;

    if (blend > 16) {
        blend = 16;
    }

    (*outColor) = (v0->red + ((v1->red - v0->red) * blend >> 4)) | ((v0->green + ((v1->green - v0->green) * blend >> 4)) << 5) | ((v0->blue + ((v1->blue - v0->blue) * blend >> 4)) << 10);
}

static void SlotsMinigame_BlendPalette(const u16 *paletteA, const u16 *paletteB, u16 blend, u16 *outPalette)
{
    int v0 = 0;

    do {
        SlotsMinigame_BlendColor555(paletteA[v0], paletteB[v0], blend, &outPalette[v0]);
        v0++;
    } while (v0 < 16);
}

static void SlotsMinigame_LoadPalette(Overlay101State *overlayState, u32 paletteSlot, int vramOffset, u16 *palette)
{
    Bg_LoadPalette(paletteSlot, palette, PALETTE_SIZE_BYTES, PLTT_OFFSET(vramOffset));
}

static int sSlotsMinigame_PaylinePaletteSlots[SLOTSMINIGAME_PAYLINE_INDEX_COUNT] = {
    0x2,
    0x3,
    0xc,
    0x4,
    0xb,
};

static void SlotsMinigame_LoadPaylinePaletteNormal(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline)
{
    SlotsMinigame_RawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigame_PaylinePaletteSlots[payline];

    SlotsMinigame_LoadPalette(overlayState, 1, v1, v0->paylineNormalPalettes[payline]);
}

static void SlotsMinigame_LoadPaylinePaletteHighlighted(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline)
{
    SlotsMinigame_RawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigame_PaylinePaletteSlots[payline];
    const u16 *v2 = v0->paylineNormalPalettes[payline];
    const u16 *v3 = v0->paylineHighlightedPalettes[payline];
    u16 *v4 = v0->paylineBlendedPalettes[payline];

    SlotsMinigame_BlendPalette(v2, v3, 10, v4);
    SlotsMinigame_LoadPalette(overlayState, 1, v1, v4);
}

static void SlotsMinigame_LoadPaylinePalettePointingRound(Overlay101State *overlayState, SlotsMinigame_PaylineIndex payline)
{
    SlotsMinigame_RawPaletteData *v0 = &overlayState->rawPaletteData;
    int v1 = sSlotsMinigame_PaylinePaletteSlots[payline];
    const u16 *v2 = v0->paylineNormalPalettes[payline];
    const u16 *v3 = v0->paylineHighlightedPalettes[payline];
    u16 *v4 = v0->paylineBlendedPalettes[payline];

    SlotsMinigame_BlendPalette(v2, v3, 12, v4);
    SlotsMinigame_LoadPalette(overlayState, 1, v1, v4);
}

static void SlotsMinigame_LoadAllPaylinePalettesNormal(Overlay101State *overlayState)
{
    LOG("%s/PayoutLoop");
    int v0 = SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE;

    do {
        SlotsMinigame_LoadPaylinePaletteNormal(overlayState, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);
}

static void SlotsMinigame_LoadAllPaylinePalettesHighlighted(Overlay101State *overlayState)
{
    int v0 = SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE;

    do {
        SlotsMinigame_LoadPaylinePaletteHighlighted(overlayState, v0);
        v0++;
    } while (v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_PaylinePaletteAnimationFuncs;

static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_PaylineIndex play_1_0_state, u32 payout)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    SlotsMinigame_PlayTask_AnimationManager_UserData v2;

    v2.payline = play_1_0_state;
    v2.payout = payout;
    v2.overlayState = overlayState;

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_PaylinePaletteAnimationFuncs, &v1, 0, &v2, 143);

    return v0;
}

static int SlotsMinigame_PaylinePaletteAnimation_IsDone(OverworldAnimManager *animationManager)
{
    SlotsMinigame_AnimationManager_Context *v0 = OverworldAnimManager_GetFuncsContext(animationManager);
    return v0->vblankStage;
}

static int SlotsMinigame_PaylinePaletteAnimation_Init(OverworldAnimManager *animationManager, void *context)
{
    const SlotsMinigame_PlayTask_AnimationManager_UserData *v0;
    SlotsMinigame_AnimationManager_Context *v1 = context;

    v0 = (const SlotsMinigame_PlayTask_AnimationManager_UserData *)OverworldAnimManager_GetUserData(animationManager);
    v1->overlayState = v0->overlayState;
    v1->payline = v0->payline;
    v1->payout = v0->payout;
    v1->rawPaletteData = &v1->overlayState->rawPaletteData;

    return 1;
}

static void SlotsMinigame_PaylinePaletteAnimation_Exit(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_AnimationManager_Context *v0 = context;
    SlotsMinigame_LoadPaylinePaletteNormal(v0->overlayState, v0->payline);
}

static void SlotsMinigame_PaylinePaletteAnimation_Tick(OverworldAnimManager *animationManager, void *context)
{
    int v0;
    SlotsMinigame_AnimationManager_Context *v1 = context;
    int v2 = sSlotsMinigame_PaylinePaletteSlots[v1->payline];
    u16 *v3 = v1->rawPaletteData->paylineBlendedPalettes[v1->payline];
    const u16 *v4 = v1->rawPaletteData->paylineNormalPalettes[v1->payline];
    const u16 *v5 = v1->rawPaletteData->paylineHighlightedPalettes[v1->payline];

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

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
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

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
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

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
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

        SlotsMinigame_BlendPalette(v4, v5, v0, v3);
        SlotsMinigame_LoadPalette(v1->overlayState, 1, v2, v3);
        break;
    case 4:
        break;
    }
}

static const OverworldAnimManagerFuncs sSlotsMinigame_PaylinePaletteAnimationFuncs = {
    sizeof(SlotsMinigame_AnimationManager_Context),
    SlotsMinigame_PaylinePaletteAnimation_Init,
    SlotsMinigame_PaylinePaletteAnimation_Exit,
    SlotsMinigame_PaylinePaletteAnimation_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static const OverworldAnimManagerFuncs sSlotsMinigame_PaylinePaletteKeyframeAnimationFuncs;

static void SlotsMinigame_StartPaylinePaletteKeyframeAnimation(Overlay101State *overlayState)
{
    VecFx32 v0 = { 0, 0, 0 };

    GF_ASSERT(overlayState->playTaskArgs.overworldAnimationManager1 == NULL);
    overlayState->playTaskArgs.overworldAnimationManager1 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &sSlotsMinigame_PaylinePaletteKeyframeAnimationFuncs, &v0, 0, overlayState, 143);
}

static void SlotsMinigame_StopPaylinePaletteKeyframeAnimation(Overlay101State *overlayState)
{
    LOG("%s/ExitOnStartPressed", __func__);
    if (overlayState->playTaskArgs.overworldAnimationManager1 != NULL) {
        OverworldAnimManager_Finish(overlayState->playTaskArgs.overworldAnimationManager1);
        overlayState->playTaskArgs.overworldAnimationManager1 = NULL;
    }

    SlotsMinigame_LoadAllPaylinePalettesNormal(overlayState);
}

#define LB_WAIT_DATA(wait) (1 << 5), (FX32_ONE * (wait)), 0, 0

static const SlotsMinigame_PaylinePaletteKeyframe sSlotsMinigame_PaylinePaletteKeyframes[] = {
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

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Update(SlotsMinigame_PaylinePaletteAnimationContext *context)
{
    u32 v0;
    int v1, v2, v3;
    u16 *v4;
    const u16 *v5, *v6;
    const SlotsMinigame_PaylinePaletteKeyframe *v7 = &sSlotsMinigame_PaylinePaletteKeyframes[context->keyframeIndex];

    for (v1 = 0, v2 = 1, v0 = (1 << 0); v0 <= (1 << 4); v1++, v0 <<= 1) {
        if (v7->paylineMask & v0) {
            if (context->initialized == 0) {
                context->blendAmounts[v1] = v7->startValue;
                v2 = 0;
            } else {
                if (v7->startValue < v7->endValue) {
                    context->blendAmounts[v1] += v7->step;

                    if (context->blendAmounts[v1] >= v7->endValue) {
                        context->blendAmounts[v1] = v7->endValue;
                    } else {
                        v2 = 0;
                    }
                } else {
                    context->blendAmounts[v1] -= v7->step;

                    if (context->blendAmounts[v1] <= v7->endValue) {
                        context->blendAmounts[v1] = v7->endValue;
                    } else {
                        v2 = 0;
                    }
                }
            }

            v3 = sSlotsMinigame_PaylinePaletteSlots[v1];
            v5 = context->rawPaletteData->paylineNormalPalettes[v1];
            v6 = context->rawPaletteData->paylineHighlightedPalettes[v1];
            v4 = context->rawPaletteData->paylineBlendedPalettes[v1];

            SlotsMinigame_BlendPalette(v5, v6, ((context->blendAmounts[v1]) / FX32_ONE), v4);
            SlotsMinigame_LoadPalette(context->overlayState, 1, v3, v4);
        }
    }

    for (; v0 <= (1 << 5); v0 <<= 1) {
        if (v7->paylineMask & (1 << 5)) {
            context->waitTimer += FX32_ONE;

            if (context->waitTimer >= v7->startValue) {
                context->waitTimer = 0;
            } else {
                v2 = 0;
            }
        }
    }

    context->initialized = 1;

    if (v2 == 1) {
        context->initialized = 0;
        context->keyframeIndex++;
        v7 = &sSlotsMinigame_PaylinePaletteKeyframes[context->keyframeIndex];

        if (v7->paylineMask == (1 << 6)) {
            context->keyframeIndex = (int)v7->startValue;
            context->keyframeIndex = 0;
        }
    }
}

static int SlotsMinigame_PaylinePaletteKeyframeAnimation_Init(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_PaylinePaletteAnimationContext *v0 = context;

    v0->overlayState = (Overlay101State *)OverworldAnimManager_GetUserData(animationManager);
    v0->rawPaletteData = &v0->overlayState->rawPaletteData;

    return 1;
}

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit(OverworldAnimManager *animationManager, void *context)
{
    return;
}

static void SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick(OverworldAnimManager *animationManager, void *context)
{
    SlotsMinigame_PaylinePaletteAnimationContext *v0 = context;
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Update(v0);
}

static const OverworldAnimManagerFuncs sSlotsMinigame_PaylinePaletteKeyframeAnimationFuncs = {
    sizeof(SlotsMinigame_PaylinePaletteAnimationContext),
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Init,
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit,
    SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick,
    OverworldAnimManager_DummyRenderFunc
};

static void SlotsMinigame_StartReelWindowPaletteFadeIn(Overlay101State *overlayState)
{
    SlotsMinigame_PaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigame_PaletteFadeTask));

    v0->state = 0;
    v0->blendAmount = 0;
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFadeInTask, v0, 143);
}

static void SlotsMinigame_StartReelWindowPaletteFadeOut(Overlay101State *overlayState)
{
    SlotsMinigame_PaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigame_PaletteFadeTask));

    v0->state = 0;
    v0->blendAmount = 0;
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFadeOutTask, v0, 143);
}

static void SlotsMinigame_StartReelWindowPaletteFlash(Overlay101State *overlayState, int flashPaletteIndex)
{
    SlotsMinigame_PaletteFadeTask *v0 = Heap_AllocAtEnd(HEAP_ID_79, sizeof(SlotsMinigame_PaletteFadeTask));

    v0->state = 0;
    v0->flashPaletteIndex = flashPaletteIndex;
    v0->blendAmount = (FX32_ONE * 8);
    v0->overlayState = overlayState;

    SysTask_Start(SlotsMinigame_ReelWindowPaletteFlashTask, v0, 143);
    Sound_PlayEffect(SEQ_SE_DP_025_sseq);
}

static void SlotsMinigame_ReelWindowPaletteFadeInTask(SysTask *task, void *context)
{
    SlotsMinigame_PaletteFadeTask *v0 = context;
    SlotsMinigame_RawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2 = v1->reelWindowNormalPalette;
    const u16 *v3 = v1->reelWindowHighlightedPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    u16 v5;

    v0->blendAmount += 0x800;
    v5 = ((v0->blendAmount) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    SlotsMinigame_BlendPalette(v2, v3, v5, v4);
    SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

    if ((v5 == 16) || (v0->overlayState->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(task);
    }
}

static void SlotsMinigame_ReelWindowPaletteFadeOutTask(SysTask *task, void *context)
{
    SlotsMinigame_PaletteFadeTask *v0 = context;
    SlotsMinigame_RawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2 = v1->reelWindowHighlightedPalette;
    const u16 *v3 = v1->reelWindowNormalPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    u16 v5;

    v0->blendAmount += 0x800;
    v5 = ((v0->blendAmount) / FX32_ONE);

    if (v5 > 16) {
        v5 = 16;
    }

    SlotsMinigame_BlendPalette(v2, v3, v5, v4);
    SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

    if ((v5 == 16) || (v0->overlayState->state == 63)) {
        Heap_Free(v0);
        SysTask_Done(task);
    }
}

static void SlotsMinigame_ReelWindowPaletteFlashTask(SysTask *task, void *context)
{
    SlotsMinigame_PaletteFadeTask *v0 = context;
    SlotsMinigame_RawPaletteData *v1 = &v0->overlayState->rawPaletteData;
    const u16 *v2, *v3 = v1->reelWindowHighlightedPalette;
    u16 *v4 = v1->reelWindowBlendedPalette;
    int v5;

    if (v0->overlayState->state == 63) {
        Heap_Free(v0);
        SysTask_Done(task);
        return;
    }

    if (v0->flashPaletteIndex == 0) {
        v2 = v1->pointingRoundMissPalette;
    } else {
        v2 = v1->pointingRoundWinPalette;
    }

    switch (v0->state) {
    case 0:
        v0->blendAmount += 0x1000;
        v5 = ((v0->blendAmount) / FX32_ONE);

        if (v5 > 16) {
            v5 = 16;
            v0->state++;
        }

        SlotsMinigame_BlendPalette(v3, v2, v5, v4);
        SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);
        break;
    case 1:
        v0->blendAmount -= 0x400;
        v5 = ((v0->blendAmount) / FX32_ONE);

        if (v5 < 0) {
            v5 = 0;
        }

        SlotsMinigame_BlendPalette(v3, v2, v5, v4);
        SlotsMinigame_LoadPalette(v0->overlayState, 7, 0x1, v4);

        if (v5 == 0) {
            Heap_Free(v0);
            SysTask_Done(task);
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

static int SlotsMinigame_GetButtonPressState(u32 buttonMask)
{
    u32 v0 = gSystem.pressedKeys & buttonMask;

    if (v0 == buttonMask) {
        return 2;
    }

    if (v0 & buttonMask) {
        return 1;
    }

    return 0;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetSymbolFromFlags(u32 symbolFlags)
{
    if (symbolFlags & ((1 << 0) | (1 << 1))) {
        return 2;
    }

    if (symbolFlags & ((1 << 2) | (1 << 3))) {
        return 3;
    }

    if (symbolFlags & ((1 << 4) | (1 << 5))) {
        return 4;
    }

    if (symbolFlags & ((1 << 6) | (1 << 7))) {
        return 5;
    }

    if (symbolFlags & (1 << 8)) {
        return 1;
    }

    if (symbolFlags & (1 << 9)) {
        return 0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckTopPayline(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 1);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckMiddlePayline(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 2);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 2);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckBottomPayline(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 3);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalDownPayline(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 1);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_CheckDiagonalUpPayline(Overlay101State *overlayState)
{
    u32 v0 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 0, 3);
    u32 v1 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 1, 2);
    u32 v2 = SlotsMinigame_GetVisibleReelSymbol(overlayState, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetWinningLines(Overlay101State *overlayState, u32 symbolFlags, u32 *winningPaylineMask)
{
    u32 v0, v1;

    *winningPaylineMask = 0;

    v1 = 6;
    v0 = SlotsMinigame_CheckTopPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 1);
    }

    v0 = SlotsMinigame_CheckMiddlePayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 0);
    }

    v0 = SlotsMinigame_CheckBottomPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 2);
    }

    v0 = SlotsMinigame_CheckDiagonalDownPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 3);
    }

    v0 = SlotsMinigame_CheckDiagonalUpPayline(overlayState);

    if (v0 != 6) {
        v1 = v0;
        *winningPaylineMask |= (1 << 4);
    }

    return v1;
}

static SlotsMinigame_ReelSymbol SlotsMinigame_GetMiddleLineWin(Overlay101State *overlayState, u32 symbolFlags, u32 *winningPaylineMask)
{
    u32 v0;

    *winningPaylineMask = 0;
    v0 = SlotsMinigame_CheckMiddlePayline(overlayState);

    if (v0 != 6) {
        GF_ASSERT(v0 == 2);
        *winningPaylineMask |= (1 << 0);
    }

    return v0;
}

static SlotsMinigame_Ball SlotsMinigame_GetBallFromFlags(u32 symbolFlags)
{
    if (symbolFlags & ((1 << 0) | (1 << 1))) {
        return SLOTSMINIGAME_BALL_GREAT;
    }

    if (symbolFlags & ((1 << 2) | (1 << 3))) {
        return SLOTSMINIGAME_BALL_POKE;
    }

    if (symbolFlags & ((1 << 4) | (1 << 5))) {
        return SLOTSMINIGAME_BALL_ULTRA;
    }

    if (symbolFlags & ((1 << 6) | (1 << 7))) {
        return SLOTSMINIGAME_BALL_SAFARI;
    }

    GF_ASSERT(FALSE);
    return SLOTSMINIGAME_BALL_PREMIER;
}

static void SlotsMinigame_ClearInputSequence(Overlay101State *overlayState)
{
    int v0 = 0;

    do {
        overlayState->inputSequence[v0] = 0;
        v0++;
    } while (v0 < 3);
}

static void SlotsMinigame_AppendInputSequence(Overlay101State *overlayState, u32 button)
{
    int v0 = 0;

    do {
        if (overlayState->inputSequence[v0] == 0) {
            break;
        }

        v0++;
    } while (v0 < 3);

    GF_ASSERT(v0 < 3);
    overlayState->inputSequence[v0] = button;
}

static int SlotsMinigame_IsInputSequenceCorrect(Overlay101State *overlayState)
{
    int v0 = 0;
    u32 v1[3] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A };

    do {
        if ((overlayState->inputSequence[v0] != 0) && (overlayState->inputSequence[v0] != v1[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static int SlotsMinigame_IsInputSequenceCorrectForRandom(Overlay101State *overlayState)
{
    int v0 = 0;
    const SlotsMinigame_InputSequenceVariant *v1 = &sSlotsMinigame_InputSequenceVariants[overlayState->desiredSequence];

    do {
        if ((overlayState->inputSequence[v0] != 0) && (overlayState->inputSequence[v0] != v1->buttons[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static void SlotsMinigame_SetReelWindowHighlighted(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex)
{
    const int *v0 = sSlotsMinigame_ReelWindowTilemapCoords[reelIndex];

    Bg_ChangeTilemapRectPalette(overlayState->bgConfig, 1, v0[0], v0[1], 3, 2, 6);
    Bg_ScheduleTilemapTransfer(overlayState->bgConfig, 1);
}

static void SlotsMinigame_SetReelWindowNormal(Overlay101State *overlayState, SlotsMinigame_ReelIndex reelIndex)
{
    const int *v0 = sSlotsMinigame_ReelWindowTilemapCoords[reelIndex];

    Bg_ChangeTilemapRectPalette(overlayState->bgConfig, 1, v0[0], v0[1], 3, 2, 5);
    Bg_ScheduleTilemapTransfer(overlayState->bgConfig, 1);
}

static u32 SlotsMinigame_GetPayout(Overlay101State *overlayState)
{
    int v0, v1;
    SlotsMinigame_ReelSymbol v2 = overlayState->winningSymbol;
    u32 v3 = overlayState->winningPaylineMask;

    GF_ASSERT(v2 != 6);

    for (v0 = 0, v1 = 0; v0 < SLOTSMINIGAME_PAYLINE_INDEX_COUNT; v0++, v3 >>= 1) {
        if (v3 & 0x1) {
            v1 += sSlotsMinigame_NormalLinePayouts[v2];
        }
    }

    return v1;
}

static const SlotsMinigame_InputSequenceVariant sSlotsMinigame_InputSequenceVariants[SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP, SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT },
    },
};

static const int sSlotsMinigame_ReelWindowTilemapCoords[3][2] = {
    { 0x7, 0x11 },
    { 0xf, 0x11 },
    { 0x16, 0x11 },
};
