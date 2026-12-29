#pragma once

#include "Library/Sound/BlockReference.hpp"
#include "Types.hpp"

struct S_00411438_0;
namespace nw { namespace snd { namespace internal { class WaveArchiveFileHeader; } } }

// 0xc bytes, as far as is known
struct S_00411438_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
class nw::snd::internal::WaveArchiveFileHeader
{
public:
    s32 getFileBlockOffset(); // 0056ACF4
    void* getFileBlock(); // 0056AC94
    s32 getInfoBlockOffset(); // 0056AD24
    void* getInfoBlock(); // 0056ACC8

    u32 mSignature; // 0
    u8 unk4[0x4];
    u32 mVersion; // 8
    u8 unkC[0x8];
    nw::snd::internal::BlockReference mBlocks[2]; // 14
};

extern u32 cWaveArchiveTableSignature;
