#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

// 0x10 bytes, as far as is known
class DoorCheck
{
public:
    s32 mActorId; // 0
    bool mIsCounted; // 4
    u8 unk5[0x3];
    sead::ListNode mListNode; // 8
};
