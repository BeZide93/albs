#pragma once

#include "Types.hpp"

class CallForwarder;
struct S_C_006D1A70_4;
struct S_C_006D1A70_4_0;

// 0x20 bytes, as far as is known
struct S_C_006D1A70_4_0
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
};

// 0x4 bytes, as far as is known
struct S_C_006D1A70_4
{
    S_C_006D1A70_4_0* unk0; // 0
};

// The particle effects' heap (nw::eft::Heap): passes both calls on to the heap it holds.
// 0x8 bytes, as far as is known
class CallForwarder
{
public:
    CallForwarder(); // 001DB504
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* vf08(s32 size, s32 alignment); // 001DB4F4 v08
    virtual void vf0C(void* memory); // 001DB4E4 v0C

    S_C_006D1A70_4* unk4; // 4
};
