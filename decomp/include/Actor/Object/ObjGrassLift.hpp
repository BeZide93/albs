#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/GrassLiftState.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjGrassLiftDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjGrassLift;
struct S_001CE950_320;
struct S_ObjGrassLift_58C;
class Shadow;
class TextureHook;

// 0x34 bytes, as far as is known
struct S_001CE950_320
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x4 bytes, as far as is known
struct S_ObjGrassLift_58C
{
    u8 unk0[0x4];
};

// A tuft of grass or a bush that can be lifted and thrown.
// 0x5d8 bytes
class ObjGrassLift : public CarryObject
{
public:
    SEAD_RTTI_OVERRIDE(ObjGrassLift, CarryObject);
    ObjGrassLift(ActorParam* param); // 001CEA44
    ~ObjGrassLift(); // 001CEEA8
    virtual void calc(); // 001CE680 v1C
    virtual bool onLift(s32 carrierId); // 001CEA1C v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 001CE8E0 v5C
    virtual f32 getCarrySpeedRate(); // 0052D630 v60
    void setState(GrassLiftState state); // 001CDDC8
    void updateModel(); // 001CDF44
    void updateThrown(); // 001CE008
    bool onWallContact(ContactInfo* contact); // 001CE648
    bool onBreakContact(ContactInfo* contact); // 001CE950

    ActorModel* mGrassModel; // 4F4
    TextureHook* mTextureHook0; // 4F8
    TextureHook* mTextureHook1; // 4FC
    GrassLiftState mState; // 500
    u8 unk501[0x3];
    CollisionShape* mShape; // 504
    Collider mCollider; // 508
    Shadow* mShadow; // 56C
    bool mIsDone; // 570
    bool mHasCheckedFloor; // 571
    u8 mCrossedFloor; // 572
    u8 unk573[0x1];
    f32 mThrowerY; // 574
    f32 mScaleRate; // 578
    f32 mShapeOffsetY; // 57C
    f32 mGravity; // 580
    f32 mShapeMaxY; // 584
    f32 mFloorY; // 588
    Timer mThrowTimer; // 58C
    sead::Vector3f mScale; // 598
    FallMotion mFallMotion; // 5A4
    ObjGrassLiftDelegate mWallDelegate; // 5B8
    ObjGrassLiftDelegate mBreakDelegate; // 5C8
};
