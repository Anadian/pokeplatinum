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

#if !defined(DEBUG_SLOTS_MINIGAME_DEFINED)
#if defined(DEBUG_SLOTS_MINIGAME)
#include "debug.h"
#define LOG(...) EmulatorLog( __VA_ARGS__ )
#define REC_LOG0() LOG("%s: received", __func__)
#define REC_LOG1(a) LOG("%s: received %u", __func__, a)
#define REC_LOG2(a, b) LOG("%s: received %u %u", __func__, a, b)
#define RET_LOG0(a) LOG("%s: returned", __func__)
#define RET_LOG1(a) LOG("%s: returned %u", __func__, a)
#define DEBUG_SLOTS_MINIGAME_DEFINED 1
#else
#define REC_LOG0() 
#define REC_LOG1(a) 
#define REC_LOG2(a, b) 
#define RET_LOG0(a) 
#define RET_LOG1(a) 
#endif //defined(DEBUG_SLOTS_MINIGAME)
#define DEBUG_SLOTS_MINIGAME_DEFINED 1
#endif //!defined(DEBUG_SLOTS_MINIGAME_DEFINED)

typedef struct {
    u16 unk_00_0 : 5;
    u16 unk_00_5 : 5;
    u16 unk_00_10 : 5;
    u16 unk_00_15 : 1;
} UnkStruct_ov101_021D4EC0;

typedef struct {
    u32 unk_00[3];
    UnkEnum_ov101_021D679C unk_0C[3];
} UnkStruct_ov101_021D87A8;

typedef struct {
    SlotsMinigame_Play_1_0_Enum play1State;
    u32 value_u32;
    Overlay101State *overlayState;
} SlotsMinigame_PlayTask_AnimationManager_UserData;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    SlotsMinigame_Play_1_0_Enum play1State;
    u32 unk_14;
    fx32 unk_18;
    Overlay101State *overlayState;
    SlotsMinigame_RawPalletData *unk_20;
} SlotsMinigame_AnimationManager_Context;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    fx32 unk_0C;
    SlotsMinigame_Play_1_0_Enum unk_10;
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
static void ov101_021D2B8C(Overlay101State *param0);
static void ov101_021D2BC0(Overlay101State *param0);
static void ov101_021D2BDC(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1);
static void ov101_021D2BF4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1);
static int ov101_021D2C04(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1);
static void ov101_021D2C10(SysTask *param0, void *param1);
static int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2DC0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E1C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2);
static int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2);
static int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2);
static int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2);
static int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2);
static void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static void ov101_021D3830(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D3AF0(Overlay101State *param0, int param1);
static int ov101_021D3B34(Overlay101State *param0, int param1, UnkEnum_ov101_021D9688 param2);
static int ov101_021D3B50(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2);
static int ov101_021D38E4(Overlay101State *param0);
static int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1);
static int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int *param2, int *param3, int *param4);
static void ov101_021D3FE8(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);
static fx32 ov101_021D4024(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2);
static u32 LCRNG_RangeMod100(Overlay101State *param0);
static int SlotsMinigame_StopHereOrReduceRandByWeight(u32 weight, u32 *randPointer);
static int IsSlotMachineLookupValueGreaterThanLCRNG(Overlay101State *param0);
static int SlotsMinigame_SetBitFlagFromLCRNG(Overlay101State *overlayState);
static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState);
static void SlotsMinigame_Increment_478_47C_480_OrCrash(Overlay101State *overlayState);
static void SlotsMinigame_Increment_488_484_48C_OrCrash(Overlay101State *param0);
static int SlotsMinigame_VariantDetermined_LowThreshold_LCRNGCheck(Overlay101State *overlayState);
static void SlotsMinigame_ResetBitFlag(Overlay101State *overlayState);
static int SlotsMinigame_LCRNGLessThan_3_5_7(Overlay101State *overlayState);
static int SlotsMinigame_LCRNGLessThan_1_3_5(Overlay101State *overlayState);
static int SlotsMinigame_Chance_50_70_90(Overlay101State *overlayState);
static void SlotsMingame_ReduceProbability_44FC(Overlay101State *overlayState);
static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_IterateOverThresholdsToFindUnderflow(Overlay101State *overlayState);
static void Overlay101State_SetNextRandOf6(Overlay101State *overlayState);
static void SlotsMinigame_PlayTask_StartTask(Overlay101State *overlayState);
static void ov101_021D45E8(Overlay101State *param0);
static void ov101_021D45F8(Overlay101State *param0);
static int ov101_021D460C(Overlay101State *param0);
static void SlotsMinigame_Play_TaskCallback(SysTask *task, void *args);
static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs);
static void ov101_021D4764(Overlay101State *param0);
static void ov101_021D4788(Overlay101State *param0);
static void ov101_021D4798(Overlay101State *param0, u32 param1);
static int ov101_021D47AC(Overlay101State *param0);
static void ov101_021D47B4(Overlay101State *param0);
static void ov101_021D47F0(Overlay101State *param0);
static void ov101_021D4D38(Overlay101State *param0);
static void ov101_021D4EA4(Overlay101State *param0);
static void ov101_021D4EA8(NNSG2dPaletteData *param0, int param1, u16 *param2);
static void ov101_021D4EC0(u16 param0, u16 param1, u16 param2, u16 *param3);
static void ov101_021D4F18(const u16 *param0, const u16 *param1, u16 param2, u16 *param3);
static void ov101_021D4F40(Overlay101State *param0, u32 param1, int param2, u16 *param3);
static void ov101_021D4F58(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1);
static void ov101_021D4F78(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1);
static void ov101_021D4FB8(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1);
static void ov101_021D4FF8(Overlay101State *param0);
static void ov101_021D5010(Overlay101State *param0);
static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_Play_1_0_Enum play_1_0_state, u32 param2);
static int ov101_021D505C(OverworldAnimManager *param0);
static void ov101_021D5200(Overlay101State *param0);
static void ov101_021D5244(Overlay101State *param0);
static void ov101_021D53B0(Overlay101State *param0);
static void ov101_021D53D4(Overlay101State *param0);
static void ov101_021D53F8(Overlay101State *param0, int param1);
static int ov101_021D55F8(u32 param0);
static UnkEnum_ov101_021D9688 ov101_021D5618(u32 param0);
static UnkEnum_ov101_021D9688 ov101_021D5660(Overlay101State *param0);
static UnkEnum_ov101_021D9688 ov101_021D5698(Overlay101State *param0);
static UnkEnum_ov101_021D9688 ov101_021D56D0(Overlay101State *param0);
static UnkEnum_ov101_021D9688 ov101_021D5708(Overlay101State *param0);
static UnkEnum_ov101_021D9688 ov101_021D5740(Overlay101State *param0);
static UnkEnum_ov101_021D9688 ov101_021D5778(Overlay101State *param0, u32 param1, u32 *param2);
static UnkEnum_ov101_021D9688 ov101_021D57EC(Overlay101State *param0, u32 param1, u32 *param2);
static UnkEnum_ov101_021D5814 ov101_021D5814(u32 param0);
static void ov101_021D5848(Overlay101State *param0);
static void ov101_021D5858(Overlay101State *param0, u32 param1);
static int ov101_021D5880(Overlay101State *param0);
static int ov101_021D58C0(Overlay101State *param0);
static void ov101_021D58F4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1);
static void ov101_021D5938(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1);
static u32 ov101_021D597C(Overlay101State *param0);
static void ov101_021D4824(SysTask *param0, void *param1);
static void ov101_021D542C(SysTask *param0, void *param1);
static void ov101_021D548C(SysTask *param0, void *param1);
static void ov101_021D54EC(SysTask *param0, void *param1);

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6];
static const int Unk_ov101_021D8740[3][2];
static int (*const Unk_ov101_021D8838[64])(Overlay101State *);
static int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, Overlay101State *);
static int (*const *const SlotsMinigame_PointerToPointerToAnimationFunction[13])(Overlay101_AnimationManager *);

void ov101_021D1A28(Overlay101State *param0)
{
    ov101_021D1A68(param0);
    ov101_021D2B8C(param0);
    SlotsMinigame_PlayTask_StartTask(param0);
    ov101_021D4764(param0);
    ov101_021D4D38(param0);
}

void ov101_021D1A4C(Overlay101State *param0)
{
    ov101_021D2BC0(param0);
    ov101_021D45E8(param0);
    ov101_021D4788(param0);
    ov101_021D4EA4(param0);
}

static void ov101_021D1A68(Overlay101State *param0)
{
    int v0, v1;
    fx32 v2;

    for (v0 = 0; v0 < 3; v0++) {
        v1 = (int)LCRNG_Next() % 21;
        param0->unk_A8[v0] = v1;
        param0->unk_90[v0] = (FX32_ONE * (21 * 32)) - (FX32_ONE * ((v1) * 32));
        param0->unk_90[v0] %= (FX32_ONE * (21 * 32));
    }
}

int ov101_021D1AAC(Overlay101State *param0)
{
    int v0;

    do {
        v0 = Unk_ov101_021D8838[param0->unk_00](param0);
    } while (v0 == 1);

    if (v0 == 2) {
        return 1;
    }

    return 0;
}

static int ov101_021D1AD0(Overlay101State *param0)
{
    param0->unk_64 = 0;
    param0->unk_68 = 0;
    param0->unk_8C = (FX32_ONE * 16);
    param0->unk_74 = 0;
    param0->unk_08 = 0;
    param0->unk_00 = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 1;
    }

    return 1;
}

static int ov101_021D1B40(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        ov101_021D5244(param0);
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 2;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D1B9C(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 3;
        return 1;
    }

    return 0;
}

static int ov101_021D1BD0(Overlay101State *param0)
{
    SlotsMinigame_SetBitFlagFromLCRNG(param0);

    param0->unk_460++;
    param0->unk_464++;
    param0->unk_70 = 0;

    if (param0->unk_74 & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->unk_70 = 1;
    }

    param0->unk_30 = 0;

    if (param0->unk_74 != 0) {
        if (SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(param0) == 0) {
            param0->overlay101AnimationManager.unk_18 = UnkEnum_ov101_021D5814_04;
        } else {
            param0->overlay101AnimationManager.unk_18 = ov101_021D5814(param0->unk_74);
            param0->unk_490++;
        }

        param0->unk_30 = 1;
        ov101_021D4798(param0, 1);
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 4;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int ov101_021D1C9C(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 5;
        return 1;
    }

    return 0;
}

static int ov101_021D1CBC(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;
        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;

        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 6;
    }

    return 0;
}

