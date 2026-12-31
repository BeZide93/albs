#pragma once

#include "Sound/AudioArchive.hpp"
#include "Sound/MemorySoundArchive.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_00409C60;
namespace nw { namespace snd { class SoundArchive; } }
namespace sead { class MemoryAudioArchive; }

// 0x38 bytes, as far as is known
struct S_00409C60
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
};

// A sound archive that lies in memory as a whole.
// 0x168 bytes, as far as is known
class sead::MemoryAudioArchive : public sead::AudioArchive, public nw::snd::MemorySoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::MemoryAudioArchive, sead::AudioArchive);
    ~MemoryAudioArchive(); // 0049A900
    virtual bool open(const char* path); // 0049A8EC v10
    virtual nw::snd::SoundArchive* getSoundArchive() { return NULL; } // never called: not in the game, v14

};
