#pragma once

#include "Sound/AudioArchive.hpp"
#include "Sound/RomAudioArchive_8.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class RomAudioArchive; }

// A sound archive that is read from the game's card as needed.
// 0xc bytes, as far as is known
class sead::RomAudioArchive : public sead::AudioArchive, public sead::RomAudioArchive_8
{
public:
    SEAD_RTTI_OVERRIDE(sead::RomAudioArchive, sead::AudioArchive);
    virtual bool open(const char* path); // 00499800 v10
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // never called: not in the game, v14

};