static int ov101_021D1DB4(Overlay101State *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 7;
    return 1;
}

static int ov101_021D1DEC(Overlay101State *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5778(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        if (param0->unk_74 & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
            param0->unk_00 = 16;
            return 1;
        }

        if (param0->unk_74 != 0) {
            param0->unk_00 = 10;
            return 1;
        }

        param0->unk_00 = 8;
        return 1;
    }

    if (param0->unk_74 & ((1 << 1) | (1 << 3) | (1 << 5) | (1 << 7))) {
        if (param0->unk_74 & (1 << 1)) {
            param0->unk_00 = 21;
        } else {
            param0->unk_00 = 19;
        }

        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 14;
        return 1;
    }

    param0->unk_00 = 12;
    return 1;
}

static int ov101_021D1E54(Overlay101State *param0)
{
    ov101_021D4FF8(param0);

    param0->unk_6C = 0;
    param0->unk_00 = 9;

    return 1;
}

static int ov101_021D1E68(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 0;
    }

    return 0;
}

static int ov101_021D1E84(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 2);
    param0->unk_00 = 11;

    return 0;
}

static int ov101_021D1E9C(Overlay101State *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        ov101_021D4798(param0, 0);
        param0->unk_00 = 0;
        return 1;
    }

    return 0;
}

static int ov101_021D1EBC(Overlay101State *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 13;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D1EEC(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 30)) {
        ov101_021D4798(param0, 2);
    } else if (param0->unk_6C > (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->unk_6C = 0;
            param0->unk_00 = 0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1F34(Overlay101State *param0)
{
    param0->unk_64 = 0;
    param0->unk_6C = 0;
    param0->unk_00 = 15;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D1F54(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 15)) {
        ov101_021D4798(param0, 2);
    } else if (param0->unk_6C > (FX32_ONE * 15)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            ov101_021D4798(param0, 0);
            param0->unk_6C = 0;
            param0->unk_00 = 3;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D1FA0(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    SlotsMinigame_Increment_478_47C_480_OrCrash(param0);
    SlotsMinigame_Increment_488_484_48C_OrCrash(param0);
    ov101_021D4798(param0, 11);

    param0->unk_6C = 0;
    param0->unk_00 = 17;

    return 0;
}

static int ov101_021D1FC8(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
        param0->unk_00 = 18;
    }

    return 0;
}

static int ov101_021D1FF4(Overlay101State *param0)
{
    if (ov101_021D47AC(param0) == 1) {
        param0->unk_00 = 23;
        return 1;
    }

    return 0;
}

static int ov101_021D200C(Overlay101State *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_6C = 0;
    param0->unk_00 = 20;

    ov101_021D45F8(param0);
    SlotsMinigame_Increment_478_47C_480_OrCrash(param0);
    SlotsMinigame_Increment_488_484_48C_OrCrash(param0);
    ov101_021D4798(param0, 11);

    return 0;
}

static int ov101_021D203C(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 30)) {
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
        ov101_021D4798(param0, 3);
    } else if (param0->unk_6C >= (FX32_ONE * 30)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->unk_6C = 0;
            param0->unk_00 = 23;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D2088(Overlay101State *param0)
{
    param0->unk_6C = 0;
    param0->unk_00 = 22;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 11);
    SlotsMinigame_Increment_478_47C_480_OrCrash(param0);
    SlotsMinigame_Increment_488_484_48C_OrCrash(param0);

    return 0;
}

static int ov101_021D20B0(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C == (FX32_ONE * 8)) {
        ov101_021D4798(param0, 3);
        SlotsMinigame_SoundSequence_StartChange(param0, BGM_ATARI);
    } else if (param0->unk_6C >= (FX32_ONE * 8)) {
        if ((ov101_021D460C(param0) == 1) && (ov101_021D47AC(param0) == 1)) {
            param0->unk_6C = 0;
            param0->unk_00 = 24;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D20FC(Overlay101State *param0)
{
    GF_ASSERT(param0->unk_50 < UnkEnum_ov101_021D9934_06); // <6
    param0->unk_00 = 25;
    return 1;
}

static int ov101_021D2114(Overlay101State *param0)
{
    GF_ASSERT(param0->unk_50 < UnkEnum_ov101_021D9934_06); // -6
    param0->unk_00 = 28;

    return 1;
}

static int ov101_021D212C(Overlay101State *param0)
{
    param0->unk_64 = 0;
    param0->unk_68 = 0;
    param0->unk_00 = 26;
    param0->unk_74 = 0;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 3) {
        param0->unk_00 = 59;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 26;
    }

    return 1;
}

static int ov101_021D2198(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        ov101_021D5244(param0);
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 3;
        param0->unk_45C += 3;
        param0->unk_00 = 27;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D5010(param0);

        return 0;
    }

    return 0;
}

static int ov101_021D21F4(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 3;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 28;
        return 1;
    }

    return 0;
}

static int ov101_021D2228(Overlay101State *param0)
{
    SlotsMinigame_ResetBitFlag(param0);

    param0->unk_460++;
    param0->unk_468++;
    param0->unk_70 = 0;

    if (param0->unk_74 & ((1 << 0) | (1 << 1) | (1 << 4) | (1 << 5))) {
        param0->unk_70 = 1;
    }

    param0->unk_30 = 0;

    if (param0->unk_74 != 0) {
        param0->unk_30 = 1;
    }

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D5010(param0);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);

    ov101_021D4798(param0, 9);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 29;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    return 1;
}

static int ov101_021D22D0(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 30;

        return 1;
    }

    return 0;
}

static int ov101_021D22F0(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;

        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;
        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D5880(param0) == 0) {
            param0->unk_70 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SEQ_SE_DP_UG_022_sseq);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 31;
    }

    return 0;
}

static int ov101_021D23E8(Overlay101State *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 32;
    return 1;
}

static int ov101_021D2420(Overlay101State *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5778(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        param0->unk_00 = 33;
        return 1;
    }

    if (param0->unk_74 & ((1 << 8) | (1 << 9))) {
        param0->unk_00 = 39;
        return 1;
    }

    if (v0 == 2) {
        param0->unk_00 = 37;
        return 1;
    }

    param0->unk_00 = 35;
    return 1;
}

static int ov101_021D2464(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    param0->unk_6C = 0;
    param0->unk_00 = 34;

    return 1;
}

static int ov101_021D2480(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 25;

        return 1;
    }

    return 0;
}

static int ov101_021D24A0(Overlay101State *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 36;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

static int ov101_021D24D0(Overlay101State *param0)
{
    if (ov101_021D460C(param0) == 1) {
        ov101_021D4798(param0, 7);
        param0->unk_00 = 25;
        return 1;
    }

    return 0;
}

static int ov101_021D24F0(Overlay101State *param0)
{
    param0->unk_64 = 0;
    param0->unk_6C = 0;
    param0->unk_00 = 38;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    return 0;
}

static int ov101_021D2510(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C > (FX32_ONE * 15)) {
        if (ov101_021D460C(param0) == 1) {
            ov101_021D4798(param0, 7);
            ov101_021D4FF8(param0);

            param0->unk_6C = 0;
            param0->unk_00 = 28;

            return 1;
        }
    }

    return 0;
}

static int ov101_021D254C(Overlay101State *param0)
{
    param0->unk_64 = ov101_021D597C(param0);
    param0->unk_458 += param0->unk_64;
    param0->unk_6C = 0;
    param0->unk_00 = 40;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);
    ov101_021D53B0(param0);
    SlotsMinigame_SoundSequence_StartChange(param0, BGM_00ATARI);

    param0->overworldAnimationManager = SlotsMinigame_Play_Init_91B4_AnimationManager(param0);

    return 0;
}

static int ov101_021D2598(Overlay101State *param0)
{
    if (ov101_021D460C(param0) == 1) {
        OverworldAnimManager_Finish(param0->overworldAnimationManager);
        ov101_021D4798(param0, 7);
        param0->unk_00 = 41;
        return 1;
    }

    return 0;
}

static int ov101_021D25C4(Overlay101State *param0)
{
    ov101_021D47B4(param0);

    param0->unk_1C = 0;
    param0->unk_14 = 0;
    param0->unk_08 = 1;
    param0->unk_00 = 42;

    return 1;
}

static int ov101_021D25DC(Overlay101State *param0)
{
    param0->unk_0C++;
    param0->unk_1C++;

    if (param0->unk_1C > 999) {
        param0->unk_1C = 999;
    }

    ov101_021D79BC(param0, param0->unk_1C);

    param0->unk_10 = 15 + 1;
    param0->unk_08 = 1;
    param0->unk_24 = 0;
    param0->unk_28 = 0;
    param0->unk_2C = 0;

    if (SlotsMinigame_Chance_50_70_90(param0) == 0) {
        param0->unk_2C = 1;
    }

    param0->unk_00 = 43;
    return 1;
}

static int ov101_021D2628(Overlay101State *param0)
{
    param0->unk_10--;
    GF_ASSERT((int)param0->unk_10 >= 1);

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FF8(param0);
    ov101_021D5200(param0);
    ov101_021D4798(param0, 7);

    param0->unk_00 = 44;

    if (param0->coins == 0) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins < 1) {
        param0->unk_00 = 60;
        param0->unk_04 = 63;
    } else if (param0->coins >= 50000) {
        param0->unk_00 = 61;
        param0->unk_04 = 44;
    }

    return 1;
}

static int ov101_021D269C(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_BUTTON_X) != 0) {
        param0->coins -= 1;
        param0->unk_14 -= 1;
        param0->unk_45C += 1;

        if ((int)param0->unk_14 < 0) {
            param0->unk_14 = 0;
        }

        param0->unk_00 = 45;

        Sound_PlayEffect(SEQ_SE_DP_ZUKAN02_sseq);
        ov101_021D5244(param0);
        ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

        return 0;
    }

    return 0;
}

static int ov101_021D2704(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_START) != 0) {
        param0->coins += 1;
        param0->unk_00 = 63;
        return 0;
    }

    if (ov101_021D55F8(PAD_KEY_DOWN | PAD_BUTTON_X) != 0) {
        param0->unk_00 = 46;
        return 1;
    }

    return 0;
}

