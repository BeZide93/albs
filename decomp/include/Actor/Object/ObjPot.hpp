#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjPotDelegate.hpp"
#include "Actor/Object/ObjPotFloor.hpp"
#include "Actor/Object/ObjPotState.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class ObjPot;
struct S_004B0310;
struct S_ObjPot_58C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjPot_58C
{
    u8 unk0[0x4];
};

// 0x1c bytes, as far as is known
struct S_004B0310
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// A pot that can be carried and thrown; it breaks where it lands.
// 0x5d8 bytes
class ObjPot : public CarryObject
{
public:
    SEAD_RTTI_OVERRIDE(ObjPot, CarryObject);
    ObjPot(ActorParam* param); // 004B0310
    ~ObjPot(); // 004B06B8
    virtual void calc(); // 004AFF14 v1C
    virtual void createEventPlayer(); // 003521B8 v3C
    virtual bool onLift(s32 carrierId); // 004B02E8 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 004B01A4 v5C
    void changeState(ObjPotState state); // 004AF3C4
    void updateModel(); // 004AF514
    void updateThrown(); // 004AF5C4
    bool onMoveContact(ContactInfo* contact); // 004AFEB8
    bool onHit(ContactInfo* contact); // 004B0214

    ActorModel* mPotModel; // 4F4
    Animator* mColorAnimator; // 4F8
    ObjPotState mState; // 4FC
    u8 unk4FD[0x3];
    CollisionShape* mShape; // 500
    Collider mCollider; // 504
    Shadow* mShadow; // 568
    bool mIsBroken; // 56C
    bool mIsThrowOver; // 56D
    ObjPotFloor mFloorState; // 56E
    bool mTouchesQuicksand; // 56F
    u8 unk570[0x4];
    f32 mBaseHeight; // 574
    f32 mHeightScale; // 578
    f32 mShapeOffsetY; // 57C
    f32 mGravity; // 580
    f32 mShapeHeightMax; // 584
    f32 mFloorHeight; // 588
    Timer mThrowTimer; // 58C
    sead::Vector3f mScale; // 598
    FallMotion mFallMotion; // 5A4
    ObjPotDelegate mMoveDelegate; // 5B8
    ObjPotDelegate mHitDelegate; // 5C8
};

extern s32 cActorId_MassPotSkull;
