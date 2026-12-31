#pragma once

#include "Types.hpp"

class PlayerObject;

// Counts how long the player has no life left; after five seconds they are put back to a safe point.
// 0xc bytes, as far as is known
class DeadTimer
{
public:
    DeadTimer(PlayerObject* player); // 00377354
    bool isOver(); // 005591A0
    void update(bool isInEvent); // 00377308
    void reset(); // 003772FC

    u8 unk0[0x4];
    PlayerObject* mPlayer; // 4
    s32 mFrames; // 8
};