static int ov101_021D2738(Overlay101State *param0)
{
    param0->unk_460++;
    param0->unk_46C++;
    param0->unk_74 = (1 << 0);
    param0->unk_30 = 1;
    param0->unk_70 = 1;

    ov101_021D5938(param0, 0);
    ov101_021D5938(param0, 1);
    ov101_021D5938(param0, 2);
    ov101_021D4FB8(param0, UnkEnum_ov101_021D4F58_00);

    ov101_021D2BDC(param0, 0);
    ov101_021D2BDC(param0, 1);
    ov101_021D2BDC(param0, 2);
    ov101_021D5848(param0);
    Overlay101State_SetNextRandOf6(param0);

    param0->unk_7C[0] = 1;
    param0->unk_7C[1] = 1;
    param0->unk_7C[2] = 1;
    param0->unk_6C = 0;
    param0->unk_00 = 47;

    Sound_PlayEffect(SEQ_SE_DP_OPEN2_sseq);

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (SlotsMinigame_LCRNGLessThan_3_5_7(param0) == 1) {
            param0->unk_28 = 1;
            param0->unk_4C0++;
        }

        if (param0->unk_28 == 1) {
            ov101_021D53F8(param0, 1);
        }
    }

    if ((param0->unk_24 == 0) && (param0->unk_28 == 0)) {
        if (SlotsMinigame_LCRNGLessThan_1_3_5(param0) == 1) {
            param0->unk_24 = 1;
            param0->unk_4BC++;
        }

        if (param0->unk_24 == 1) {
            ov101_021D53F8(param0, 0);
        }
    }

    return 1;
}

static int ov101_021D2828(Overlay101State *param0)
{
    param0->unk_6C += FX32_ONE;

    if (param0->unk_6C >= (FX32_ONE * 8)) {
        param0->unk_6C = 0;
        param0->unk_00 = 48;
        ov101_021D4798(param0, 6);
        return 1;
    }

    return 0;
}

static int ov101_021D2850(Overlay101State *param0)
{
    u32 v0 = gSystem.pressedKeys;

    if ((param0->unk_7C[0] == 1) && (v0 & PAD_BUTTON_Y)) {
        param0->unk_7C[0] = 2;
        ov101_021D5858(param0, PAD_BUTTON_Y);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 0);
        ov101_021D2BF4(param0, 0);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->unk_7C[1] == 1) && (v0 & PAD_BUTTON_B)) {
        param0->unk_7C[1] = 2;
        ov101_021D5858(param0, PAD_BUTTON_B);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 1);
        ov101_021D2BF4(param0, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    } else if ((param0->unk_7C[2] == 1) && (v0 & PAD_BUTTON_A)) {
        param0->unk_7C[2] = 2;
        ov101_021D5858(param0, PAD_BUTTON_A);

        if (ov101_021D58C0(param0) == 0) {
            param0->unk_70 = 0;
            param0->unk_30 = 0;
        }

        ov101_021D58F4(param0, 2);
        ov101_021D2BF4(param0, 2);
        Sound_PlayEffect(SE_CONFIRM_sseq_6);
    }

    if ((param0->unk_7C[0] == 2) && (param0->unk_7C[1] == 2) && (param0->unk_7C[2] == 2)) {
        param0->unk_00 = 49;
    }

    return 0;
}

static int ov101_021D2950(Overlay101State *param0)
{
    if ((ov101_021D2C04(param0, 0) == 1) || (ov101_021D2C04(param0, 1) == 1) || (ov101_021D2C04(param0, 2) == 1)) {
        return 0;
    }

    ov101_021D4FF8(param0);
    param0->unk_00 = 50;
    return 1;
}

static int ov101_021D2988(Overlay101State *param0)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D57EC(param0, param0->unk_74, &param0->unk_48);

    param0->unk_44 = v0;

    if (v0 == 6) {
        if (param0->unk_28 == 1) {
            param0->unk_28 = 3;
        }

        param0->unk_00 = 51;
        return 1;
    }

    if (param0->unk_28 == 1) {
        param0->unk_28 = 2;
    }

    param0->unk_00 = 52;

    return 1;
}

static int ov101_021D29C0(Overlay101State *param0)
{
    ov101_021D4FF8(param0);
    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 0;
}

static int ov101_021D29E4(Overlay101State *param0)
{
    param0->unk_64 = Unk_ov101_021D94F0[param0->unk_44];
    param0->unk_458 += param0->unk_64;

    ov101_021D45F8(param0);
    ov101_021D4798(param0, 10);

    param0->unk_6C = 0;
    param0->unk_00 = 53;

    return 0;
}

static int ov101_021D2A18(Overlay101State *param0)
{
    if (ov101_021D460C(param0) == 0) {
        return 0;
    }

    ov101_021D4798(param0, 7);

    if ((int)param0->unk_10 <= 1) {
        param0->unk_00 = 54;
    } else {
        param0->unk_00 = 43;
    }

    return 1;
}

static int ov101_021D2A44(Overlay101State *param0)
{
    param0->unk_10--;
    GF_ASSERT(param0->unk_10 == 0);

    if ((param0->unk_2C == 1) && (param0->unk_24 == 0)) {
        ov101_021D4798(param0, 8);
        param0->unk_00 = 58;
        return 0;
    }

    param0->unk_00 = 55;
    return 1;
}

static int ov101_021D2A78(Overlay101State *param0)
{
    SlotsMinigame_RandUnderflowedByWeight v0;

    SlotsMingame_ReduceProbability_44FC(param0);
    v0 = SlotsMinigame_IterateOverThresholdsToFindUnderflow(param0);

    if (param0->unk_24 == 1) {
        v0 = SLOTSMINIGAME_NO_UNDERFLOW;
    }

    if (v0 == SLOTSMINIGAME_NO_UNDERFLOW) {
        ov101_021D4798(param0, 5);
        param0->unk_00 = 56;
        return 0;
    }

    if (v0 == SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1) {
        ov101_021D4798(param0, 12);
        param0->unk_00 = 57;
        return 0;
    }

    Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
    param0->unk_00 = 42;
    return 0;
}

static int ov101_021D2AC8(Overlay101State *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

static int ov101_021D2AE0(Overlay101State *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    param0->unk_00 = 42;
    return 1;
}

static int ov101_021D2AF8(Overlay101State *param0)
{
    if (ov101_021D47AC(param0) == 0) {
        return 0;
    }

    if (param0->unk_1C > param0->unk_20) {
        param0->unk_20 = param0->unk_1C;
    }

    SlotsMinigame_SoundSequence_StartChange(param0, BGM_FIELD);
    ov101_021D53D4(param0);
    param0->unk_00 = 0;

    return 1;
}

static int ov101_021D2B28(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 0);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B3C(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 2);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B50(Overlay101State *param0)
{
    SlotsMinigame_DrawMessageBox(param0, 1);
    param0->unk_00 = 62;
    return 0;
}

static int ov101_021D2B64(Overlay101State *param0)
{
    if (ov101_021D55F8(PAD_BUTTON_A | PAD_BUTTON_B)) {
        SlotsMinigame_FreeMessageBox(param0);
        param0->unk_00 = param0->unk_04;
    }

    return 0;
}

static int ov101_021D2B80(Overlay101State *param0)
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
    ov101_021D2B80
};

static void ov101_021D2B8C(Overlay101State *param0)
{
    u32 v0 = 0;
    UnkStruct_ov101_021D2D88 *v1 = param0->unk_B4;

    do {
        v1->unk_00 = 0;
        v1->unk_10 = v0;
        v1->unk_20 = param0;
        v1->unk_1C = SysTask_Start(ov101_021D2C10, &param0->unk_B4[v0], 129 + v0);
        v1++;
        v0++;
    } while (v0 < 3);
}

static void ov101_021D2BC0(Overlay101State *param0)
{
    u32 v0 = 0;

    do {
        SysTask_Done(param0->unk_B4[v0].unk_1C);
        v0++;
    } while (v0 < 3);
}

static void ov101_021D2BDC(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1)
{
    param0->unk_B4[param1].unk_00 = 1;
    param0->unk_B4[param1].unk_04 = 1;
}

static void ov101_021D2BF4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1)
{
    param0->unk_B4[param1].unk_00 = 2;
}

static int ov101_021D2C04(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1)
{
    return param0->unk_B4[param1].unk_04;
}

static void ov101_021D2C10(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D2D88 *v0 = param1;
    Overlay101State *v1 = v0->unk_20;

    while (Unk_ov101_021D86C4[v0->unk_00](v0, v1) == 1) {
        (void)0;
    }
}

static int ov101_021D2C30(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    return 0;
}

static int ov101_021D2C34(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    ov101_021D3FE8(param1, param0->unk_10, param1->unk_8C);
    return 0;
}

static int ov101_021D2C4C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    param0->unk_00++;
    param0->unk_14 = 0;
    param0->unk_18 = 0;

    if (param1->unk_30 == 1) {
        if (param1->unk_08 == 0) {
            if (ov101_021D2D88(param0, param1) == 0) {
                ov101_021D3780(param0, param1);
                param1->unk_30 = 0;
            }
        } else {
            if (ov101_021D2DC0(param0, param1) == 0) {
                ov101_021D3830(param0, param1);
                param1->unk_30 = 0;
            }
        }
    } else {
        if (param1->unk_08 == 0) {
            ov101_021D3780(param0, param1);
        } else {
            ov101_021D3830(param0, param1);
        }
    }

    return 1;
}

static int ov101_021D2CA8(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    fx32 v0, v1;
    int v2 = param0->unk_10;
    int v3 = 0;

    v0 = param1->unk_90[v2] % (FX32_ONE * 32);

    if (v0) {
        v3 = 1;
        v1 = param1->unk_8C;

        if (v0 < v1) {
            v1 = v0;
        }

        v0 = ov101_021D4024(param1, v2, v1);
    } else if (param0->unk_18) {
        v3 = 1;
        param0->unk_18--;
        ov101_021D3FE8(param1, v2, param1->unk_8C);
        v0 = param1->unk_90[v2] % (FX32_ONE * 32);
    }

    if ((v0 == 0) && (param0->unk_18 == 0)) {
        fx32 v4[5] = { (FX32_ONE * 4), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 8), (FX32_ONE * 16) };
        s32 v5 = param0->unk_18;

        if (v5 > 4) {
            v5 = 4;
        }

        param0->unk_08 = v4[v5];
        param0->unk_0C = 0;
        param0->unk_00++;

        if (v3 == 0) {
            return 1;
        }
    }

    return 0;
}

