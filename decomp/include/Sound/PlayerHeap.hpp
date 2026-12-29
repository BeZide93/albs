#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Sound/SoundMemoryAllocatable.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundPlayer; } }
namespace nw { namespace snd { namespace internal { class PlayerHeap; } } }

// Memory for what one sound of a player loads; it is only filled up, and cleared in one go for the next sound.
// 0x24 bytes, as far as is known
class nw::snd::internal::PlayerHeap : public nw::snd::SoundMemoryAllocatable
{
public:
    PlayerHeap(); // 0040E82C
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* alloc(u32 size); // 0040E7C8 v08
    bool create(void* buffer, u32 size); // 0040E800
    void clear(); // 0040E7F4

    s32 unk4; // 4
    nw::snd::SoundPlayer* mSoundPlayer; // 8
    void* mStart; // C
    void* mEnd; // 10
    void* mCurrent; // 14
    u8 mState; // 18
    u8 unk19[0x3];
    nw::ut::internal::LinkListNode mSoundPlayerLink; // 1C
};
