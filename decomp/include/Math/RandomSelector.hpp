#pragma once

#include "System/Container.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class RandomSelector;
class RandomSelectorEntry;
struct S_0036CF6C_10;
struct S_0036CF6C_C;

// Picks one of its values at random; a value with a higher weight comes up more often.
// 0x18 bytes, as far as is known
class RandomSelector
{
public:
    RandomSelector(s32 numMax); // 0036CF6C
    void clear(); // 0036CF20
    void add(s32 value, f32 weight); // 0036CF2C
    s32 select(sead::Random* random); // 0036CE40

    s32 mNum; // 0
    sead::PtrArray<RandomSelectorEntry> mEntries; // 4
    RandomSelectorEntry* mFreeEntry; // 10
    RandomSelectorEntry* mEntryBuffer; // 14
};

// 0xc bytes, as far as is known
struct S_0036CF6C_10
{
    S_0036CF6C_10* unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x4];
};

// 0x4 bytes, as far as is known
struct S_0036CF6C_C
{
    S_0036CF6C_10* unk0; // 0
};