static int ov101_021D2D50(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    int v0 = param0->unk_10;

    param1->unk_9C[v0] = param0->unk_08;
    param0->unk_08 = -param0->unk_08;
    param0->unk_0C++;

    if ((param0->unk_0C & 0x1) == 0) {
        param0->unk_08 >>= 2;
    }

    if (param0->unk_08 == 0) {
        param0->unk_00 = 0;
        param0->unk_04 = 0;
        param1->unk_9C[v0] = 0;
    }

    return 0;
}

static int (*const Unk_ov101_021D86C4[5])(UnkStruct_ov101_021D2D88 *, Overlay101State *) = {
    ov101_021D2C30,
    ov101_021D2C34,
    ov101_021D2C4C,
    ov101_021D2CA8,
    ov101_021D2D50,
};

static int ov101_021D2D88(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    if (param1->unk_74 == 0) {
        return 0;
    }

    switch (param0->unk_10) {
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
    if (param1->unk_74 == 0) {
        return 0;
    }

    {
        UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);
        return ov101_021D3738(param0, param1, v0);
    }
}

static int ov101_021D2DE0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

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
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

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
    UnkEnum_ov101_021D9688 v0 = ov101_021D5618(param1->unk_74);

    if (v0 == 6) {
        return 0;
    }

    if (ov101_021D38FC(param0, param1) == 1) {
        return ov101_021D32EC(param0, param1, v0);
    }

    return ov101_021D3394(param0, param1, v0);
}

static int ov101_021D2E94(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4;
    int v5 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (ov101_021D55D4(param1, v5, v0) == param2) {
            for (v1 = 0; (v0 + v1) <= 3; v1++) {
                if (ov101_021D3B34(param1, v1, param2) == 1) {
                    param0->unk_14 = v0 + v1;
                    param0->unk_18 = v1;
                    return 1;
                }
            }
        }
    }

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    v4 = (int)param1->unk_A8[0];

    for (v0 = 1; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v5, 1 - v0) == param2) {
            for (v1 = 0; v1 < 3; v1++) {
                if (ov101_021D3B34(param1, v0 + v1, param2) == 1) {
                    if (v1 == 0) {
                        v3 = v4 % 4;

                        if ((v3 == 0) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    } else if (v1 == 1) {
                        v3 = v4 % 6;

                        if ((v3 < 2) && (ov101_021D3B34(param1, v0 + 2, param2) == 1)) {
                            param0->unk_14 = 3;
                            param0->unk_18 = v0 + 2;
                            return 1;
                        }
                    }

                    param0->unk_14 = 1 + v1;
                    param0->unk_18 = v0 + v1;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D2FAC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4, v5;
    int v6 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v2, &v3, &v4) == 0) {
        return 0;
    }

    if (ov101_021D3B34(param1, 0, param2) == 1) {
        if (ov101_021D55D4(param1, v6, v2) == param2) {
            param0->unk_14 = v2;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v3 != 0) && (ov101_021D55D4(param1, v6, v3) == param2)) {
            param0->unk_14 = v3;
            param0->unk_18 = 0;
            return 1;
        }

        if ((v4 != 0) && (ov101_021D55D4(param1, v6, v4) == param2)) {
            param0->unk_14 = v4;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v5 = 4;

    if (param1->unk_70 == 1) {
        v5 = 21;
    }

    if (v3 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v5; v0++) {
            if (v0 & 0x1) {
                if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }
            } else {
                if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v3;
                        param0->unk_18 = v0;
                        return 1;
                    }
                }

                if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                    if (ov101_021D3B34(param1, v0, param2) == 1) {
                        param0->unk_14 = v2;
                        param0->unk_18 = v0;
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
            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else if (v7 == 1) {
            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            if (ov101_021D55D4(param1, v6, v4 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v2 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v2;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            if (ov101_021D55D4(param1, v6, v3 - v0) == param2) {
                if (ov101_021D3B34(param1, v0, param2) == 1) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }
    }

    return 0;
}

static int ov101_021D32EC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    for (v0 = 1; v0 <= 3; v0++) {
        if (ov101_021D55D4(param1, v3, v0) == param2) {
            param0->unk_14 = v0;
            param0->unk_18 = 0;
            return 1;
        }
    }

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    for (v0 = 1; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v3, 1 - v0) == param2) {
            v1 = v0 % 4;

            if (v1 == 1) {
                param0->unk_14 = 3;
                param0->unk_18 = v0 + 2;
                return 1;
            }

            if ((v1 == 2) || (v1 == 3)) {
                param0->unk_14 = 2;
                param0->unk_18 = v0 + 1;
                return 1;
            }

            param0->unk_14 = 1;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

static int ov101_021D3394(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2, v3, v4, v5, v6 = 4, v7 = param0->unk_10;

    if (ov101_021D394C(param0, param1, &v3, &v4, &v5) == 0) {
        return 0;
    }

    if (ov101_021D55D4(param1, v7, v3) == param2) {
        param0->unk_14 = v3;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v4 != 0) && (ov101_021D55D4(param1, v7, v4) == param2)) {
        param0->unk_14 = v4;
        param0->unk_18 = 0;
        return 1;
    }

    if ((v5 != 0) && (ov101_021D55D4(param1, v7, v5) == param2)) {
        param0->unk_14 = v5;
        param0->unk_18 = 0;
        return 1;
    }

    v6 = 4;

    if (param1->unk_70 == 1) {
        v6 = 21;
    }

    if (v4 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        return 0;
    }

    v2 = (int)param1->unk_A8[v7];

    if (v5 == 0) {
        if (v2 & 0x1) {
            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        } else {
            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                    param0->unk_14 = v4;
                    param0->unk_18 = v0;
                    return 1;
                }
            }

            for (v0 = 1; v0 <= v6; v0++) {
                if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                    param0->unk_14 = v3;
                    param0->unk_18 = v0;
                    return 1;
                }
            }
        }

        return 0;
    }

    v2 %= 3;

    if (v2 == 0) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else if (v2 == 1) {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }
    } else {
        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v5 - v0) == param2) {
                param0->unk_14 = v5;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v3 - v0) == param2) {
                param0->unk_14 = v3;
                param0->unk_18 = v0;
                return 1;
            }
        }

        for (v0 = 1; v0 <= v6; v0++) {
            if (ov101_021D55D4(param1, v7, v4 - v0) == param2) {
                param0->unk_14 = v4;
                param0->unk_18 = v0;
                return 1;
            }
        }
    }

    return 0;
}

static int ov101_021D3738(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, UnkEnum_ov101_021D9688 param2)
{
    int v0, v1, v2;
    int v3 = param0->unk_10;

    v2 = 4;

    if (param1->unk_70 == 1) {
        v2 = 21;
    }

    for (v0 = 0; v0 <= v2; v0++) {
        if (ov101_021D55D4(param1, v3, 2 - v0) == param2) {
            param0->unk_14 = 2;
            param0->unk_18 = v0;
            return 1;
        }
    }

    return 0;
}

