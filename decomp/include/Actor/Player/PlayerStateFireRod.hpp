#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateFireRod;
struct S_00557208;

// 0xc bytes, as far as is known
struct S_00557208
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x74 bytes, as far as is known
class PlayerStateFireRod : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateFireRod, PlayerState);
    PlayerStateFireRod(PlayerStateArg* arg); // 00366118
    ~PlayerStateFireRod(); // 0036613C
    virtual void enter(PlayerStateChange* change); // 00365E40 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 00365EE0 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 00557208 v24

    u8 unk64[0xc];
    u8 unk70; // 70
    bool mIsReleased; // 71
    u8 unk72[0x2];
};
