#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundFileSet; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundStartInfo; } } } }

// 0xc bytes, as far as is known
class nw::snd::internal::driver::WaveSoundFileSet
{
public:
    void* mWaveSoundFile; // 0
    void* mWaveFile; // 4
    s8 mWaveType; // 8
    u8 unk9[0x3];
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::WaveSoundStartInfo
{
public:
    s32 mIndex; // 0
    u8 mStartOffsetType; // 4
    u8 unk5[0x3];
    s32 mStartOffset; // 8
};
