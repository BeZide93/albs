#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class KclData;
class KclPrism;

// A triangle as the KCL file has it, without the shape's position, scale and rotation.
// 0x1c bytes, as far as is known
class KclTriangle
{
public:
    void set(KclData* data, KclPrism* prism); // 00433ABC

    KclData* mData; // 0
    KclPrism* mPrism; // 4
    s32 mPrismIndex; // 8
    sead::Vector3f mPosition; // C
    f32 mThickness; // 18
};
