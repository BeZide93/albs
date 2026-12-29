#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class ResEmitterSetData; } }

// 0x1c bytes, as far as is known
class nw::eft::ResEmitterSetData
{
public:
    s32 mUserData; // 0
    u8 unk4[0x4];
    s32 mNameOffset; // 8
    const char* mName; // C
    s32 mEmitterNum; // 10
    s32 mEmitterTableOffset; // 14
    u8 unk18[0x4];
};
