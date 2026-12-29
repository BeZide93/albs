#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class EnemyParam;
struct S_002F9EB4_8E0;
struct S_002FA200_40C;
struct S_002FA200_40C_24;
struct S_002FA200_510;

// 0x5 bytes, as far as is known
struct S_002FA200_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_002FA200_40C
{
    u8 unk0[0x24];
    S_002FA200_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002FA200_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_002F9EB4_8E0
{
    u8 unk0[0x4];
};

extern sead::SafeString sEnemySoldierBombHandName;
extern sead::SafeString sEnemySoldierBombAnimNames[12];
extern EnemyParam sEnemySoldierBombParam;
