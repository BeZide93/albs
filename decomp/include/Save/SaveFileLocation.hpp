#pragma once

#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Menu/PinRecord.hpp"
#include "Net/ShadowLinkListSaveData.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Types.hpp"

class CourseFlagsSaveData;
class MenuSaveData;
class SaveFile;

// What the save file knows about the menus: the order of the items and more.
// 0x200 bytes, as far as is known
class MenuSaveData
{
public:
    void resetItemOrder(); // 00320CF8

    PinRecord mLightWorldPins[20]; // 0
    PinRecord mDarkWorldPins[20]; // 78
    u8 mItemOrder[20]; // F0
    u8 mSliderIndex; // 104
    u8 unk105[0xfb];
};

// One of the save files, as it is written.
// 0x1604 bytes, as far as is known
class SaveFile
{
public:
    SaveFile(); // 004E9534
    bool isNew(); // 0054D224
    void reset(u16 fileId); // 001DF478
    void fixLocation(); // 00320B74

    s32 mCourse; // 0
    s32 mStage; // 4
    s32 mEntrance; // 8
    char mLocationName[52]; // C
    u32 mEventFlags[32]; // 40
    PlayerSaveData mPlayer; // C0
    ShadowLinkProgressSaveData mShadowLinkProgress; // 260
    u8 unk284[0xdc];
    MenuSaveData mMenu; // 360
    u32 mMapFlags[512]; // 560
    SaveFilePlayer mPlayerInfo; // D60
    u8 unkD78[0x84];
    s32 mChecksum; // DFC
    ShadowLinkListSaveData mShadowLinkList; // E00
    u8 unk1400[0x1fc];
    s32 mLastBlockChecksum; // 15FC
    bool mIsInactive; // 1600
    u8 unk1601[0x3];
};

// The saved flags of one course; a save file has 32 of them.
// 0x40 bytes, as far as is known
class CourseFlagsSaveData
{
public:
    CourseFlagsSaveData(); // 00320B3C

    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x10];
};
