#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace xlink { class BoneSLink; }

// 0x8 bytes, as far as is known
class xlink::BoneSLink
{
public:
    s32 mAssetIndex; // 0
    sead::Matrix34f* mMatrix; // 4
};
