#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjVolcanicBombDelegate.hpp"
#include "Actor/Object/ObjVolcanicBomb_40C.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactListenerDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShapeSphere;
class ContactInfo;
class ObjVolcanicBomb;
struct S_ObjVolcanicBomb_420;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjVolcanicBomb_420
{
    u8 unk0[0x4];
};

// A lump of rock from the volcano: waits high above its place until its group falls, and breaks on the ground.
// 0x4d4 bytes
class ObjVolcanicBomb : public Actor, public ObjVolcanicBomb_40C
{
public:
    enum State {
        cState_Regist = 0,
        cState_Wait = 1,
        cState_Fall = 2,
        cState_Delete = 3,
    };

    SEAD_RTTI_OVERRIDE(ObjVolcanicBomb, Actor);
    ObjVolcanicBomb(ActorParam* param); // 002D0B54
    ~ObjVolcanicBomb(); // 002D1280
    virtual void calc(); // 002D07F4 v1C
    void enterRegist(); // 002D0648
    void executeRegist(); // 002D0420
    void enterWait(); // 002D0558
    void executeWait(); // 002D0B50
    void enterFall(); // 002D04E4
    void executeFall(); // 002D0968
    void exitFall(s32 next); // 002D04D4
    void enterDelete(); // 002D0618
    void executeDelete(); // 002D03D4
    void exitDelete(s32 next); // 0024DEB0
    void reportLanded(); // 0024DEB4
    bool joinGroup(); // 0024E838
    void breakApart(); // 002D068C
    void startFall(bool asCopy); // 002D0444
    bool ignoreContact(ContactInfo* contact); // 002D07EC

    ContactListenerDelegate mListenerDelegate; // 410
    StateMachine<ObjVolcanicBomb> mStateMachine; // 420
    ActorModel* mModel; // 444
    CollisionShapeSphere* mShape; // 448
    Shadow* mShadow; // 44C
    Collider mCollider; // 450
    ObjVolcanicBombDelegate mIgnoreDelegate; // 4B4
    xlink::HandleELink mFallEffect; // 4C4
    s32 mFrames; // 4CC
    bool mIsCopy; // 4D0
    bool mSpawnsDeadRock; // 4D1
    u8 unk4D2[0x2];
};

extern s32 sVolcanicBombFallAngle;
