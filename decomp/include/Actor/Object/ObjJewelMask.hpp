#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class ObjJewelMask;
struct S_ObjJewelMask_40C;
struct S_ObjJewelMask_43C;

// 0x4 bytes, as far as is known
struct S_ObjJewelMask_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjJewelMask_43C
{
    u8 unk0[0x4];
};

// 0x44c bytes
class ObjJewelMask : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Crack = 1,
        cState_Break = 2,
        cState_Erase = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjJewelMask, Actor);
    ObjJewelMask(ActorParam* param); // 001CF3D4
    ~ObjJewelMask(); // 001CFA54
    virtual void calc(); // 001CF268 v1C
    void enterWait(); // 001CF00C
    void playAnim(s32 index); // 001CF1A0
    void executeWait(); // 001CF38C
    void enterCrack(); // 001CF07C
    void executeCrack(); // 001CEF80
    void enterBreak(); // 001CF044
    void executeBreak(); // 001CEEEC
    void enterErase(); // 001CF0B4
    void executeErase(); // 001CF008
    void playMaterialAnim(s32 index); // 001CF0D8

    StateMachine<ObjJewelMask> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Animator* mAnimator; // 434
    Animator* mMaterialAnimator; // 438
    Timer mWaitTimer; // 43C
    f32 mFadeSpeed; // 448
};
