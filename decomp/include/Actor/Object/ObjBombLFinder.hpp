#pragma once

#include "Types.hpp"

class Actor;
class ObjBombL;
class ObjBombLFinder;
struct S_C_006D778C_8;

// 0x4 bytes, as far as is known
struct S_C_006D778C_8
{
    u8 unk0[0x4];
};

// Finds and counts the big bombs that have a parent, so that only one is made.
// 0xc bytes, as far as is known
class ObjBombLFinder
{
public:
    virtual bool isBombWithParent(Actor* actor); // 0026DE44 v00

    ObjBombL* mBomb; // 4
    s32 mCount; // 8
};
