#pragma once

#include "Types.hpp"

struct S_003DFC88;
struct S_003DFDD8_40;
namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class AuxBusData; } }

// The 160 samples of a frame for each of an auxiliary bus's four channels.
// 0x10 bytes, as far as is known
class nn::snd::AuxBusData
{
public:
    s32* mFrontLeft; // 0
    s32* mFrontRight; // 4
    s32* mRearLeft; // 8
    s32* mRearRight; // C
};

// 0x8 bytes, as far as is known
struct S_003DFC88
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003DFDD8_40
{
    u8 unk0[0x4];
};

// Where the decoding of compressed samples stands.
// 0x6 bytes, as far as is known
class nn::snd::AdpcmContext
{
public:
    u16 mPredictorScale; // 0
    s16 mPreviousSample; // 2
    s16 mSecondPreviousSample; // 4
};

namespace nn { namespace snd { void wakeUp(); } } // 003DFCC8
