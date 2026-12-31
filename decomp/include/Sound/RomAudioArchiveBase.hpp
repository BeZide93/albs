#pragma once

#include "Sound/AudioArchive.hpp"
#include "Sound/RomSoundArchive.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class Heap; }
namespace sead { class RomAudioArchiveBase; }

// 0x1ac bytes, as far as is known
class sead::RomAudioArchiveBase : public sead::AudioArchive, public nw::snd::RomSoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::RomAudioArchiveBase, sead::AudioArchive);
    ~RomAudioArchiveBase(); // 00689BD8
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // never called: not in the game, v14

    sead::Heap* mHeap; // 19C
    void* mInfoBlock; // 1A0
    void* mStringBlock; // 1A4
    bool mLoadsStrings; // 1A8
    u8 unk1A9[0x3];
};
