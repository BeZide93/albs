#pragma once

#include "Types.hpp"

class PlayerStateMgr;

// 0x18 bytes, as far as is known
struct S_00291EB8
{
    u8 unk0[0x14];
    PlayerStateMgr* unk14; // 14
};
