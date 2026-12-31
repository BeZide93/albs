#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateIceRod;
struct S_0051131C;
struct S_00553584;

// 0xc bytes, as far as is known
struct S_0051131C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00553584
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The player holds the ice rod up, with the ice waiting above, and swings it when the button is let go.
// 0x74 bytes, as far as is known
class PlayerStateIceRod : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateIceRod, PlayerState);
    PlayerStateIceRod(PlayerStateArg* arg); // 00347F08
    ~PlayerStateIceRod(); // 00347F28
    virtual void enter(PlayerStateChange* change); // 00347B98 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00347D08 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00553584 v24

    u8 unk64[0xc];
    s32 unk70; // 70
};
