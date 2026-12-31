#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class CollisionShape;
class ObjTainonWall;
struct S_ObjTainonWall_410;
struct S_ObjTainonWall_41C;
struct S_ObjTainonWall_41C_0;
struct S_ObjTainonWall_428;
struct S_ObjTainonWall_430;

// 0x4 bytes, as far as is known
struct S_ObjTainonWall_410
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_ObjTainonWall_41C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_ObjTainonWall_430
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjTainonWall_41C
{
    S_ObjTainonWall_41C_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjTainonWall_428
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Stands tilted and can't be passed; EnemyTainonFake is made as this class, too.
// 0x43c bytes
class ObjTainonWall : public Actor
{
public:
    enum State {
        cState_Stop = 0,
    };

    SEAD_RTTI_OVERRIDE(ObjTainonWall, Actor);
    ObjTainonWall(ActorParam* param); // 002519D0
    ~ObjTainonWall(); // 00251E48
    virtual void calc(); // 0025195C v1C
    void updateModel(); // 002518A8
    void enterStop(); // 002518A0
    void executeStop(); // 002518A4

    ActorModel* mModel; // 40C
    StateMachine<ObjTainonWall> mStateMachine; // 410
    CollisionBody* mBody; // 434
    CollisionShape* mShape; // 438
};

extern s32 sTainonWallAngleX;
extern sead::Vector3f sTainonWallModelOffset;
extern sead::Vector3f sTainonWallShapeOffset;
