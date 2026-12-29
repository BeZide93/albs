#pragma once

#include "Math/Vector.hpp"

// 0x24 bytes, as far as is known
class H3dTransform
{
public:
    sead::Vector3f mScale; // 0
    sead::Vector3f mRotation; // C
    sead::Vector3f mTranslation; // 18
};
