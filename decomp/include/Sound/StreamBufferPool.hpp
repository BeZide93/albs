#pragma once

#include "Types.hpp"

struct S_004196AC_10;
struct S_0041AB88_;
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }

// 0x4 bytes, as far as is known
struct S_004196AC_10
{
    u8 unk0[0x4];
};

// 0x2 bytes, as far as is known
struct S_0041AB88_
{
    u8 unk0; // 0
    u8 unk1; // 1
};

// 0x18 bytes, as far as is known
class nw::snd::internal::driver::StreamBufferPool
{
public:
    void initialize(void* buffer, u32 size, s32 blockCount); // 00419668
    void finalize(); // 004197A0
    void* alloc(); // 004196EC
    void free(void* block); // 004196AC

    void* mBuffer; // 0
    u32 mBufferSize; // 4
    u32 mBlockSize; // 8
    u32 mBlockCount; // C
    s32 mAllocCount; // 10
    u32 mAllocFlags; // 14
};