static void ov101_021D3780(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    int v0, v1;

    v1 = ov101_021D38E4(param1);

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3AF0(param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3B50(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3C9C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);

        break;
    case 2:
        for (v0 = 1; v0 <= 21; v0++) {
            if (ov101_021D3DD4(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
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

    if ((param0->unk_10 != 0) && (v1 < 2)) {
        return;
    }

    if ((param0->unk_10 == 0) && (v1 < 2)) {
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D55D4(param1, 0, 2 - v0) != 3) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
    }

    switch (param0->unk_10) {
    case 0:
        for (v0 = 0; v0 < 21; v0++) {
            if (ov101_021D3F0C(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 1:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3F58(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
                return;
            }
        }

        GF_ASSERT(FALSE);
        return;
    case 2:
        for (v0 = 0; v0 <= 21; v0++) {
            if (ov101_021D3FA0(param0, param1, v0) == 0) {
                param0->unk_18 = v0;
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
        if (param0->unk_7C[v0] != 1) {
            v1++;
        }

        v0++;
    } while (v0 < 3);

    return v1;
}

static int ov101_021D38FC(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1)
{
    switch (param0->unk_10) {
    case 0:
        if ((param1->unk_7C[1] != 1) || (param1->unk_7C[2] != 1)) {
            return 0;
        }

        break;
    case 1:
        if ((param1->unk_7C[0] != 1) || (param1->unk_7C[2] != 1)) {
            return 0;
        }

        break;
    case 2:
        if ((param1->unk_7C[0] != 1) || (param1->unk_7C[1] != 1)) {
            return 0;
        }

        break;
    }

    return 1;
}

static int ov101_021D394C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int *param2, int *param3, int *param4)
{
    UnkEnum_ov101_021D394C v0 = param1->unk_7C[0];
    UnkEnum_ov101_021D394C v1 = param1->unk_7C[1];
    UnkEnum_ov101_021D394C v2 = param1->unk_7C[2];
    UnkStruct_ov101_021D2D88 *v3 = &param1->unk_B4[0];
    UnkStruct_ov101_021D2D88 *v4 = &param1->unk_B4[1];
    UnkStruct_ov101_021D2D88 *v5 = &param1->unk_B4[2];
    int v6 = v3->unk_14;
    int v7 = v4->unk_14;
    int v8 = v5->unk_14;

    *param2 = 0;
    *param3 = 0;
    *param4 = 0;

    switch (param0->unk_10) {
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
    u32 v0 = ov101_021D55D4(param0, 0, 1 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = ov101_021D55D4(param0, 0, 2 - param1);

    if (v0 == 3) {
        return 1;
    }

    v0 = ov101_021D55D4(param0, 0, 3 - param1);

    if (v0 == 3) {
        return 1;
    }

    return 0;
}

static int ov101_021D3B34(Overlay101State *param0, int param1, UnkEnum_ov101_021D9688 param2)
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
    int v3 = param1->unk_B4[1].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - param2);
    v1 = ov101_021D55D4(param1, 1, 1 - v3);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - param2);
    v1 = ov101_021D55D4(param1, 1, 3 - v3);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return 1;
    }

    return 0;
}

static int ov101_021D3C9C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 1 - param2);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 3 - param2);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 3 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 1 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3DD4(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[1].unk_18;

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 1 - v4);
    v2 = ov101_021D55D4(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 3 - v4);
    v2 = ov101_021D55D4(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 1 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 3 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    v0 = ov101_021D55D4(param1, 0, 3 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 1 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F0C(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[1].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - param2);
    v1 = ov101_021D55D4(param1, 1, 2 - v3);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == 3) || (v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3F58(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[2].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - param2);
    v2 = ov101_021D55D4(param1, 2, 2 - v4);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static int ov101_021D3FA0(UnkStruct_ov101_021D2D88 *param0, Overlay101State *param1, int param2)
{
    u32 v0, v1, v2;
    int v3 = param1->unk_B4[0].unk_18;
    int v4 = param1->unk_B4[1].unk_18;

    v0 = ov101_021D55D4(param1, 0, 2 - v3);
    v1 = ov101_021D55D4(param1, 1, 2 - v4);
    v2 = ov101_021D55D4(param1, 2, 2 - param2);

    if ((v0 == v1) && (v0 == v2)) {
        return 1;
    }

    return 0;
}

static void ov101_021D3FE8(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2)
{
    param0->unk_90[param1] += param2;
    param0->unk_90[param1] %= (FX32_ONE * (21 * 32));
    param0->unk_A8[param1] = 21 - (((param0->unk_90[param1]) / FX32_ONE) / 32);
}

static fx32 ov101_021D4024(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, fx32 param2)
{
    fx32 v0;

    v0 = param0->unk_90[param1] % (FX32_ONE * 32);

    if (v0) {
        if (v0 < param2) {
            param2 = v0;
        }

        ov101_021D3FE8(param0, param1, param2);
        v0 = param0->unk_90[param1] % (FX32_ONE * 32);
    }

    return v0;
}

static u32 LCRNG_RangeMod100(Overlay101State *param0)
{
	REC_LOG1(param0);
    u32 v0 = ((u32)LCRNG_Next()) % 100;
	RET_LOG1(v2);
    return v0;
}

static int SlotsMinigame_StopHereOrReduceRandByWeight(u32 weight, u32 *randPointer) //Some sort of countdown function maybe?
{
	REC_LOG2(weight,*param2);
    u32 v0 = *randPointer;

    (*randPointer) -= weight; //Subtract weight from value stored at Param1

    if ((int)(*randPointer) < 0) { //Underflow check?
        (*randPointer) = 0; // Set value at randPointer to 0 if an underflow occurred.
    }

    if (v0 < weight) { //If original value is less than decrease magnitude, return 1.
		RET_LOG1(1);
        return 1;
    }
	RET_LOG1(0);
    return 0; //Else, return 0?
}

static int IsSlotMachineLookupValueGreaterThanLCRNG(Overlay101State *param0)
{
	REC_LOG1(param0);
    u32 v0 = LCRNG_RangeMod100(param0);
    u32 v1 = SlotMachineLookupTable[param0->slotMachineVariant];

    if (v1 > v0) {
		RET_LOG1(1);
        return 1;
    }

	RET_LOG1(0);
    return 0;
}

static int SlotsMinigame_SetBitFlagFromLCRNG(Overlay101State *overlayState)
{
	REC_LOG1(overlayState);
    overlayState->unk_74 = 0;

    if (IsSlotMachineLookupValueGreaterThanLCRNG(overlayState) == 1) {
        u32 rand_u32 = LCRNG_RangeMod100(overlayState); //Decreased by the weights in Const_u16x2x4x6
        const Struct_u16x2x4 *v1 = &Const_u16x2x4x6[overlayState->slotMachineVariant];

        overlayState->unk_470++;

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_00.unk_00, &rand_u32)) {
            overlayState->unk_74 |= (1 << 3); //Set bit 3
            overlayState->unk_4A0++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_00.unk_02, &rand_u32)) {
            overlayState->unk_74 |= (1 << 2); //Set bit 2
            overlayState->unk_49C++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_04.unk_00, &rand_u32)) {
            overlayState->unk_74 |= (1 << 7); //Set bit 7
            overlayState->unk_4B0++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_04.unk_02, &rand_u32)) {
            overlayState->unk_74 |= (1 << 6); //Set bit 6
            overlayState->unk_4AC++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_08.unk_00, &rand_u32)) {
            overlayState->unk_74 |= (1 << 5); //Set bit 5
            overlayState->unk_4A8++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_08.unk_02, &rand_u32)) {
            overlayState->unk_74 |= (1 << 4); //Set bit 4
            overlayState->unk_4A4++;
            return 1;
        }

        if (SlotsMinigame_StopHereOrReduceRandByWeight(v1->unk_0C.unk_00, &rand_u32)) {
            overlayState->unk_74 |= (1 << 1); //Set bit 1
            overlayState->unk_498++;
            return 1;
        }

        overlayState->unk_74 |= (1 << 0); //Set bit 0
        overlayState->unk_494++;

        return 1;
    }

    return 0;
}

