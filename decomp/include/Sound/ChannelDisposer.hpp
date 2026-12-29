#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

struct S_C_006F0900_C;
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class ChannelDisposer; } } } }

// 0x1a4 bytes, as far as is known
struct S_C_006F0900_C
{
    u8 unk0[0x130];
    u8 unk130; // 130
    u8 unk131; // 131
    u8 unk132; // 132
    u8 unk133[0x65];
    s32 unk198; // 198
    s32 unk19C; // 19C
    nw::snd::internal::driver::Channel* unk1A0; // 1A0
};

// 0x10 bytes, as far as is known
class nw::snd::internal::driver::ChannelDisposer
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void invalidateData(void* start, void* end); // 0041D290 v08

    nw::ut::internal::LinkListNode mDisposeLink; // 4
    nw::snd::internal::driver::Channel* mChannel; // C
};
