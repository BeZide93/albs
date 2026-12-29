#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class PlayerInfo; } }
namespace nw { namespace snd { class Sound3DInfo; } }

// 0x8 bytes, as far as is known
class nw::snd::PlayerInfo
{
public:
    s32 mPlayableSoundCount; // 0
    u32 mHeapSize; // 4
};

// 0xc bytes, as far as is known
class nw::snd::Sound3DInfo
{
public:
    s32 mFlags; // 0
    f32 mDecayRatio; // 4
    u8 mDecayCurve; // 8
    u8 mDopplerFactor; // 9
    u8 unkA[0x2];
};
