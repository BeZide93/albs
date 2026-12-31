#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumFireKind.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShapeOrientedBox;
class ObjMediumFire;
struct S_0024C3E0_;
struct S_0024D32C;
struct S_0024D3F0;
struct S_0024D3F0_;
struct S_0024D3F0__;
struct S_ObjMediumFire_40C;
struct S_ObjMediumFire_418;
struct S_ObjMediumFire_418_0;
struct S_ObjMediumFire_424;
struct S_ObjMediumFire_42C;
class WallRing;

// 0xc bytes, as far as is known
struct S_ObjMediumFire_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_0024C3E0_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjMediumFire_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0024D32C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024D3F0__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024D3F0_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_ObjMediumFire_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_ObjMediumFire_418
{
    S_ObjMediumFire_418_0* unk0; // 0
    u8 unk4[0x20];
};

// 0x8 bytes, as far as is known
struct S_ObjMediumFire_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0024D3F0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Yuga's fire: a row of pillars that light up one after another, straight ahead, in an arc or along the walls of the room.
// 0xa8c bytes
class ObjMediumFire : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Erase = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumFire, Actor);
    ObjMediumFire(ActorParam* param); // 0024D4D8
    ~ObjMediumFire(); // 0024DEA8
    virtual void calc(); // 0024C54C v1C
    void executeAppear(); // 0024BD00
    void enterAppear(); // 0024C548
    void updateShapes(); // 0024C5D0
    void executeErase(); // 0024BCF4
    void enterErase(); // 0024C544
    f32 placeNext(sead::Vector3f* position, sead::Vector3f* prev, sead::Vector3f* end, sead::Vector3f* step); // 0024C3E0
    void calcStep(sead::Vector3f* step, sead::Vector3f* from, f32 toX, f32 toY, f32 toZ, f32 length); // 00536CA4
    void placeAroundCorner(WallRing* walls, s32 fromWall, s32 toWall); // 0024C740
    void placeAlongWall(WallRing* walls, s32 fromWall, s32 toWall); // 0024D00C
    bool placeAtWalls(ActorParam* param); // 0024CC74
    bool placeByAngle(ActorParam* param, MediumFireKind kind); // 0024CDE4

    StateMachine<ObjMediumFire> mStateMachine; // 40C
    CollisionShapeOrientedBox* mShapes[32]; // 430
    Collider* mColliders[32]; // 4B0
    xlink::HandleELink mEffects[32]; // 530
    sead::Vector3f mPositions[32]; // 630
    s32 mAngles[32]; // 7B0
    sead::Vector3f mCenter; // 830
    s32 mWalls[32]; // 83C
    s32 mShowFrames[32]; // 8BC
    s32 mIgniteFrames[32]; // 93C
    f32 mLengths[32]; // 9BC
    f32 mMaxLength; // A3C
    f32 mLengthStep; // A40
    bool mIsShown[32]; // A44
    bool mIsLit[32]; // A64
    bool mIsForward; // A84
    bool mIsStrong; // A85
    u8 unkA86[0x2];
    s32 mFireNum; // A88
};

bool isAnyMediumFireActive(s32 a0, s32 a1, s32 a2, s32 a3); // 0024C3A8
void requestMediumWallFire(s32* parentId, s32 fromWall, s32 toWall, bool isForward, bool isStrong); // 0024D32C
void requestMediumFire(sead::Vector3f* center, s32* parentId, s32* angle, bool isForward, bool isStrong, s16 leavesNoFire); // 0024D3F0
void spawnMediumGanonFireObj(sead::Vector3f* position, s32 angle, s32 parentId, s32 leavesNoFire); // 0039CB84

extern s32 cActorId_ObjMediumFire;
extern u32 sMediumFireSingleStep;
extern u32 sMediumFireSingleRange;
extern sead::Vector3f sMediumFireArcSize;
extern sead::Vector3f sMediumFireWallSize;
extern sead::Vector3f sMediumFireSingleSize;
