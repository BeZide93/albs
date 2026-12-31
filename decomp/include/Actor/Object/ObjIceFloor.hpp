#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ObjIceFloor;
struct S_00192390;

// 0x48 bytes, as far as is known
struct S_00192390
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x30];
    f32 unk44; // 44
};

// The ice that the ice rod makes on lava or water; it carries the player for a while and melts.
// 0x42c bytes
class ObjIceFloor : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjIceFloor, Actor);
    ObjIceFloor(ActorParam* param); // 00192390
    ~ObjIceFloor(); // 001928E4
    virtual void calc(); // 001922D4 v1C
    void updateModel(); // 00191C90
    static void create(sead::Vector3f* position, s32 isLv2, f32 size); // 001920E4
    static void meltInBox(sead::Vector3f* position, sead::Vector3f* size); // 00191EC4

    CollisionBody* mBody; // 40C
    CollisionShape* mShape; // 410
    f32 mSize; // 414
    s32 mFramesLeft; // 418
    ActorModel* mModel; // 41C
    Animator* mAnimator; // 420
    bool mIsAppearing; // 424
    bool mIsMelting; // 425
    bool mHasStoppedEffect; // 426
    bool mIsLv2; // 427
    u8 mQuarterTurns; // 428
    bool mHasBody; // 429
    u8 unk42A[0x2];
};
