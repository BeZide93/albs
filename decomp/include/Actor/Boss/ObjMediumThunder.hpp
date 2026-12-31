#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShapeOrientedBox;
class ObjMediumThunder;
struct S_00318018;
struct S_0066501C;
struct S_ObjMediumThunder_40C;
namespace xlink { class ResAssetELink; }
namespace xlink { class ResAssetSetELink; }

// 0x4 bytes, as far as is known
struct S_ObjMediumThunder_40C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0066501C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00318018
{
    u8 unk0[0x4];
    S_00318018* unk4; // 4
};

// One effect of a name, played when the object's conditions fit; -1 fits everything.
// 0x68 bytes, as far as is known
class xlink::ResAssetELink
{
public:
    s32 mIndex; // 0
    xlink::ResAssetSetELink* mSet; // 4
    s32 mConditionName0; // 8
    s32 mCondition0; // C
    s32 mConditionName1; // 10
    s32 mCondition1; // 14
    s32 mConditionName2; // 18
    s32 mCondition2; // 1C
    s32 mEmitterSetName; // 20
    u16 mResourceId; // 24
    u16 mEmitterSetId; // 26
    s32 mBoneName; // 28
    s32 mGroupName; // 2C
    u8 mIsFollow; // 30
    u8 unk31; // 31
    u8 unk32; // 32
    u8 mGroupId; // 33
    u8 mIsLoop; // 34
    u8 unk35[0x2];
    u8 mClipType; // 37
    s16 mDuration; // 38
    u8 unk3A[0x2];
    f32 mScale; // 3C
    sead::Vector3f mOffset; // 40
    sead::Vector3f mRotation; // 4C
    f32 mColor[4]; // 58
};

// The lightning that Yuga sends along the floor from a wall.
// 0x448 bytes
class ObjMediumThunder : public Actor
{
public:
    enum State {
        cState_Prepare = 0,
        cState_Appear = 1,
        cState_Erase = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumThunder, Actor);
    ObjMediumThunder(ActorParam* param); // 003183C0
    ~ObjMediumThunder(); // 00318AE8
    virtual void calc(); // 00318348 v1C
    void executeAppear(); // 00317ED4
    void executePrepare(); // 00317EF8
    void enterAppear(); // 00317F4C
    void exitPrepare(s32 next); // 00318018
    void enterPrepare(); // 00318074
    void updateShape(); // 0031816C
    void enterErase(); // 00317F3C
    void executeErase(); // 00317EC8

    StateMachine<ObjMediumThunder> mStateMachine; // 40C
    CollisionShapeOrientedBox* mShape; // 430
    Collider* mCollider; // 434
    xlink::HandleELink mPrepareEffect; // 438
    f32 mLength; // 440
    f32 mBaseLength; // 444
};

void requestMediumThunder(sead::Vector3f* position, s32* angle, s32* parentId, s16 kind, bool isErased); // 00318274

extern s32 cActorId_ObjMediumThunder;
