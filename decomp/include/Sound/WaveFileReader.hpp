#pragma once

#include "Types.hpp"

struct S_00410790_0;
namespace nw { namespace snd { namespace internal { class WaveFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0xc bytes, as far as is known
class nw::snd::internal::WaveFileReader
{
public:
    WaveFileReader(void* file, s8 waveType); // 00410790
    bool readWaveInfo(nw::snd::internal::WaveInfo* info); // 0056A888
    static void* getInfoBlock(nw::ut::BinaryFileHeader* file); // 0056F1C4
    static void* getDataBlock(nw::ut::BinaryFileHeader* file); // 0056F15C

    nw::ut::BinaryFileHeader* mFile; // 0
    void* mDataAddress; // 4
    u8 mWaveType; // 8
    u8 unk9[0x3];
};

// 0x18 bytes, as far as is known
struct S_00410790_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2[0x2];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x4];
    s32 unk14; // 14
};
