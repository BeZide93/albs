#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjTornadeDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class ObjTornade;
struct S_004A3018_C;
struct S_ObjTornade_418;

// 0x4 bytes, as far as is known
struct S_ObjTornade_418
{
    u8 unk0[0x4];
};

// 0x58 bytes, as far as is known
struct S_004A3018_C
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    sead::Vector3f unk4C; // 4C
};

// The whirlwind of the tornado rod. It lasts one second; the ceiling above it limits its height.
// 0x4dc bytes
class ObjTornade : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjTornade, Actor);
    ObjTornade(ActorParam* param); // 00149560
    ~ObjTornade(); // 00149B40
    virtual bool preCalc(); // 001491B8 v18
    virtual void calc(); // 001493A4 v1C
    virtual bool onCeilingContact(ContactInfo* contact); // 0014938C v4C
    void updateModel(); // 00435610
    static ObjTornade* create(s32 ownerId, sead::Vector3f* position, s32 angle, bool isLarge); // 0014921C
    static void create(sead::Vector3f* position, s32 angle, bool isLarge); // 001492CC
    void becomeEnemyAttack(); // 00149178

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mMaterialAnimator; // 414
    Timer mTimer; // 418
    f32 unk424; // 424
    f32 unk428; // 428
    f32 unk42C; // 42C
    f32 unk430; // 430
    sead::Vector3f mSize; // 434
    sead::Vector3f mShapePosition; // 440
    f32 mHalfHeight; // 44C
    f32 mHeightRate; // 450
    s32 mOwnerId; // 454
    bool mIsEffectPending; // 458
    bool mIsLarge; // 459
    u8 unk45A[0x2];
    CollisionShape* mShape; // 45C
    Collider mCollider; // 460
    Spring mGrowth; // 4C4
    ObjTornadeDelegate mCeilingDelegate; // 4CC
};