static int SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold(Overlay101State *overlayState)
{
    u32 v0 = LCRNG_RangeMod100(overlayState);
    u32 v1 = Const_5_80_1_70[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

static void SlotsMinigame_Increment_478_47C_480_OrCrash(Overlay101State *overlayState)
{
    int v0;
    u32 v1 = LCRNG_RangeMod100(overlayState);
    const SlotsMinigame_5To50x7x4 *v2 = SlotsMinigame_5To50x7x4x6x6[overlayState->slotMachineVariant];

    for (v0 = 0; v0 < UnkEnum_ov101_021D9934_06; v0++) { // [0,6)
        if (SlotsMinigame_StopHereOrReduceRandByWeight(v2[v0].probability5To50, &v1) == 1) { // if any of the probability5To50 cause an underflow
            overlayState->unk_50 = v2[v0].enum0To6;
            overlayState->unk_4C = v2[v0].enum0To3;
            overlayState->chance_50_70_90 = SlotsMinigame_50_70_90_Twice[overlayState->unk_50];

            switch (overlayState->unk_4C) {
            case UnkEnum_ov101_021D9934_1_00:
                overlayState->unk_478++;
                break;
            case UnkEnum_ov101_021D9934_1_01:
                overlayState->unk_47C++;
                break;
            case UnkEnum_ov101_021D9934_1_02:
                overlayState->unk_480++;
                break;
            }

            return;
        }
    } // Crashes if none of the probabilities underflow?

    v0--; // Set it back to 5

    overlayState->unk_50 = v2[v0].enum0To6;
    overlayState->unk_4C = v2[v0].enum0To3;
    overlayState->chance_50_70_90 = SlotsMinigame_50_70_90_Twice[overlayState->unk_50];

    GF_ASSERT(FALSE); // Error condition?
}

static void SlotsMinigame_Increment_488_484_48C_OrCrash(Overlay101State *param0)
{
    u32 v0 = 0, v1 = LCRNG_RangeMod100(param0);
    const UnkStruct_ov101_021D9784 *v2 = Const_SlotsMinigame_6x3x3[param0->slotMachineVariant][param0->unk_4C];

    do {
        if (SlotsMinigame_StopHereOrReduceRandByWeight(v2[v0].unk_00, &v1) == 1) {
            param0->overlay101AnimationManager.enum0To3v6764 = v2[v0].unk_04; // v0=0

            switch (param0->overlay101AnimationManager.enum0To3v6764) {
            case UnkEnum_ov101_021D6764_00:
                param0->unk_488++;
                break;
            case UnkEnum_ov101_021D6764_01:
                param0->unk_484++;
                break;
            case UnkEnum_ov101_021D6764_02:
                param0->unk_48C++;
                break;
            }

            return;
        }

        v0++;
    } while (v0 < UnkEnum_ov101_021D6764_03);

    param0->overlay101AnimationManager.enum0To3v6764 = UnkEnum_ov101_021D6764_01;
    GF_ASSERT(FALSE);
}

static int SlotsMinigame_VariantDetermined_LowThreshold_LCRNGCheck(Overlay101State *overlayState)
{
    u32 v0 = Const_SlotsMinigame_25_25_30_30_35_35[overlayState->slotMachineVariant];
    u32 v1 = LCRNG_RangeMod100(overlayState);

    if (v1 < v0) { // If LCRNG [0,100) less than [25,35]
        return 1;
    }

    return 0;
}

static void SlotsMinigame_ResetBitFlag(Overlay101State *overlayState)
{
    u32 v0;
    const u32 *v1 = Const_SlotsMinigame_9628_6x5_15_30_50[overlayState->slotMachineVariant]; // Effectively useless as all 6 variants if the same set of values: { 5, 15, 30, 50 }
    u32 v2 = LCRNG_RangeMod100(overlayState);

    overlayState->unk_74 = 0; // 0s bitflag

    if (SlotsMinigame_VariantDetermined_LowThreshold_LCRNGCheck(overlayState) == 0) { // LCRNG !< 25|30|35
        overlayState->unk_474++;

        switch (overlayState->unk_50) {
        case UnkEnum_ov101_021D9934_00:
        case UnkEnum_ov101_021D9934_01:
        case UnkEnum_ov101_021D9934_02:
            overlayState->unk_74 |= (1 << 9); // If variant < 3, set bit 9
            overlayState->unk_4B8++;
            return;
        case UnkEnum_ov101_021D9934_03:
        case UnkEnum_ov101_021D9934_04:
        case UnkEnum_ov101_021D9934_05:
            overlayState->unk_74 |= (1 << 8); // Else, set bit 8
            overlayState->unk_4B4++;
            return;
        }

        GF_ASSERT(FALSE);
        overlayState->unk_74 |= (1 << 9);
        return;
    }

    if (SlotsMinigame_StopHereOrReduceRandByWeight(v1[0], &v2) == 1) {
        overlayState->unk_74 |= (1 << 2); // Set bit 2 if subtracting by 5 causes an underflow.
        overlayState->unk_49C++;
        return;
    }

    if (SlotsMinigame_StopHereOrReduceRandByWeight(v1[1], &v2) == 1) {
        overlayState->unk_74 |= (1 << 6); // Set bit 6 if subtracting by 15 causes an underflow.
        overlayState->unk_4AC++;
        return;
    }

    if (SlotsMinigame_StopHereOrReduceRandByWeight(v1[1], &v2) == 1) {
        overlayState->unk_74 |= (1 << 4); // Set bit 4 if subtracting by 15 causes an underflow.

        overlayState->unk_4A4++;
        return;
    }

    overlayState->unk_74 = (1 << 0); // Set bit 0 if subtracting 35 still hasn't caused an underflow.
    overlayState->unk_494++;
}

static int SlotsMinigame_LCRNGLessThan_1_3_5(Overlay101State *overlayState)
{
    u32 v0 = LCRNG_RangeMod100(overlayState);
    u32 v1 = Const_SlotsMinigame_1_1_3_3_5_5[overlayState->slotMachineVariant];

    if (v0 < v1) { // < 3|5|7
        return 1;
    }

    return 0;
}

static int SlotsMinigame_LCRNGLessThan_3_5_7(Overlay101State *overlayState)
{
    u32 v0 = LCRNG_RangeMod100(overlayState);
    u32 v1 = Const_SlotsMinigame_3_3_5_5_7_7[overlayState->slotMachineVariant];

    if (v0 < v1) {
        return 1;
    }

    return 0;
}

static int SlotsMinigame_Chance_50_70_90(Overlay101State *overlayState)
{
    u32 v0 = overlayState->chance_50_70_90;
    u32 v1 = LCRNG_RangeMod100(overlayState);

    if (v1 < v0) {
        return 1;
    }

    return 0;
}

static void SlotsMingame_ReduceProbability_44FC(Overlay101State *overlayState)
{
    u32 prob_50_70_90 = overlayState->chance_50_70_90;
    u32 rand = LCRNG_RangeMod100(overlayState);
    const u32 *weight_pair = Const_SlotsMinigame_6x2xu32_5To25[overlayState->slotMachineVariant];

    if (overlayState->unk_28 == 2) {
        prob_50_70_90 -= 10;
    } else {
        if (SlotsMinigame_StopHereOrReduceRandByWeight(weight_pair[0], &rand) == 1) {
            prob_50_70_90 -= 10;
        } else if (SlotsMinigame_StopHereOrReduceRandByWeight(weight_pair[1], &rand) == 1) {
            prob_50_70_90 -= 5;
        }
    }

    if ((int)prob_50_70_90 < 0) {
        prob_50_70_90 = 0; // Check underflow, should never happen
    }

    overlayState->chance_50_70_90 = prob_50_70_90;
}

static SlotsMinigame_RandUnderflowedByWeight SlotsMinigame_IterateOverThresholdsToFindUnderflow(Overlay101State *overlayState)
{
    int prob_enum_index;
    u32 current_prob = overlayState->chance_50_70_90;
    u32 rand = LCRNG_RangeMod100(overlayState);
    const SlotsMinigame_ProbEnum_ProbVec3D *v3 = Const_SlotsMinigame_ProbTable_Variant_xProbabilityEnumx4[overlayState->slotMachineVariant];

    for (prob_enum_index = 0; prob_enum_index < SLOTSMINIGAME_PROBABILITY_COUNT; prob_enum_index++) {
        if (current_prob >= v3[prob_enum_index].cutoffThreshold) {
            if (SlotsMinigame_StopHereOrReduceRandByWeight(v3[prob_enum_index].weight1, &rand) == 1) {
                return SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1;
            }

            if (SlotsMinigame_StopHereOrReduceRandByWeight(v3[prob_enum_index].weight2, &rand) == 1) {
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
    overlayState->randOf6 = LCRNG_Next() % 6;
}

static void SlotsMinigame_PlayTask_StartTask(Overlay101State *overlayState)
{
	REC_LOG1(overlayState);
    SlotsMinigame_Play_TaskArgs *v0 = &overlayState->unk_120;

    v0->state = 0;
    v0->unk_04 = 0;
    v0->overlayState = overlayState;
    v0->task = SysTask_Start(SlotsMinigame_Play_TaskCallback, v0, 138);
	RET_LOG0();
}

static void ov101_021D45E8(Overlay101State *param0)
{
    SysTask_Done(param0->unk_120.task);
}

static void ov101_021D45F8(Overlay101State *param0)
{
    param0->unk_120.unk_04 = 0;
    param0->unk_120.unk_08 = 0;
    param0->unk_120.state = 1;
}

static int ov101_021D460C(Overlay101State *param0)
{
    return param0->unk_120.unk_04;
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
        if (ov101_021D55F8(PAD_BUTTON_X) || (v2->unk_64 == 0)) {
            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);
            v2->coins += v2->unk_64;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            if (v2->unk_08 == 1) {
                v2->unk_14 += v2->unk_64;
            }

            v2->unk_64 = 0;

            if (v1->overworldAnimationManager1 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager1);
                v1->overworldAnimationManager1 = NULL;
            }

            if (v1->overworldAnimationManager2 != NULL) {
                OverworldAnimManager_Finish(v1->overworldAnimationManager2);
                v1->overworldAnimationManager2 = NULL;
            }

            v1->unk_04 = 1;
            v1->state = 0;

            return;
        }

        v0 = 0x3;

        if (gSystem.heldKeys & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y)) {
            v0 = 0x1;
        }

        v1->unk_08++;

        if ((v1->unk_08 & v0) == 0) {
            v2->unk_64--;
            v2->coins++;

            if (v2->coins >= 50000) {
                v2->coins = 50000;
            }

            Sound_PlayEffect(SEQ_SE_DP_DENSI16_sseq);

            if (v2->unk_08 == 1) {
                v2->unk_14++;
            }
        }
    }
}

static void SlotsMinigame_PlayTask_InitAnimationManagers(SlotsMinigame_Play_TaskArgs *taskArgs)
{
    int v0;
    Overlay101State *v1 = taskArgs->overlayState;
    u32 v2 = v1->unk_48;

    GF_ASSERT(v2 != 0);

    for (v0 = 0; v0 < UnkEnum_ov101_021D4F58_05; v0++, v2 >>= 1) {
        if (v2 & 0x1) { // bit 1 of unk_48
            if (taskArgs->overworldAnimationManager1 == NULL) {
                taskArgs->overworldAnimationManager1 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->unk_64);
            } else if (taskArgs->overworldAnimationManager2 == NULL) {
                taskArgs->overworldAnimationManager2 = SlotsMinigame_PlayTask_InitOverworldAnimationManager(v1, v0, v1->unk_64);
            } else {
                GF_ASSERT(FALSE);
            }
        }
    }
}

static void ov101_021D4764(Overlay101State *param0)
{
	REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->overlay101AnimationManager;

    v0->unk_00 = 0;
    v0->unk_04 = 0;
    v0->overlayState = param0;
    v0->task = SysTask_Start(ov101_021D4824, v0, 132);
	RET_LOG0();
}

static void ov101_021D4788(Overlay101State *param0)
{
	REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->overlay101AnimationManager;
    SysTask_Done(v0->task);
	RET_LOG0();
}

static void ov101_021D4798(Overlay101State *param0, u32 param1)
{
	REC_LOG2(param0,param1);
    Overlay101_AnimationManager *v0 = &param0->overlay101AnimationManager;

    v0->unk_00 = param1;
    v0->unk_04 = 0;
    v0->unk_08 = 0;
    v0->unk_10 = 0;
	RET_LOG0();
}

static int ov101_021D47AC(Overlay101State *param0)
{
	REC_LOG1(param0);
    Overlay101_AnimationManager *v0 = &param0->overlay101AnimationManager;
	RET_LOG1(v0->unk_08);
    return v0->unk_08;
}

static void ov101_021D47B4(Overlay101State *param0)
{
	REC_LOG1(param0);
    param0->overlay101AnimationManager.unk_0C = 0;
    param0->overlay101AnimationManager.unk_38 = ov101_021D7228(param0);
    param0->overlay101AnimationManager.unk_3C = ov101_021D73B4(param0);
    param0->overlay101AnimationManager.unk_40 = ov101_021D7550(param0);
    param0->overlay101AnimationManager.unk_44 = ov101_021D76B4(param0);
	RET_LOG0();
}

static void ov101_021D47F0(Overlay101State *param0)
{
	REC_LOG1(param0);
    param0->overlay101AnimationManager.unk_0C = 1;

    OverworldAnimManager_Finish(param0->overlay101AnimationManager.unk_38);
    OverworldAnimManager_Finish(param0->overlay101AnimationManager.unk_3C);
    OverworldAnimManager_Finish(param0->overlay101AnimationManager.unk_40);
    OverworldAnimManager_Finish(param0->overlay101AnimationManager.unk_44);
	RET_LOG0();
}

static void ov101_021D4824(SysTask *param0, void *param1)
{
	REC_LOG2(param0,param1);
    int v0;
    Overlay101_AnimationManager *v1 = param1;

    int (*const *v2)(Overlay101_AnimationManager *);

    do {
        v2 = SlotsMinigame_PointerToPointerToAnimationFunction[v1->unk_00];
        v0 = v2[v1->unk_04](v1);
    } while (v0 == 1);
	RET_LOG0();
}

static int ov101_021D4844(Overlay101_AnimationManager *param0)
{
	REC_LOG1(param0);
    param0->unk_28 = ov101_021D5D58(param0->overlayState, param0->unk_18);
    param0->unk_04++;

	RET_LOG1(0);
    return 0;
}

static int ov101_021D485C(Overlay101_AnimationManager *param0)
{
	REC_LOG1(param0);
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_01);
    param0->unk_04++;

	RET_LOG1(0);
    return 0;
}

static int ov101_021D4880(Overlay101_AnimationManager *param0)
{
	REC_LOG1(param0);
    if (ov101_021D5DC4(param0->unk_28) == 0) {
        return 0;
    }

    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_05);
    param0->unk_08 = 1;
    param0->unk_04++;

	RET_LOG1(0);
    return 0;
}

static int ov101_021D48A8(Overlay101_AnimationManager *param0)
{
	REC_LOG1(param0);
	RET_LOG1(0);
    return 0;
}

static int (*const Unk_ov101_021D8648[])(Overlay101_AnimationManager *) = {
    ov101_021D48A8,
};

static int (*const Unk_ov101_021D8690[])(Overlay101_AnimationManager *) = {
    ov101_021D4844,
    ov101_021D485C,
    ov101_021D4880,
    ov101_021D48A8,
};

