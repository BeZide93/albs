#pragma once

#include "Types.hpp"

class PlayerTarget;
struct S_C_006E492C_394;
struct S_C_006E492C_39C;

// 0x4 bytes, as far as is known
struct S_C_006E492C_39C
{
    PlayerTarget* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006E492C_394
{
    u8 unk0[0x4];
};

// Something in front of the player that an action may be meant for; the smaller mDistance, the better.
// 0xc bytes, as far as is known
class PlayerTarget
{
public:
    s32 mActorId; // 0
    f32 mDistance; // 4
    s32 mUserData; // 8
};
