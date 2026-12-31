#pragma once

#include "Sound/EnvStatus.hpp"
#include "System/Byaml.hpp"
#include "Types.hpp"

struct S_0040E6E8;
namespace nw { namespace snd { namespace internal { class EnvGenerator; } } }
namespace nw { namespace snd { namespace internal { class FileInputStream; } } }

// 0x4 bytes, as far as is known
struct S_0040E6E8
{
    S_0040E6E8* unk0; // 0
};

// An open file for reading. Errors stop the game, or are kept as the result if that was asked for.
// 0x20 bytes, as far as is known
class nw::snd::internal::FileInputStream
{
public:
    bool open(const char* path, bool isErrorAllowed); // 0040E588
    bool read(void* buffer, s32 size, s32* outReadSize); // 0040E6E8
    bool seek(s32 offset, s32 origin); // 0040E74C

    nn::fs::FileInputStream mStream; // 0
    s32 mResult; // 18
    bool mIsErrorAllowed; // 1C
    u8 unk1D[0x3];
};

// A sound's volume over time, in decibels: attack, hold, decay, sustain, release.
// 0x1c bytes, as far as is known
class nw::snd::internal::EnvGenerator
{
public:
    void initialize(f32 decibels); // 0040E2D0
    void update(s32 msec); // 0040E3AC
    f32 getValue(); // 0056A148
    nw::snd::internal::EnvGenerator* construct(); // 0040E568
    void setRelease(s32 release); // 0040E318
    void setHold(s32 hold); // 0040E4BC
    void setDecay(s32 decay); // 0040E4DC
    void setAttack(s32 attack); // 0040E554
    void reset(f32 decibels); // 0040E390

    EnvStatus mStatus; // 0
    u8 unk1[0x3];
    f32 mValue; // 4
    f32 mDecay; // 8
    f32 mRelease; // C
    f32 mAttack; // 10
    u16 mHold; // 14
    u16 mHoldCounter; // 16
    u8 mSustain; // 18
    u8 unk19[0x3];
};

extern f32 cSilenceDecibels;
