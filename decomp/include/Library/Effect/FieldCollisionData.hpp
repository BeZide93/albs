#pragma once

#include "Types.hpp"

namespace nw { namespace eft { class FieldCollisionData; } }

// 0xc bytes, as far as is known
class nw::eft::FieldCollisionData
{
public:
    u16 mType; // 0
    u16 mIsWorld; // 2
    f32 mHeight; // 4
    f32 mBounceRatio; // 8
};