static int ov101_021D48AC(Overlay101_AnimationManager *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
    param0->unk_04++;
    return 0;
}

static int ov101_021D48C4(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8678[])(Overlay101_AnimationManager *work) = {
    ov101_021D48AC,
    ov101_021D48C4,
    ov101_021D48A8,
};

static int ov101_021D48E8(Overlay101_AnimationManager *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4900(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->overlayState);
        param0->unk_30 = SlotsMinigame_InitAnimationListManager(param0->overlayState, param0->enum0To3v6764);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D492C(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4954(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8714[])(Overlay101_AnimationManager *) = {
    ov101_021D48E8,
    ov101_021D4900,
    ov101_021D492C,
    ov101_021D4954,
    ov101_021D48A8,
};

static int ov101_021D4978(Overlay101_AnimationManager *param0)
{
    param0->unk_2C = ov101_021D6484(param0->overlayState);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4998(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_30);
        OverworldAnimManager_Finish(param0->unk_2C);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D49CC(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D49EC(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D86EC[])(Overlay101_AnimationManager *) = {
    ov101_021D4978,
    ov101_021D4998,
    ov101_021D49CC,
    ov101_021D49EC,
    ov101_021D48A8,
};

static int ov101_021D4A10(Overlay101_AnimationManager *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_34 = ov101_021D6DF0(param0->overlayState);
    param0->unk_10 = 0;
    param0->unk_04++;
    return 0;
}

static int ov101_021D4A30(Overlay101_AnimationManager *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 48) {
        param0->unk_10 = 0;
        param0->unk_04++;
        Sound_PlayPokemonCry(SPECIES_CLEFAIRY, 0);
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_04);
    }

    return 0;
}

static int ov101_021D4A5C(Overlay101_AnimationManager *param0)
{
    if (ov101_021D6E1C(param0->unk_34) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
        OverworldAnimManager_Finish(param0->unk_34);
        param0->unk_04++;
        param0->unk_10 = 0;
        param0->unk_08 = 1;
    }

    return 0;
}

static int (*const Unk_ov101_021D86A0[])(Overlay101_AnimationManager *) = {
    ov101_021D4A10,
    ov101_021D4A30,
    ov101_021D4A5C,
    ov101_021D48A8,
};

static int ov101_021D4A8C(Overlay101_AnimationManager *param0)
{
    const UnkStruct_ov101_021D87A8 *v0 = &Unk_ov101_021D87A8[param0->overlayState->randOf6];

    param0->unk_04++;
    param0->unk_14 = 0;

    ov101_021D679C(param0->unk_30, v0->unk_0C[param0->unk_14]);

    return 0;
}

static int ov101_021D4AB8(Overlay101_AnimationManager *param0)
{
    int v0, v1 = 0;

    for (v0 = 0; v0 < 3; v0++) {
        if (param0->overlayState->unk_7C[v0] != 1) {
            v1++;
        }
    }

    if ((param0->unk_14 < 2) && (param0->unk_14 != v1)) {
        const UnkStruct_ov101_021D87A8 *v2 = &Unk_ov101_021D87A8[param0->overlayState->randOf6];

        param0->unk_14 = v1;
        ov101_021D679C(param0->unk_30, v2->unk_0C[param0->unk_14]);
    }

    return 0;
}

static int (*const Unk_ov101_021D8684[])(Overlay101_AnimationManager *) = {
    ov101_021D4A8C,
    ov101_021D4AB8,
    ov101_021D48A8,
};

static int ov101_021D4AFC(Overlay101_AnimationManager *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_03);
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D8654[])(Overlay101_AnimationManager *) = {
    ov101_021D4AFC,
    ov101_021D48A8
};

static int ov101_021D4B14(Overlay101_AnimationManager *param0)
{
    ov101_021D47F0(param0->overlayState);
    param0->unk_2C = ov101_021D6484(param0->overlayState);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_04++;
    return 0;
}

static int ov101_021D4B38(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_30);
        OverworldAnimManager_Finish(param0->unk_2C);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4B6C(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        ov101_021D72D4(param0->overlayState);
        ov101_021D7460(param0->overlayState);
        ov101_021D77E4(param0->overlayState, UnkEnum_ov101_021D77E4_00);
        ov101_021D77E4(param0->overlayState, UnkEnum_ov101_021D77E4_01);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4BA0(Overlay101_AnimationManager *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 45) {
        param0->unk_10 = 0;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_04);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4BC4(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        OverworldAnimManager_Finish(param0->unk_28);
        param0->unk_08 = 1;
        param0->unk_04++;
    }

    return 0;
}

static int (*const Unk_ov101_021D8728[])(Overlay101_AnimationManager *) = {
    ov101_021D4B14,
    ov101_021D4B38,
    ov101_021D4B6C,
    ov101_021D4BA0,
    ov101_021D4BC4,
    ov101_021D48A8,
};

static int ov101_021D4BE8(Overlay101_AnimationManager *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_04);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D8664[])(Overlay101_AnimationManager *) = {
    ov101_021D4BE8,
    ov101_021D48A8
};

static int ov101_021D4C04(Overlay101_AnimationManager *param0)
{
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_08);
    param0->unk_08 = 1;
    param0->unk_04++;
    return 0;
}

static int (*const Unk_ov101_021D865C[])(Overlay101_AnimationManager *) = {
    ov101_021D4C04,
    ov101_021D48A8,
};

static int ov101_021D4C20(Overlay101_AnimationManager *param0)
{
    ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_06);
    param0->unk_04++;
    param0->unk_08 = 1;
    return 0;
}

static int (*const Unk_ov101_021D864C[])(Overlay101_AnimationManager *) = {
    ov101_021D4C20,
    ov101_021D48A8
};

static int ov101_021D4C3C(Overlay101_AnimationManager *param0)
{
    param0->unk_2C = ov101_021D6484(param0->overlayState);
    ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_02);
    param0->unk_0C = 1;
    param0->unk_04++;
    return 0;
}

static int ov101_021D4C60(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        OverworldAnimManager_Finish(param0->unk_30);
        ov101_021D5DA4(param0->unk_28, 0);
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_03);
        param0->unk_10 = 0;
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4C98(Overlay101_AnimationManager *param0)
{
    param0->unk_10++;

    if (param0->unk_10 >= 30) {
        param0->unk_10 = 0;
        param0->unk_04++;
        ov101_021D5D90(param0->unk_28, UnkEnum_ov101_021D5D90_02);
    }

    return 0;
}

static int ov101_021D4CBC(Overlay101_AnimationManager *param0)
{
    if (ov101_021D5DC4(param0->unk_28) == 1) {
        param0->unk_2C = ov101_021D6484(param0->overlayState);
        param0->unk_30 = SlotsMinigame_InitAnimationListManager(param0->overlayState, param0->enum0To3v6764);
        param0->unk_0C = 0;
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4CEC(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        ov101_021D679C(param0->unk_30, UnkEnum_ov101_021D679C_01);
        ov101_021D5DA4(param0->unk_28, 1);
        param0->unk_04++;
    }

    return 0;
}

static int ov101_021D4D14(Overlay101_AnimationManager *param0)
{
    if (ov101_021D67B0(param0->unk_30) == 1) {
        OverworldAnimManager_Finish(param0->unk_2C);
        param0->unk_08 = 1;
        param0->unk_04++;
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
    ov101_021D48A8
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
    SlotsMinigame_RawPalletData *v2 = &param0->unk_184;

    v2->overlayState = param0;
    v0 = SlotsMinigame_CopyArchive(param0, 3, 0);

    NNS_G2dGetUnpackedPaletteData(v0, &v1);

    ov101_021D4EA8(v1, 0x1, v2->unk_04);
    ov101_021D4EA8(v1, 0x2, v2->unk_A4[UnkEnum_ov101_021D4F58_00]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0x3, v2->unk_A4[UnkEnum_ov101_021D4F58_02]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0x4, v2->unk_A4[UnkEnum_ov101_021D4F58_04]);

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
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_00]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 75, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_01]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_02]);
    Heap_Free(v0);

    v0 = SlotsMinigame_CopyArchive(param0, 76, 0);
    NNS_G2dGetUnpackedPaletteData(v0, &v1);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_03]);
    ov101_021D4EA8(v1, 0, v2->unk_144[UnkEnum_ov101_021D4F58_04]);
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
    Bg_LoadPalette(param1, param3, PALETTE_SIZE_BYTES, PLTT_OFFSET(param2));
}

static int Unk_ov101_021D9E60[UnkEnum_ov101_021D4F58_05] = {
    0x2,
    0x3,
    0xc,
    0x4,
    0xb,
};

static void ov101_021D4F58(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1)
{
    SlotsMinigame_RawPalletData *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];

    ov101_021D4F40(param0, 1, v1, v0->unk_A4[param1]);
}

