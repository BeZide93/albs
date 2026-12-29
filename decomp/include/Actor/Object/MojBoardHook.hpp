#pragma once

#include "Actor/Actor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class MojBoardHook;
struct S_001BED8C;
struct S_MojBoardHook_40C;
struct S_MojBoardHook_418;
struct S_MojBoardHook_418_0;
struct S_MojBoardHook_424;
struct S_MojBoardHook_42C;
struct S_MojBoardHook_430;
struct S_MojBoardHook_430_0;

// 0x4 bytes, as far as is known
struct S_MojBoardHook_40C
{
    u8 unk0[0x4];
};

// 0x14 bytes, as far as is known
struct S_MojBoardHook_430_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_MojBoardHook_418_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xb0 bytes, as far as is known
struct S_MojBoardHook_430
{
    S_MojBoardHook_430_0* unk0; // 0
    u8 unk4[0x70];
    s32 unk74; // 74
    sead::Vector3f* unk78; // 78
    sead::Vector3f* unk7C; // 7C
    sead::Matrix34f unk80; // 80
};

// 0x8 bytes, as far as is known
struct S_MojBoardHook_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojBoardHook_418
{
    S_MojBoardHook_418_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_MojBoardHook_424
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_001BED8C
{
    u8 unk0[0x10];
    f32 unk10; // 10
    sead::Vector3f* unk14; // 14
    sead::Vector3f* unk18; // 18
    s32 unk1C; // 1C
    u8* unk20; // 20
    s32 unk24; // 24
};

// 0x438 bytes
class MojBoardHook : public Actor
{
public:
    enum State {
        cState_Wait = 0,
    };

    SEAD_RTTI_OVERRIDE(MojBoardHook, Actor);
    MojBoardHook(ActorParam* param); // 001BED8C
    ~MojBoardHook(); // 001BF630
    virtual void calc(); // 001BED10 v1C
    void enterWait(); // 001BED0C
    void executeWait(); // 001BED88

    StateMachine<MojBoardHook> mStateMachine; // 40C
    ActorModel* mModel; // 430
    CollisionBody* mCollisionBody; // 434
};
