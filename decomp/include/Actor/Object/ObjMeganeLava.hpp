#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class Event;
class ObjMeganeLava;
class ObjVolcanicBomb;
struct S_0024E1F0_704;
struct S_0024E438_28;
struct S_ObjMeganeLava_418;
struct S_ObjMeganeLava_418_0;
struct S_ObjMeganeLava_41C;
class VolcanicBombGroup;

// 0x4 bytes, as far as is known
struct S_0024E1F0_704
{
    u8 unk0[0x4];
};

// Up to six bombs that fall together.
// 0x2c bytes, as far as is known
class VolcanicBombGroup
{
public:
    VolcanicBombGroup(); // 0024E744
    bool add(ObjVolcanicBomb* bomb); // 0024E438
    void startFall(); // 0024E5BC

    s32 mBombIds[6]; // 0
    sead::Vector3f mCenter; // 18
    s32 mFallingNum; // 24
    s32 mBombNum; // 28
};

// 0x4 bytes, as far as is known
struct S_0024E438_28
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_ObjMeganeLava_418_0
{
    u8 unk0[0x34];
    s32 unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_ObjMeganeLava_41C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMeganeLava_418
{
    S_ObjMeganeLava_418_0* unk0; // 0
};

// The volcano's lava: erupts in an event, and from then on lets groups of bombs fall near Link.
// 0x70c bytes
class ObjMeganeLava : public Actor
{
public:
    enum State {
        cState_EventWait = 0,
        cState_Event = 1,
        cState_Eruption = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjMeganeLava, Actor);
    ObjMeganeLava(ActorParam* param); // 0024EA18
    ~ObjMeganeLava(); // 0024F0D4
    virtual bool preCalc(); // 0024E128 v18
    virtual void calc(); // 0024E934 v1C
    virtual void onEventCalc(Event* event); // 0024E75C v28
    void executeEventWait(); // 0024E418
    void enterEventWait(); // 0024E82C
    void playAnim(s32 anim); // 0024E050
    void enterEvent(); // 0024E038
    void executeEvent(); // 0024DF98
    void enterEruption(); // 0024E758
    void executeEruption(); // 0024E1F0

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mMaterialAnimator; // 414
    CameraEvent* mCameraEvent; // 418
    StateMachine<ObjMeganeLava> mStateMachine; // 41C
    VolcanicBombGroup mGroups[16]; // 440
    u32 mGroupMask; // 700
    u32 mFrames; // 704
    bool mIsEventRequested; // 708
    bool mIsPlayerBelow; // 709
    bool mHasCountedDeadRocks; // 70A
    u8 unk70B[0x1];
};

void copyActorParam(ActorParam* from, ActorParam* to); // 005474A8

extern s32 cActorId_EnemyDeadRock;