static void ov101_021D4F78(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1)
{
    SlotsMinigame_RawPalletData *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 10, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FB8(Overlay101State *param0, SlotsMinigame_Play_1_0_Enum param1)
{
    SlotsMinigame_RawPalletData *v0 = &param0->unk_184;
    int v1 = Unk_ov101_021D9E60[param1];
    const u16 *v2 = v0->unk_A4[param1];
    const u16 *v3 = v0->unk_144[param1];
    u16 *v4 = v0->unk_1E4[param1];

    ov101_021D4F18(v2, v3, 12, v4);
    ov101_021D4F40(param0, 1, v1, v4);
}

static void ov101_021D4FF8(Overlay101State *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F58(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

static void ov101_021D5010(Overlay101State *param0)
{
    int v0 = UnkEnum_ov101_021D4F58_00;

    do {
        ov101_021D4F78(param0, v0);
        v0++;
    } while (v0 < UnkEnum_ov101_021D4F58_05);
}

static const OverworldAnimManagerFuncs Unk_ov101_021D86B0;

static OverworldAnimManager *SlotsMinigame_PlayTask_InitOverworldAnimationManager(Overlay101State *overlayState, SlotsMinigame_Play_1_0_Enum play_1_0_state, u32 param2)
{
    OverworldAnimManager *v0;
    VecFx32 v1 = { 0, 0, 0 };
    SlotsMinigame_PlayTask_AnimationManager_UserData v2;

    v2.play1State = play_1_0_state;
    v2.value_u32 = param2;
    v2.overlayState = overlayState;

    v0 = OverworldAnimManagerList_InitManager(overlayState->overworldAnimationManagerList, &Unk_ov101_021D86B0, &v1, 0, &v2, 143);

    return v0;
}

static int ov101_021D505C(OverworldAnimManager *param0)
{
    SlotsMinigame_AnimationManager_Context *v0 = OverworldAnimManager_GetFuncsContext(param0);
    return v0->unk_0C;
}

static int ov101_021D5068(OverworldAnimManager *param0, void *param1)
{
    const SlotsMinigame_PlayTask_AnimationManager_UserData *v0;
    SlotsMinigame_AnimationManager_Context *v1 = param1;

    v0 = (const SlotsMinigame_PlayTask_AnimationManager_UserData *)OverworldAnimManager_GetUserData(param0);
    v1->overlayState = v0->overlayState;
    v1->play1State = v0->play1State;
    v1->unk_14 = v0->value_u32;
    v1->unk_20 = &v1->overlayState->unk_184;

    return 1;
}

static void ov101_021D508C(OverworldAnimManager *param0, void *param1)
{
    SlotsMinigame_AnimationManager_Context *v0 = param1;
    ov101_021D4F58(v0->overlayState, v0->play1State);
}

static void ov101_021D5098(OverworldAnimManager *param0, void *param1)
{
    int v0;
    SlotsMinigame_AnimationManager_Context *v1 = param1;
    int v2 = Unk_ov101_021D9E60[v1->play1State];
    u16 *v3 = v1->unk_20->unk_1E4[v1->play1State];
    const u16 *v4 = v1->unk_20->unk_A4[v1->play1State];
    const u16 *v5 = v1->unk_20->unk_144[v1->play1State];

    switch (v1->unk_00) {
    case 0:
        v1->unk_18 += 0x4000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 1:
        v1->unk_18 -= 0x4000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_04++;

            if (v1->unk_04 >= 4) {
                if (v1->unk_14) {
                    v1->unk_00++;
                    v1->unk_0C = 1;
                } else {
                    v1->unk_00 = 4;
                    v1->unk_0C = 1;
                }
            } else {
                v1->unk_00--;
            }
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 2:
        v1->unk_18 += 0x8000;

        if (v1->unk_18 > (FX32_ONE * 16)) {
            v1->unk_18 = (FX32_ONE * 16);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 16) {
            v1->unk_00++;
        }

        ov101_021D4F18(v4, v5, v0, v3);
        ov101_021D4F40(v1->overlayState, 1, v2, v3);
        break;
    case 3:
        v1->unk_18 -= 0x8000;

        if (v1->unk_18 < (FX32_ONE * 0)) {
            v1->unk_18 = (FX32_ONE * 0);
        }

        v0 = ((v1->unk_18) / FX32_ONE);

        if (v0 == 0) {
            v1->unk_00--;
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

    GF_ASSERT(param0->unk_120.overworldAnimationManager1 == NULL);
    param0->unk_120.overworldAnimationManager1 = OverworldAnimManagerList_InitManager(param0->overworldAnimationManagerList, &Unk_ov101_021D8700, &v0, 0, param0, 143);
}

static void ov101_021D5244(Overlay101State *param0)
{
    if (param0->unk_120.overworldAnimationManager1 != NULL) {
        OverworldAnimManager_Finish(param0->unk_120.overworldAnimationManager1);
        param0->unk_120.overworldAnimationManager1 = NULL;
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
    v0->unk_2C = &v0->unk_28->unk_184;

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
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->unk_184;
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

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D548C(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->unk_184;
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

    if ((v5 == 16) || (v0->unk_0C->unk_00 == 63)) {
        Heap_Free(v0);
        SysTask_Done(param0);
    }
}

static void ov101_021D54EC(SysTask *param0, void *param1)
{
    UnkStruct_ov101_021D53B0 *v0 = param1;
    SlotsMinigame_RawPalletData *v1 = &v0->unk_0C->unk_184;
    const u16 *v2, *v3 = v1->unk_24;
    u16 *v4 = v1->unk_84;
    int v5;

    if (v0->unk_0C->unk_00 == 63) {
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

UnkEnum_ov101_021D9688 ov101_021D55A4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, int param2)
{
    int v0 = (param0->unk_A8[param1] + param2) % 21;

    if (v0 < 0) {
        v0 = 21 + v0;
    }

    return Unk_ov101_021D9688[param1][v0];
}

UnkEnum_ov101_021D9688 ov101_021D55D4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1, int param2)
{
    int v0 = 0;

    if (param0->unk_90[param1] % (FX32_ONE * 32)) {
        v0--;
    }

    return ov101_021D55A4(param0, param1, param2 + v0);
}

static int ov101_021D55F8(u32 param0)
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

static UnkEnum_ov101_021D9688 ov101_021D5618(u32 param0)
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

static UnkEnum_ov101_021D9688 ov101_021D5660(Overlay101State *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 1);
    u32 v1 = ov101_021D55D4(param0, 1, 1);
    u32 v2 = ov101_021D55D4(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static UnkEnum_ov101_021D9688 ov101_021D5698(Overlay101State *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 2);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 2);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static UnkEnum_ov101_021D9688 ov101_021D56D0(Overlay101State *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 3);
    u32 v1 = ov101_021D55D4(param0, 1, 3);
    u32 v2 = ov101_021D55D4(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static UnkEnum_ov101_021D9688 ov101_021D5708(Overlay101State *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 1);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 3);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static UnkEnum_ov101_021D9688 ov101_021D5740(Overlay101State *param0)
{
    u32 v0 = ov101_021D55D4(param0, 0, 3);
    u32 v1 = ov101_021D55D4(param0, 1, 2);
    u32 v2 = ov101_021D55D4(param0, 2, 1);

    if ((v0 == 3) || ((v0 == v1) && (v0 == v2))) {
        return v0;
    }

    return 6;
}

static UnkEnum_ov101_021D9688 ov101_021D5778(Overlay101State *param0, u32 param1, u32 *param2)
{
    u32 v0, v1;

    *param2 = 0;

    v1 = 6;
    v0 = ov101_021D5660(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 1);
    }

    v0 = ov101_021D5698(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 0);
    }

    v0 = ov101_021D56D0(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 2);
    }

    v0 = ov101_021D5708(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 3);
    }

    v0 = ov101_021D5740(param0);

    if (v0 != 6) {
        v1 = v0;
        *param2 |= (1 << 4);
    }

    return v1;
}

static UnkEnum_ov101_021D9688 ov101_021D57EC(Overlay101State *param0, u32 param1, u32 *param2)
{
    u32 v0;

    *param2 = 0;
    v0 = ov101_021D5698(param0);

    if (v0 != 6) {
        GF_ASSERT(v0 == 2);
        *param2 |= (1 << 0);
    }

    return v0;
}

static UnkEnum_ov101_021D5814 ov101_021D5814(u32 param0)
{
    if (param0 & ((1 << 0) | (1 << 1))) {
        return UnkEnum_ov101_021D5814_01;
    }

    if (param0 & ((1 << 2) | (1 << 3))) {
        return UnkEnum_ov101_021D5814_00;
    }

    if (param0 & ((1 << 4) | (1 << 5))) {
        return UnkEnum_ov101_021D5814_02;
    }

    if (param0 & ((1 << 6) | (1 << 7))) {
        return UnkEnum_ov101_021D5814_03;
    }

    GF_ASSERT(FALSE);
    return UnkEnum_ov101_021D5814_04;
}

static void ov101_021D5848(Overlay101State *param0)
{
    int v0 = 0;

    do {
        param0->unk_54[v0] = 0;
        v0++;
    } while (v0 < 3);
}

static void ov101_021D5858(Overlay101State *param0, u32 param1)
{
    int v0 = 0;

    do {
        if (param0->unk_54[v0] == 0) {
            break;
        }

        v0++;
    } while (v0 < 3);

    GF_ASSERT(v0 < 3);
    param0->unk_54[v0] = param1;
}

static int ov101_021D5880(Overlay101State *param0)
{
    int v0 = 0;
    u32 v1[3] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A };

    do {
        if ((param0->unk_54[v0] != 0) && (param0->unk_54[v0] != v1[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static int ov101_021D58C0(Overlay101State *param0)
{
    int v0 = 0;
    const UnkStruct_ov101_021D87A8 *v1 = &Unk_ov101_021D87A8[param0->randOf6];

    do {
        if ((param0->unk_54[v0] != 0) && (param0->unk_54[v0] != v1->unk_00[v0])) {
            return 0;
        }

        v0++;
    } while (v0 < 3);

    return 1;
}

static void ov101_021D58F4(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->unk_43C, 1, v0[0], v0[1], 3, 2, 6);
    Bg_ScheduleTilemapTransfer(param0->unk_43C, 1);
}

static void ov101_021D5938(Overlay101State *param0, UnkEnum_ov101_021D2BDC param1)
{
    const int *v0 = Unk_ov101_021D8740[param1];

    Bg_ChangeTilemapRectPalette(param0->unk_43C, 1, v0[0], v0[1], 3, 2, 5);
    Bg_ScheduleTilemapTransfer(param0->unk_43C, 1);
}

static u32 ov101_021D597C(Overlay101State *param0)
{
    int v0, v1;
    UnkEnum_ov101_021D9688 v2 = param0->unk_44;
    u32 v3 = param0->unk_48;

    GF_ASSERT(v2 != 6);

    for (v0 = 0, v1 = 0; v0 < UnkEnum_ov101_021D4F58_05; v0++, v3 >>= 1) {
        if (v3 & 0x1) {
            v1 += Unk_ov101_021D9550[v2];
        }
    }

    return v1;
}

static const UnkStruct_ov101_021D87A8 Unk_ov101_021D87A8[6] = {
    {
        { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_Y, PAD_BUTTON_A, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_Y, PAD_BUTTON_A },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_07 },
    },
    {
        { PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_Y, PAD_BUTTON_B },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_06, UnkEnum_ov101_021D679C_05 },
    },
    {
        { PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_Y },
        { UnkEnum_ov101_021D679C_07, UnkEnum_ov101_021D679C_05, UnkEnum_ov101_021D679C_06 },
    },
};

static const int Unk_ov101_021D8740[3][2] = {
    { 0x7, 0x11 },
    { 0xf, 0x11 },
    { 0x16, 0x11 },
};
