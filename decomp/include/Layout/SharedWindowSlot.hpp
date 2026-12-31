#pragma once

#include "Types.hpp"

class LayoutWindow;
struct S_C_006DAB00_4;
struct S_C_006DAB00_4_4;
struct S_C_006DAB00_8;
struct S_C_006DAB00_8_0;
class SharedWindowSlot;
class SharedWindowTable;
namespace sead { class Heap; }

// 0x2c bytes, as far as is known
struct S_C_006DAB00_8_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_C_006DAB00_8
{
    S_C_006DAB00_8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_C_006DAB00_4
{
    s32 unk0; // 0
    S_C_006DAB00_4_4* unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006DAB00_4_4
{
    s32 unk0; // 0
    u8 unk4[0x4];
};

// Place for windows that share one heap: only one of them is there at a time.
// 0x1c bytes, as far as is known
class SharedWindowSlot
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual LayoutWindow* create(s16 index); // 0029E18C v08

    SharedWindowTable* mTable; // 4
    sead::Heap* mHeap; // 8
    LayoutWindow* mWindow; // C
    s16 mIndex; // 10
    u8 unk12[0x2];
    s32 mEntryNum; // 14
    void* mEntries; // 18
};
