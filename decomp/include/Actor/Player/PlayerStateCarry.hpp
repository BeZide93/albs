#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateCarry;
class PlayerStateChange;
struct S_002DBC50;
struct S_0052E334;

// 0x20 bytes, as far as is known
struct S_002DBC50
{
    u8 unk0[0x2];
    s16 unk2; // 2
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    sead::Vector3f unk10; // 10
    u8 unk1C; // 1C
    u8 unk1D[0x3];
};

// 0x488 bytes, as far as is known
struct S_0052E334
{
    sead::Vector3f unk0; // 0
    f32 unkC; // C
    InteractActor unk10; // 10
};

// Lifts an actor above the head, holds it and throws it.
// 0xa4 bytes, as far as is known
class PlayerStateCarry : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateCarry, PlayerState);
    PlayerStateCarry(PlayerStateArg* arg); // 002DCA80
    ~PlayerStateCarry(); // 002DCAE0
    virtual void enter(PlayerStateChange* change); // 002DBC50 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002DC598 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00546F18 v24
    void pickUp(); // 002DC47C

    u8 unk64[0xc];
    s32 mActorId; // 70
    s32 mIndex; // 74
    sead::Vector3f mTargetPosition; // 78
    sead::Vector3f mHandOffset; // 84
    sead::Vector3f mLiftPosition; // 90
    bool mMovesToTarget; // 9C
    u8 unk9D[0x3];
    s32 mAnimStep; // A0
};
