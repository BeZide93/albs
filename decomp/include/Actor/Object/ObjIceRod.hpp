#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjIceRodDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class IcicleOffset;
class ObjIceRod;
struct S_ObjIceRod_41C;

// 0x4 bytes, as far as is known
struct S_ObjIceRod_41C
{
    u8 unk0[0x4];
};

// The ice rod's aim: it follows the player, or a shadow Link, places the icicles over the ground in front of him and drops them.
// 0x4ac bytes
class ObjIceRod : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Icicle = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjIceRod, Actor);
    ObjIceRod(ActorParam* param); // 00511624
    ~ObjIceRod(); // 00511A14
    virtual void calc(); // 005115AC v1C
    virtual bool onGroundContact(ContactInfo* contact); // 00511414 v4C
    static s32 create(sead::Vector3f* position, s32 angle, bool isLevel3); // 0051131C
    bool dropIcicles(); // 00510388
    bool cancel(); // 00510288
    static s32 create(s32 ownerId, sead::Vector3f* position, s32 angle, bool isLv2); // 00511220
    void updateSight(); // 005106DC
    void placeSight(sead::Vector3f* start, IcicleOffset* offsets, s32 index, f32 distance); // 00511094
    void enterWait(); // 005106D4
    void executeWait(); // 005106D8
    void enterIcicle(); // 00511090
    void executeIcicle(); // 0051027C

    ObjIceRodDelegate mGroundDelegate; // 40C
    StateMachine<ObjIceRod> mStateMachine; // 41C
    ObjIceRodDelegate mUnusedDelegate; // 440
    sead::Vector3f mSightPosition; // 450
    f32 mLavaHeight; // 45C
    f32 mIceHeight; // 460
    f32 mTopHeight; // 464
    f32 mLineTopHeight; // 468
    bool mHasGround; // 46C
    bool mHasLava; // 46D
    bool mHasIce; // 46E
    bool mIsPlaced[4]; // 46F
    bool mCanDropFirst[4]; // 473
    bool mIsLv2; // 477
    s32 mIcicleIds[4]; // 478
    s32 mShadowLinkId; // 488
    xlink::HandleELink mSightEffects[4]; // 48C
};
