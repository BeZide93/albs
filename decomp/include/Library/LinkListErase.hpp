#pragma once

#include "Types.hpp"

class CommandBuffer;
struct S_003E696C;
struct S_003E696C_4;
struct S_003E6AA8;
struct S_003E6AA8_;
namespace nw { namespace font { class CommandBuffer; } }

// 0x10 bytes, as far as is known
class nw::font::CommandBuffer
{
public:
    CommandBuffer(); // 003E6A90
    void initialize(void* buffer, s32 capacity, u8 a3); // 003E6A30
    void add(void* commands, s32 size); // 003E6A04
    void align(s32 alignment); // 003E6A5C

    void* mBuffer; // 0
    s32 mSize; // 4
    s32 mCapacity; // 8
    u8 unkC; // C
    u8 unkD[0x3];
};

// 0x4 bytes, as far as is known
struct S_003E6AA8_
{
    u8 unk0[0x4];
};

// 0x5 bytes, as far as is known
struct S_003E6AA8
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_003E696C
{
    S_003E696C* unk0; // 0
    S_003E696C_4* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003E696C_4
{
    S_003E696C* unk0; // 0
};

namespace nw { namespace ut { void snprintf(const char* buffer, u32 size, u32 maxLength, const char* format, ...); } } // 003E6AA8
