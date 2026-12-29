#pragma once

#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class PlayerArrow;
class PlayerStateArg;
class PlayerStateBow;
class PlayerStateChange;
struct S_0053EEEC;

// 0xc bytes, as far as is known
struct S_0053EEEC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// Draws the bow and shoots; at level 3 three arrows at once.
// 0x84 bytes, as far as is known
class PlayerStateBow : public PlayerState
{
public:
    SEAD_RTTI_OVERRIDE(PlayerStateBow, PlayerState);
    PlayerStateBow(PlayerStateArg* arg); // 0028E3D0
    ~PlayerStateBow(); // 002D5D38
    virtual void enter(PlayerStateChange* change); // 0028E084 v10
    virtual void execute(PlayerStateId state, bool isInEvent); // 0028E210 v14
    virtual s32 getCameraTarget(sead::Vector3f* outPosition); // 0053EEEC v24

    u8 unk64[0xc];
    PlayerArrow* mArrow; // 70
    bool mIsReleased; // 74
    u8 unk75[0x3];
    f32 unk78; // 78
    f32 unk7C; // 7C
    f32 unk80; // 80
};

extern s32 sBowSideArrowAngle;
