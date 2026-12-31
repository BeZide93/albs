#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace eft { class StripeHistory; } }

// 0x58 bytes, as far as is known
class nw::eft::StripeHistory
{
public:
    sead::Vector3f mPosition; // 0
    f32 mScale; // C
    sead::Matrix34f mEmitterMatrix; // 10
    sead::Vector3f mSide; // 40
    sead::Vector3f mDirection; // 4C
};
