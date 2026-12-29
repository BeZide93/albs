#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class BankFileReader; } } }
namespace nw { namespace snd { namespace internal { class VelocityRegionInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveIdTable; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0xc bytes, as far as is known
class nw::snd::internal::BankFileReader
{
public:
    BankFileReader(void* file); // 00410704
    BankFileReader(); // 00410768
    void initialize(void* file); // 00410690
    void finalize(); // 004106E4
    nw::snd::internal::WaveIdTable* getWaveIdTable(); // 0056A6E0
    bool readVelocityRegionInfo(nw::snd::internal::VelocityRegionInfo* info, s32 programNo, s32 key, s32 velocity); // 0056A6FC
    static void* getInfoBlock(nw::ut::BinaryFileHeader* file); // 0056EC9C

    nw::ut::BinaryFileHeader* mFile; // 0
    void* mInfoBlock; // 4
    bool mIsInitialized; // 8
    u8 unk9[0x3];
};
