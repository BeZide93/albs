#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

struct S_0010C428;
namespace nw { namespace snd { class StartInfo; } }

// 0x58 bytes, as far as is known
struct S_0010C428
{
    u8 unk0[0x48];
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    u8 unk54; // 54
    u8 unk55; // 55
    u8 unk56[0x2];
};

// 0x48 bytes, as far as is known
class nw::snd::StartInfo
{
public:
    u32 mEnableFlags; // 0
    u8 mStartOffsetType; // 4
    u8 unk5[0x3];
    s32 mStartOffset; // 8
    u32 mPlayerId; // C
    s32 mPlayerPriority; // 10
    s32 mActorPlayerId; // 14
    nw::snd::StartInfoSequenceSound mSequenceSoundInfo; // 18
    const char* mStreamFilePath; // 30
    void* mWaveFile; // 34
    u8 unk38[0xc];
    void* mStopCallback; // 44
};
