#pragma once

#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// What each of the player's states is like.
// 0x10 bytes, as far as is known
class PlayerStateInfo
{
public:
    PlayerStateGroup mGroup; // 0
    u8 unk1[0x1];
    PlayerAnimId mAnim; // 2
    s32 mFlags; // 4
    sead::SafeString mName; // 8
};
