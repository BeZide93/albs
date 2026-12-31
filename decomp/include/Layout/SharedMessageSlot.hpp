#pragma once

#include "Event/MessageFlowPlayer.hpp"
#include "Types.hpp"

class MessageWindow;
class SharedWindowEntry;
class SharedWindowTable;
namespace sead { class Heap; }

// The place for message windows, with what the last message left for the next.
// 0x34 bytes, as far as is known
class SharedMessageSlot
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual MessageWindow* create(s16 index); // 0034B918 v08

    SharedWindowTable* mTable; // 4
    sead::Heap* mHeap; // 8
    MessageWindow* mWindow; // C
    s16 mIndex; // 10
    s16 mNumbers[4]; // 12
    u8 unk1A[0x2];
    MessageInfo mString; // 1C
    s32 mEntryNum; // 2C
    SharedWindowEntry* mEntries; // 30
};
