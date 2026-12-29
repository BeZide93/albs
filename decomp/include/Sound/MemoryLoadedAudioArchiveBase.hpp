#pragma once

#include "Sound/AudioArchive.hpp"
#include "Sound/ErrorTolerantSoundArchive.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class Heap; }
namespace sead { class MemoryLoadedAudioArchiveBase; }

// 0x1ac bytes, as far as is known
class sead::MemoryLoadedAudioArchiveBase : public sead::AudioArchive, public nw::snd::ErrorTolerantSoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::MemoryLoadedAudioArchiveBase, sead::AudioArchive);
    ~MemoryLoadedAudioArchiveBase(); // 00689B68
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // never called: not in the game, v14

    sead::Heap* mHeap; // 19C
    void* mInfoBlock; // 1A0
    void* mStringBlock; // 1A4
    bool mLoadsStrings; // 1A8
    u8 unk1A9[0x3];
};
