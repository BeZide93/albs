#pragma once

#include "Sound/AudioRenderer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class MmlParser; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class MmlSequenceTrackAllocator; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceTrack; } } } }

// 0xc bytes, as far as is known
class nw::snd::internal::driver::MmlSequenceTrackAllocator
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual nw::snd::internal::driver::SequenceTrack* allocTrack(nw::snd::internal::driver::SequenceSoundPlayer* player); // 0041C998 v08
    virtual void freeTrack(nw::snd::internal::driver::SequenceTrack* track); // 0041C9D0 v0C
    virtual s32 getAllocatableTrackCount(); // 0056F12C v10
    void create(void* buffer, u32 size); // 0041D790
    void destroy(void* buffer, u32 size); // 0041D7F4

    nw::snd::internal::driver::MmlParser* mParser; // 4
    nw::snd::internal::PoolImpl mTrackPool; // 8
};
