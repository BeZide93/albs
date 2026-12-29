#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class FieldMagnetData; } }

// 0x18 bytes, as far as is known
class nw::eft::FieldMagnetData
{
public:
    f32 mPower; // 0
    sead::Vector3f mPosition; // 4
    s32 mAxisFlags; // 10
    bool mFollowsEmitter; // 14
    u8 unk15[0x3];
};
