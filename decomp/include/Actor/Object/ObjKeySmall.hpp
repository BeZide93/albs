#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/KeySmallState.hpp"
#include "Actor/Object/ObjKeySmallDelegate.hpp"
#include "Actor/Object/ObjKeySmallGetDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CameraEvent;
class CollisionShape;
class ContactInfo;
class Event;
class ObjKeySmall;
struct S_00192BF4;
struct S_00192BF4_;
struct S_00192F70;
struct S_00193594;
class Shadow;

// 0x30 bytes, as far as is known
struct S_00192BF4_
{
    u8 unk0[0x28];
    s32 unk28; // 28
    S_00192BF4* unk2C; // 2C
};

// 0x24 bytes, as far as is known
struct S_00192F70
{
    u8 unk0[0x14];
    f32 unk14; // 14
    u8 unk18[0x8];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// 0x2 bytes, as far as is known
struct S_00192BF4
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x2c bytes, as far as is known
struct S_00193594
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x18];
    s16 unk28; // 28
    u8 unk2A[0x2];
};

// A small key that lies in a dungeon or falls down once a riddle is solved.
// 0x488 bytes
class ObjKeySmall : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjKeySmall, Actor);
    ObjKeySmall(ActorParam* param); // 00193594
    ~ObjKeySmall(); // 00193854
    virtual void calc(); // 00192FC4 v1C
    virtual void onEventCalc(Event* event); // 00192E2C v28
    virtual s32 onSignal(s32 signal); // 00192B08 v30
    virtual bool isInRange(); // 00192F24 v34
    void updateFloor(); // 00192934
    void setState(KeySmallState state); // 00192A48
    void onGet(); // 00192B1C
    void updateModel(); // 00192B8C
    bool onHit(ContactInfo* contact); // 00192BF4
    bool onFloorContact(ContactInfo* contact); // 00192F70
    bool onMoveContact(ContactInfo* contact); // 00192FBC

    ActorModel* mModel; // 40C
    KeySmallState mState; // 410
    u8 unk411[0x3];
    CollisionShape* mShape; // 414
    ObjKeySmallDelegate mHitDelegate; // 418
    Shadow* mShadow; // 428
    sead::Vector3f mRestPosition; // 42C
    f32 mFloorY; // 438
    CameraEvent* mCameraEvent; // 43C
    s32 mPullerId; // 440
    bool mIsTaken; // 444
    bool mStartsCamera; // 445
    bool mWantsTwinkle; // 446
    bool mHasCamera; // 447
    bool mIsFloorWater; // 448
    u8 unk449[0x3];
    sead::Vector3f mPullMove; // 44C
    ObjKeySmallGetDelegate mGetDelegate; // 458
    ObjKeySmallDelegate mMoveDelegate; // 468
    ObjKeySmallDelegate mFloorDelegate; // 478
};
