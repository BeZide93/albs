#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateDoor;
struct S_C_006DD750_98;

// 0x4 bytes, as far as is known
struct S_C_006DD750_98
{
    u8 unk0[0x4];
};

// Walks up to a door, opens it and goes through.
// 0x9c bytes, as far as is known
class PlayerStateDoor : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateDoor, PlayerState);
    PlayerStateDoor(PlayerStateArg* arg); // 002DADA4
    ~PlayerStateDoor(); // 002DAE04
    virtual void enter(PlayerStateChange* change); // 002DA530 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002DA848 v14

    u8 unk64[0xc];
    s32 mDoorId; // 70
    u8 mActionResult; // 74
    u8 unk75[0x3];
    s32 mDoorAngle; // 78
    sead::Vector3f mEndPosition; // 7C
    sead::Vector3f mStartPosition; // 88
    bool mIsMoving; // 94
    u8 unk95[0x3];
    s32 mMoveFrames; // 98
};
