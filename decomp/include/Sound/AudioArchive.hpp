#pragma once

#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class AudioArchive; }

// A sound archive of nw::snd with the memory for its header; kind 0 reads from the game's card, 1 lies in memory, 2 is loaded into it.
// 0x8 bytes, as far as is known
class sead::AudioArchive
{
public:
    SEAD_RTTI_BASE(sead::AudioArchive);
    virtual ~AudioArchive() {} // v08
    virtual bool open(const char* path) { return false; } // pure in the game, v10
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // pure in the game, v14

    u8 mKind; // 4
    u8 unk5[0x3];
};
