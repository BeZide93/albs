#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojHeartDelegate.hpp"
#include "Actor/Object/MojHeartState.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CameraEvent;
class CollisionShape;
class Event;
class MojHeart;
struct S_MojHeart_458;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MojHeart_458
{
    u8 unk0[0x4];
};

// A heart container or a piece of heart. It can wait for a flag and then fall down in front of the camera; in the treasure box minigame it only rises.
// 0x468 bytes
class MojHeart : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojHeart, Actor);
    MojHeart(ActorParam* param); // 00334B70
    ~MojHeart(); // 00334DAC
    virtual bool preCalc(); // 00334450 v18
    virtual void calc(); // 00334A1C v1C
    virtual void postCalc(s32 result); // 00334754 v20
    virtual void onEventCalc(Event* event); // 0033485C v28
    virtual bool isInRange(); // 003349D4 v34
    void changeState(MojHeartState state); // 00334474
    void updateFall(); // 0033456C
    void onGetDemoEnd(); // 00334774
    void updateModel(); // 0033479C

    CollisionShape* mShape; // 40C
    u8 mStateTimer; // 410
    bool mIsVisible; // 411
    u8 mGetDemoStep; // 412
    bool mWasPlayerAway; // 413
    u8 mEventStep; // 414
    u8 unk415[0x3];
    s32 unk418; // 418
    s32 unk41C; // 41C
    f32 unk420; // 420
    f32 mScaleRate; // 424
    sead::Vector3f mScale; // 428
    f32 mHalfHeight; // 434
    MojHeartState mState; // 438
    u8 unk439[0x3];
    ActorModel* mModel; // 43C
    CameraEvent* mCameraEvent; // 440
    MojHeartDelegate mGetDemoDelegate; // 444
    f32 mRiseTargetY; // 454
    Timer mRiseTimer; // 458
    Shadow* mShadow; // 464
};

extern s32 cActorId_MojHeartContainer;
extern f32 data_00708BEC;
extern u8 data_00708BF4[];
extern s32 data_00708BFC;
