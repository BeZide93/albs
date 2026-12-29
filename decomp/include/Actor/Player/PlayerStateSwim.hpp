#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateSwim;
struct S_00547020;

// 0xc bytes, as far as is known
struct S_00547020
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Swimming: floating, a stroke, climbing out, diving, carried along by a current.
// 0x7c bytes, as far as is known
class PlayerStateSwim : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateSwim, PlayerState);
    PlayerStateSwim(PlayerStateArg* arg); // 002DD468
    ~PlayerStateSwim(); // 002DD494
    virtual void enter(PlayerStateChange* change); // 002DCAE4 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 002DCC3C v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00547020 v24

    u8 unk64[0xc];
    s32 mLedgeFrames; // 70
    s32 mAccelFrames; // 74
    bool mIsFromDash; // 78
    u8 unk79[0x3];
};
