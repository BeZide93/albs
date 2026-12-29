#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchivePlayer; } }
namespace nw { namespace snd { namespace internal { class SequenceNoteOnCallback; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer; } } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::SequenceNoteOnCallback
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual nw::snd::internal::driver::Channel* noteOn(nw::snd::internal::driver::SequenceSoundPlayer* player, s32 bankIndex, nw::snd::internal::driver::NoteOnInfo* info); // 0040B738 v08

    nw::snd::SoundArchivePlayer* mSoundArchivePlayer; // 4
};
