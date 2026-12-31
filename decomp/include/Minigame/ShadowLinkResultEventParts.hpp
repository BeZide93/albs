#pragma once

#include "Types.hpp"

class PlayerMgr;
class SRCResult;
struct S_001DBD54_24;
struct S_001DBD54_2C;
struct S_00520DF0;
struct S_00520E08;
struct S_00520E08_38;

// 0x4 bytes, as far as is known
struct S_001DBD54_24
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001DBD54_2C
{
    PlayerMgr* unk0; // 0
};

// 0x38 bytes, as far as is known
struct S_00520DF0
{
    u8 unk0[0x34];
    SRCResult* unk34; // 34
};

// 0x3c bytes, as far as is known
struct S_00520E08
{
    u8 unk0[0x38];
    S_00520E08_38* unk38; // 38
};

// 0xf bytes, as far as is known
struct S_00520E08_38
{
    u8 unk0[0xd];
    u8 unkD; // D
    u8 unkE; // E
};
