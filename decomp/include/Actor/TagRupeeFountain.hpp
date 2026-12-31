#pragma once

#include "Actor/ActorBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
struct S_TagRupeeFountain_32C;
class TagRupeeFountain;

// 0x4 bytes, as far as is known
struct S_TagRupeeFountain_32C
{
    u8 unk0[0x4];
};

// Throws rupees out in all directions while it is on.
// 0x44c bytes
class TagRupeeFountain : public ActorBase
{
public:
    SEAD_RTTI_OVERRIDE(TagRupeeFountain, ActorBase);
    TagRupeeFountain(ActorParam* param); // 00323864
    ~TagRupeeFountain(); // 00323990
    virtual void init(); // 0032337C v14
    virtual void calc(); // 00323570 v1C
    virtual s32 onSignal(s32 signal); // 0032355C v30

    sead::Vector3f mSpawnPosition; // 320
    s32 mTimer; // 32C
    s32 mInterval; // 330
    bool mIsOn; // 334
    bool mIsRich; // 335
    u8 unk336[0x2];
    s32 mLastAngle; // 338
    s32 mIntervalMin; // 33C
    s32 mIntervalMax; // 340
    s32 mUpwardAngleMin; // 344
    s32 mUpwardAngleMax; // 348
    f32 mSpeedMin; // 34C
    f32 mSpeedMax; // 350
    s32 mKindWeights[5]; // 354
    s32 mKindNums[5]; // 368
    s32 mListNum; // 37C
    u8 mKinds[200]; // 380
    u16 mKindIndex; // 448
    u8 unk44A[0x2];
};

extern s32 sTagRupeeFountainUpwardAngles[4];
