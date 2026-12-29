#pragma once

#include "Math/Vector.hpp"

namespace xlink { class BoneELink; }

// 0x8 bytes, as far as is known
class xlink::BoneELink
{
public:
    sead::Matrix34f* mMatrix; // 0
    sead::Vector3f* mPosition; // 4
};
