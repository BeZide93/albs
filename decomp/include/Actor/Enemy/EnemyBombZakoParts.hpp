#pragma once

#include "Types.hpp"

class EnemyParam;

// 0x2e bytes, as far as is known
struct S_00203918
{
    u8 unk0[0x2a];
    s16 unk2A; // 2A
    s16 unk2C; // 2C
};

extern s32 sEnemyBombZakoFloatStep;
extern EnemyParam sEnemyBombZakoParam;
