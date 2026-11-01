#ifndef POKEPLATINUM_STRUCT_OV101_021D13C8_H
#define POKEPLATINUM_STRUCT_OV101_021D13C8_H

#include <nnsys.h>

#include "overlay101/struct_ov101_021D148C.h"
#include "overlay101/struct_ov101_021D1894.h"
#include "overlay101/struct_ov101_021D2D88.h"
#include "overlay101/struct_ov101_021D4714.h"
#include "overlay101/struct_ov101_021D4764.h"
#include "overlay101/struct_ov101_021D4F58.h"
#include "overlay101/struct_ov101_021D7E48_decl.h"

#include "bg_window.h"
#include "enums.h"
#include "narc.h"
#include "overworld_anim_manager.h"

typedef struct UnkStruct_ov101_021D13C8_t {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 chance_50_70_90; // 50, 70, or 90 RNG threshold
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28; // if( 2 ) chance_50_70_90 -= 10;
    u32 unk_2C;
    u32 unk_30;
    u32 randOf6; // randOf6
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    UnkEnum_ov101_021D9688 unk_44;
    u32 unk_48; // Crashes if 0
    SlotsMinigame_Literal0To3Enum unk_4C; // [0,3]
    SlotsMinigame_Literal0To6Enum unk_50; // [0,6]
    u32 unk_54[3];
    int coins;
    int unk_64; // Passed to InitOverworldAnimationManager
    int unk_68;
    fx32 unk_6C;
    int unk_70;
    u32 unk_74; // Some bit flags for slot machine randomisation.
    u32 unk_78;
    UnkEnum_ov101_021D394C unk_7C[3];
    int slotMachineVariant;
    fx32 unk_8C;
    fx32 unk_90[3];
    fx32 unk_9C[3];
    int unk_A8[3];
    UnkStruct_ov101_021D2D88 unk_B4[3];
    SlotsMinigame_Play_TaskArgs unk_120;
    Overlay101_AnimationManager overlay101AnimationManager;
    SlotsMinigame_RawPalletData unk_184; //Pallet Data
    UnkStruct_ov101_021D148C unk_408;
    SlotsMinigame_SoundSequenceController soundSequenceController;
    NARC *unk_438;
    BgConfig *unk_43C;
    NNSG2dScreenData *unk_440;
    NNSG2dCharacterData *unk_444;
    NNSG2dPaletteData *unk_448;
    OverworldAnimManagerList *overworldAnimationManagerList;
    SlotsMinigame_SpriteResourceManager *unk_450;
    OverworldAnimManager *overworldAnimationManager;
    u32 unk_458;
    u32 unk_45C;
    u32 unk_460;
    u32 unk_464;
    u32 unk_468;
    u32 unk_46C;
    u32 unk_470;
    u32 unk_474; // if( LCRNG >= (variant < 2 ? 25 : (variant < 4 ? 30 : 35 ) ) ) ++;
    u32 unk_478; // Incremented if 4C is 0
    u32 unk_47C; // Incremented if 4C is 1
    u32 unk_480; // Incremented if 4C is 2
    u32 unk_484; //
    u32 unk_488; //
    u32 unk_48C; //
    u32 unk_490;
    u32 unk_494; // if( !474 && bitflag74 & 1 ) ++;
    u32 unk_498;
    u32 unk_49C; // if( !474 && bitflag74 & (1 << 2) ) ++;
    u32 unk_4A0;
    u32 unk_4A4; // if( !474 && bitflag74 & (1 << 4) ) ++;
    u32 unk_4A8;
    u32 unk_4AC; // if( !474 && bitflag74 & (1 << 6) ) ++;
    u32 unk_4B0;
    u32 unk_4B4; // if( 474 && variant > 2 ) ++;
    u32 unk_4B8; // if( 474 && variant < 3 ) ++;
    u32 unk_4BC;
    u32 unk_4C0;
    int msgBoxFrame;
} Overlay101State;

#endif // POKEPLATINUM_STRUCT_OV101_021D13C8_H
