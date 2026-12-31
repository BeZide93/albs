#pragma once

#include "Types.hpp"

struct S_0041C320_0;
namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundFileSet; } } } }

// 0x10 bytes, as far as is known
struct S_0041C320_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x2c bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundFileSet
{
public:
    void* mSequenceFile; // 0
    void* mBankFiles[4]; // 4
    void* mWaveArchiveFiles[4]; // 14
    bool mIsLoadIndividual[4]; // 24
    s32 mSequenceOffset; // 28
};
