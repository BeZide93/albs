#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveIdTable; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundDataRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundFileInfoBlock; } } }

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveSoundFileInfoBlock
{
public:
    nw::snd::internal::WaveSoundDataRecord* getWaveSoundData(s32 index); // 0056A2BC
    nw::snd::internal::WaveIdTable* getWaveIdTable(); // 0056A2B0

    u8 unk0[0x4];
    s32 mWaveIdTableOffset; // 4
    u8 unk8[0x4];
    s32 mWaveSoundTableOffset; // C
};
