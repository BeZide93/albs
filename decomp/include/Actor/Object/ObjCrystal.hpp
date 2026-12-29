#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class ModelResource;
class ObjCrystal;
struct S_ObjCrystal_418;

// 0x4 bytes, as far as is known
struct S_ObjCrystal_418
{
    u8 unk0[0x4];
};

// 0x440 bytes
class ObjCrystal : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Appear = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjCrystal, Actor);
    ObjCrystal(ActorParam* param); // 0013C7B8
    ~ObjCrystal(); // 0013CC60
    virtual void calc(); // 0013C6D4 v1C
    void executeWait(); // 0013C7B4
    void enterWait(); // 004CF468
    void enterAppear(); // 0013C678
    void executeAppear(); // 0013C5B4
    void appear(sead::Vector3f* position, s32* angle); // 0013C688
    bool isAppearEnd(); // 0013C6C0

    ModelResource* mModelResource; // 40C
    ActorModel* mModel; // 410
    Animator* mAnimator; // 414
    StateMachine<ObjCrystal> mStateMachine; // 418
    u16 mAppearDelay; // 43C
    u8 unk43E[0x2];
};
