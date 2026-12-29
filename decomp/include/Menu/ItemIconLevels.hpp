#pragma once

#include "Layout/ItemIconKind.hpp"
#include "Math/Vector.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ItemIconLevels;
struct S_00367AD4_2C;
struct S_00367AD4_2C_0;
struct S_00367AD4_30;
struct S_00367AD4_30_0;
struct S_00367AD4_34;
struct S_00367AD4_34_0;
struct S_00367AD4_38;
struct S_00367AD4_38_0;
struct S_00367AD4_CC;
struct S_00367AD4_CC_0;
struct S_00367AD4_E4;
struct S_00367AD4_E4_0;
struct S_003687C4;
struct S_003693A0;
struct S_004700C0;

// 0x64 bytes, as far as is known
struct S_00367AD4_38_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0xac bytes, as far as is known
struct S_00367AD4_30
{
    S_00367AD4_30_0* unk0; // 0
    u8 unk4[0xa4];
    s32 unkA8; // A8
};

// 0x64 bytes, as far as is known
struct S_00367AD4_30_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0xac bytes, as far as is known
struct S_00367AD4_34
{
    S_00367AD4_34_0* unk0; // 0
    u8 unk4[0xa4];
    s32 unkA8; // A8
};

// 0x64 bytes, as far as is known
struct S_00367AD4_34_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0xac bytes, as far as is known
struct S_00367AD4_2C
{
    S_00367AD4_2C_0* unk0; // 0
    u8 unk4[0xa4];
    s32 unkA8; // A8
};

// 0x64 bytes, as far as is known
struct S_00367AD4_2C_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// The level of each item the player has, by the kind of its icon.
// 0xb4 bytes, as far as is known
class ItemIconLevels
{
public:
    s32 mLevels[45]; // 0
};

// 0x8 bytes, as far as is known
struct S_003693A0
{
    u8 unk0[0x4];
    u8* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_004700C0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00367AD4_38
{
    S_00367AD4_38_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_003687C4
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00367AD4_CC
{
    S_00367AD4_CC_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00367AD4_E4
{
    S_00367AD4_E4_0* unk0; // 0
};

// 0x48 bytes, as far as is known
struct S_00367AD4_E4_0
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};

// 0x28 bytes, as far as is known
struct S_00367AD4_CC_0
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
};

ItemIconKind getShadowLinkItemIconKind(ShadowLinkItem item); // 0031B9C8
ShadowLinkItem getIconKindShadowLinkItem(ItemIconKind iconKind); // 0031BB30
void getItemIconLevels(ItemIconLevels* outLevels); // 003B6698

extern sead::SafeString sSRCSettingTLayoutName;
extern sead::SafeString sSRCSettingTPowerUpPaneNames[3];
extern u8 data_007137D8[];
extern u8 data_007137E0[];
extern sead::SafeString sSRCSettingTPowerUpPlaceNames[3];
extern u8 data_007137F0[];
extern u8 data_007137F8[];
extern u8 data_00714404;
extern sead::SafeString sShadowLinkSettingModelLeftHandJointName;
extern sead::SafeString sShadowLinkSettingModelRightHandJointName;
extern s32 sTextBoxTypeInfo;
extern sead::Vector3f sSRCSettingTCameraPosition;
extern sead::Vector3f sSRCSettingTCameraAt;
extern sead::Vector3f sSRCSettingTCameraUp;
