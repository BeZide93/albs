#pragma once

#include "Types.hpp"

struct S_0056AA80_3C;
struct S_0056AA80_44;
namespace nw { namespace snd { namespace internal { class GroupItemLocationInfo; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::GroupItemLocationInfo
{
public:
    u32 mFileId; // 0
    void* mAddress; // 4
};

// 0x4 bytes, as far as is known
struct S_0056AA80_44
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0056AA80_3C
{
    u8 unk0[0x4];
};
