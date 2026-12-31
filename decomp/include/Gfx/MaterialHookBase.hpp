#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class MaterialHookBase;
struct S_C_006F552C_1C;

// 0xc bytes, as far as is known
struct S_C_006F552C_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Is called when a mesh writes its material, and can add commands of its own.
// 0x3c bytes, as far as is known
class MaterialHookBase : public sead::IDisposer
{
public:
    ~MaterialHookBase(); // 00688A58

    sead::ListNode mListNode; // 10
    u8 unk18[0x4];
    sead::ListImpl* mList; // 1C
    u8 unk20[0x18];
    bool mIsRegistered; // 38
    u8 unk39[0x3];
};
