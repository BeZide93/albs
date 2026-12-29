#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/Collider.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ObjShockWave;
struct S_ObjShockWave_40C;

// 0x4 bytes, as far as is known
struct S_ObjShockWave_40C
{
    u8 unk0[0x4];
};

// The wave that a hammer blow sends over the ground: a flat shape that grows and hits what stands near.
// 0x4ec bytes
class ObjShockWave : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjShockWave, Actor);
    ObjShockWave(ActorParam* param); // 001D9E98
    ~ObjShockWave(); // 001DA1C4
    virtual void calc(); // 001D9DDC v1C
    virtual f32* getMatrix(); // v4C
    virtual sead::Vector3f* getScale(); // v50
    void becomeEnemyAttack(); // 001D9C50
    static void create(sead::Vector3f* position, s32 angle, bool isLarge); // 001D9CA8
    static ObjShockWave* create(sead::Vector3f* position, s32 angle, bool isLarge, s32 ownerId); // 001D9D40

    Timer mTimer; // 40C
    f32 unk418; // 418
    f32 unk41C; // 41C
    f32 unk420; // 420
    f32 unk424; // 424
    sead::Vector3f mScale; // 428
    sead::Vector3f mCenter; // 434
    f32 mHalfHeight; // 440
    CollisionShape* mShape; // 444
    Collider mCollider; // 448
    sead::Matrix34f mMatrix; // 4AC
    Spring mGrowth; // 4DC
    s32 mVariation; // 4E4
    bool mIsLarge; // 4E8
    u8 unk4E9[0x3];
};
