#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundActor; } }
namespace nw { namespace snd { namespace internal { class BasicSound; } } }
namespace nw { namespace snd { namespace internal { class ExternalSoundPlayer; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::ExternalSoundPlayer
{
public:
    ExternalSoundPlayer(); // 0010D3B0
    bool appendSound(nw::snd::internal::BasicSound* sound); // 00412744
    bool canPlaySound(s32 startPriority); // 00412814
    nw::snd::internal::BasicSound* getLowestPrioritySound(); // 004128D8
    void finalize(nw::snd::SoundActor* actor); // 00412924
    void removeSound(nw::snd::internal::BasicSound* sound); // 0040D9FC
    void setPlayableSoundCount(s32 count); // 00412868

    nw::ut::internal::LinkListImpl mSoundList; // 0
    s32 mPlayableSoundCount; // C
};
