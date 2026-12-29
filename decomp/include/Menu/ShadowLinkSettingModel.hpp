#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class Animator;
struct S_004277DC_10;
struct S_004277DC_18;
struct S_004277DC_2C;
struct S_004277DC_34;
struct S_0046ED18;
struct S_0046ED18_0;
class ShadowLinkSettingModel;

// 0x4 bytes, as far as is known
struct S_004277DC_34
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004277DC_18
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004277DC_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004277DC_2C
{
    u8 unk0[0x4];
};

// 0x34 bytes, as far as is known
struct S_0046ED18
{
    S_0046ED18_0* unk0; // 0
    sead::Matrix34f unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_0046ED18_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// Link in the windows in which one sets up the own Shadow Link, with the clothes, sword and shield it takes along.
// 0x84 bytes, as far as is known
class ShadowLinkSettingModel
{
public:
    ShadowLinkSettingModel(s32 isTop); // 00427EC4
    void hide(); // 004277DC
    void show(); // 00427B8C
    void update(); // 00427CA8
    void setScale(f32 scale); // 00427E98
    void playPose(u8 pose, s32 blends); // 00427940
    void setClothes(s32 level); // 00427A84
    void setShield(s32 level); // 004279E4
    void setSword(s32 level); // 004278A0
    void setBoots(s32 hasBoots); // 00427B38
    void setPoseFrame(f32 frame); // 00427AF0
    bool isPoseEnd(); // 00570160
    bool isPoseFramePassed(f32 frame); // 005701DC

    s32 unk0; // 0
    s32 mSetScreenVisibleFunc; // 4
    s32 mSetScreenVisibleAdjust; // 8
    ActorModel* mPlayerModel; // C
    sead::PtrArray<ActorModel> mShieldModels; // 10
    void* mShieldModelBuffer[3]; // 1C
    ActorModel* mShieldModel; // 28
    sead::PtrArray<ActorModel> mSwordModels; // 2C
    void* mSwordModelBuffer[4]; // 38
    ActorModel* mSwordModel; // 48
    sead::PtrArrayImpl mPoseAnimators; // 4C
    void* mPoseAnimatorBuffer[2]; // 58
    Animator* mClothesAnimator; // 60
    Animator* mBootsAnimator; // 64
    Animator* mBraceletAnimator; // 68
    Animator* mSheathAnimator; // 6C
    Animator* mBlinkAnimator; // 70
    s32 mLeftHandJoint; // 74
    s32 mRightHandJoint; // 78
    s32 mAngle; // 7C
    u8 mPose; // 80
    u8 mFlags; // 81
    u8 unk82[0x2];
};

extern sead::SafeString sSRCSettingBLayoutName;
extern sead::SafeString sSRCSettingBPowerUpPaneNames[3];
extern u8 data_00713790[];
extern u8 data_00713798[];
extern sead::SafeString sSRCSettingBPowerUpPlaceNames[3];
extern u8 data_007137A8[];
extern u8 data_007137B0[];
extern sead::Vector3f sSRCSettingBCameraPosition;
extern sead::Vector3f sSRCSettingBCameraAt;
extern sead::Vector3f sSRCSettingBCameraUp;
