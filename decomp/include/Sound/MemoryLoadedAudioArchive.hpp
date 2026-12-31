#pragma once

#include "Sound/AudioArchive.hpp"
#include "Sound/MemoryLoadedAudioArchive_8.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class MemoryLoadedAudioArchive; }

// 0xc bytes, as far as is known
class sead::MemoryLoadedAudioArchive : public sead::AudioArchive, public sead::MemoryLoadedAudioArchive_8
{
public:
    SEAD_RTTI_OVERRIDE(sead::MemoryLoadedAudioArchive, sead::AudioArchive);
    virtual bool open(const char* path); // 004990C8 v10
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // never called: not in the game, v14

};
