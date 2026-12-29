#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerStateArg;
class PlayerStateChange;
class PlayerStateSandRod;
struct S_0024F10C_42C;
struct S_005572E0;

// 0x30 bytes, as far as is known
struct S_0024F10C_42C
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0xc bytes, as far as is known
struct S_005572E0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// The player raises, fires and removes the pillars of the sand rod.
// 0x74 bytes, as far as is known
class PlayerStateSandRod : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateSandRod, PlayerState);
    PlayerStateSandRod(PlayerStateArg* arg); // 003665B4
    ~PlayerStateSandRod(); // 003665D4
    virtual void enter(PlayerStateChange* change); // 00366158 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 003662C8 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 005572E0 v24

    u8 unk64[0xc];
    s32 unk70; // 70
};

extern s32 cActorId_ObjSandRod;
