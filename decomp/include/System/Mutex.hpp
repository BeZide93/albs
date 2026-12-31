#pragma once

#include "System/Heap.hpp"
#include "Types.hpp"

struct S_00115EF8;
namespace sead { class Mutex; }

// 0x4 bytes, as far as is known
struct S_00115EF8
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
class sead::Mutex : public sead::IDisposer
{
public:
    Mutex(); // 0049BAA8
    ~Mutex(); // 0049BAF8

    u32 mHandle; // 10
};

s32 svcCreateMutex(u32* outHandle, bool isInitiallyLocked); // 00115EF8
