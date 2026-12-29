#pragma once

#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Types.hpp"

class PlayerAction;

// What the A button would do now, and with which actor.
// 0x20 bytes, as far as is known
class PlayerAction
{
public:
    void reset(); // 00362834

    PlayerActionKind mKind; // 0
    u8 unk1[0x3];
    s32 mActorId; // 4
    ActionInfo mInfo; // 8
};

void destroyActionInfo(); // 00362830
