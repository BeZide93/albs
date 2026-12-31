#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Collision/CollisionBody.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class Event;
class ObjTriForce;
struct S_ObjTriForce_478;
struct S_ObjTriForce_484;
struct S_ObjTriForce_484_0;
struct S_ObjTriForce_490;
struct S_ObjTriForce_498;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjTriForce_478
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_ObjTriForce_484_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_ObjTriForce_498
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjTriForce_484
{
    S_ObjTriForce_484_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjTriForce_490
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The Triforce at the end of the game: touching it starts the ending.
// 0x4fc bytes
class ObjTriForce : public InteractActor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(ObjTriForce, InteractActor);
    ObjTriForce(ActorParam* param); // 00197614
    ~ObjTriForce(); // 00197B78
    virtual void calc(); // 00197510 v1C
    virtual void onEventCalc(Event* event); // 001973E4 v28
    virtual s32 getAction(ActionInfo* info); // 0052732C v4C
    virtual s32 startAction(ActionInfo* info); // 001973D0 v50
    void enterWait(); // 00197444
    void playAnim(s32 anim); // 0019744C
    void executeWait(); // 00197610

    StateMachine<ObjTriForce> mStateMachine; // 478
    ActorModel* mModel; // 49C
    Animator* mAnimator; // 4A0
    Animator* mSubAnimator; // 4A4
    Shadow* mShadow; // 4A8
    bool mIsTouched; // 4AC
    u8 unk4AD[0x3];
    CollisionShape* mShape; // 4B0
    CollisionBody mBody; // 4B4
};

extern sead::SafeString sObjTriForceAnimNames[1];
