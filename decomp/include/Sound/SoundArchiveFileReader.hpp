#pragma once

#include "Types.hpp"

struct S_0041361C;
struct S_00413628;
struct S_0041365C_4;
namespace nw { namespace snd { namespace internal { class SequenceLabelTable; } } }
namespace nw { namespace snd { namespace internal { class SequenceSoundFileReader; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0x3c bytes, as far as is known
struct S_0041365C_4
{
    u8 unk0[0x38];
    s32 unk38; // 38
};

// 0x8 bytes, as far as is known
struct S_0041361C
{
    u8 unk0[0x8];
};

// 0x8 bytes, as far as is known
struct S_00413628
{
    u8 unk0[0x8];
};

// 0xc bytes, as far as is known
class nw::snd::internal::SequenceSoundFileReader
{
public:
    SequenceSoundFileReader(void* file); // 0041365C
    bool getOffsetByLabel(const char* label, u32* outOffset); // 0056BAF0
    static void* getDataBlock(nw::ut::BinaryFileHeader* file); // 0056BA1C
    static void* getLabelBlock(nw::ut::BinaryFileHeader* file); // 0056BA88

    void* mFile; // 0
    void* mData; // 4
    nw::snd::internal::SequenceLabelTable* mLabels; // 8
};

namespace nw { namespace snd { namespace internal { namespace driver { f32 getRandomLfo(f32 phase); } } } } // 004136CC
namespace nw { namespace snd { namespace internal { namespace driver { f32 getSquareLfo(f32 phase); } } } } // 004136EC
namespace nw { namespace snd { namespace internal { namespace driver { f32 getTriangleLfo(f32 phase); } } } } // 00413708
namespace nw { namespace snd { namespace internal { namespace driver { void getSawLfo(f32 phase); } } } } // 00413768
namespace nw { namespace snd { namespace internal { namespace driver { void getSineLfo(f32 phase); } } } } // 0041376C
