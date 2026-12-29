#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;

// Base of the floor switches that the player or certain objects step on.
// 0x5bc bytes
class SwitchStepBase : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(SwitchStepBase, Actor);
    SwitchStepBase(ActorParam* param); // 003AB048
    ~SwitchStepBase(); // 003AB158
    virtual void calc(); // 003AAE3C v1C
    void changeState(u8 state); // 003AAB08
    void showPressed(bool isPressed); // 003AACF4
    bool isSteppedOn(); // 0055E87C
    void setExtraPresserId(s32* id); // 003AAE2C
    void initFromFlag(); // 003AAC44

    f32 mRadius; // 40C
    f32 mOtherRadius; // 410
    f32 mHeight; // 414
    u16 mPressFrames; // 418
    bool mHasPressedMesh; // 41A
    u8 unk41B[0x1];
    ActorModel* mModel; // 41C
    Timer mTimer; // 420
    u8 mState; // 42C
    u8 unk42D[0x3];
    s32 mExtraPresserId; // 430
    s32 mPresserIds[96]; // 434
    u16 mPresserNum; // 5B4
    bool mHasPresserIds; // 5B6
    bool mFlagValue; // 5B7
    bool mIsReleasable; // 5B8
    u8 unk5B9[0x3];
};

inline SwitchStepBase::~SwitchStepBase()
{

}
