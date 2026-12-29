#pragma once

#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassPotContactDelegate.hpp"
#include "Actor/Object/MassPotState.hpp"
#include "Actor/Object/MassPotTouchDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class ActorShapeParam;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MassPot;
class MassPotUnit;
struct S_004BA3DC;
struct S_MassPot_624_10;
class Shadow;
class TextureHook;

// One pot of a MassPot.
// 0x104 bytes, as far as is known
class MassPotUnit
{
public:
    MassPotUnit(); // 004BA630
    void onTouch(s32* actorId, bool isTouching); // 004BA3DC
    bool onHit(ContactInfo* contact); // 004BA5F0

    MassPotState mState; // 0
    u8 unk1[0x3];
    s32 mAngleOffset; // 4
    ActorModel* mModel; // 8
    TextureHook* mTextureHook; // C
    CollisionShape* mShape; // 10
    Collider mCollider; // 14
    CollisionBody mBody; // 78
    HitInfo* mHitInfo; // C0
    MassPotContactDelegate mHitDelegate; // C4
    MassPotTouchDelegate mTouchDelegate; // D4
    Shadow* mShadow; // E4
    sead::Vector3f mPosition; // E8
    f32 mShakeRate; // F4
    s32 mShakeDirection; // F8
    s32 mShakeAngle; // FC
    u16 mItem; // 100
    bool mIsColliderAdded; // 102
    bool mIsBombed; // 103
};

// 0x4 bytes, as far as is known
struct S_004BA3DC
{
    s32 unk0; // 0
};

// 0x30 bytes, as far as is known
struct S_MassPot_624_10
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// All pots or skulls of a room; the ones that are gone stay gone until the course is left.
// 0x628 bytes
class MassPot : public MassBase
{
public:
    SEAD_RTTI_OVERRIDE(MassPot, MassBase);
    MassPot(ActorParam* param); // 004BAF20
    ~MassPot(); // 004BB090
    virtual void calc(); // 004BA6BC v1C
    virtual s32 getAction(ActionInfo* info); // 005830CC v4C
    virtual s32 startAction(ActionInfo* info); // 004B9B18 v50
    void createUnits(ActorParam* param); // 004B9F18
    void initUnits(); // 004BA260
    static void setShadows(s32 actorId, sead::Vector3f* scale, sead::Vector3f* offset); // 004B9DAC

    f32 mShapeOffsetY; // 61C
    sead::Buffer<MassPotUnit> mUnits; // 620
};

extern s32 cActorId_MassPotLight;
extern ActorShapeParam sDefaultShapeParam;
