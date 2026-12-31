#pragma once

#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Scene/ColorSet.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ByamlIter;

// 0x588 bytes
class SceneEnv
{
public:
    SceneEnv(); // 001B8C78
    ~SceneEnv(); // 00300C6C
    virtual void reset(); // 001B8B1C v00
    virtual void load(ByamlIter* iter); // 001B8290 v04
    void loadColorSet(); // 001B8114

    sead::FixedSafeString<64> mName; // 4
    sead::FixedSafeString<64> mCharacterLights[3]; // 50
    sead::FixedSafeString<64> mBackgroundLights[3]; // 134
    sead::FixedSafeString<64> mFogs[2]; // 218
    sead::FixedSafeString<64> mColorSetName; // 2B0
    sead::FixedSafeString<64> mFilter; // 2FC
    sead::Color4f mFilterColor; // 348
    sead::Color4f mAmbientColor; // 358
    sead::Vector3f mFixedLightDirections[2]; // 368
    ColorSet mColorSet; // 380
    sead::Vector3f mEffectLightParams; // 568
    s16 mChangeFrameNum; // 574
    u16 mFlagIndex; // 576
    s8 mFlagKind; // 578
    bool mFlagValue; // 579
    u8 mFilterFlags; // 57A
    u8 mFixedLightFlags; // 57B
    bool mIsDark; // 57C
    bool mIsUsed; // 57D
    u8 unk57E[0x1];
    u8 mDarkBackgroundKind; // 57F
    s8 mFollowKind; // 580
    SceneEnvScope mScope; // 581
    u16 mIndex; // 582
    bool mIsSwitchedOn; // 584
    u8 unk585[0x3];
};
