#pragma once

#include "Types.hpp"

struct S_00411EB4_0;
struct S_00412404_0;
namespace nw { namespace snd { class SoundMemoryAllocatable; } }
namespace nw { namespace snd { namespace internal { class GroupItemInfoEx; } } }
namespace nw { namespace snd { namespace internal { class InfoTable; } } }

// 0xc bytes, as far as is known
struct S_00411EB4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Whatever can give memory for loaded files: a player's heap or the game's sound heap.
// 0x4 bytes, as far as is known
class nw::snd::SoundMemoryAllocatable
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void* alloc(u32 size) = 0; // v08

};

// 0xc bytes, as far as is known
struct S_00412404_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
class nw::snd::internal::GroupItemInfoEx
{
public:
    u32 mItemId; // 0
    u32 mLoadFlags; // 4
};

// 0x4 bytes, as far as is known
class nw::snd::internal::InfoTable
{
public:
    u32 mCount; // 0
};
