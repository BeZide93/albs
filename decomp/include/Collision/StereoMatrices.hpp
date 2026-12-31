#pragma once

#include "Gfx/Matrix44f.hpp"

// 0x80 bytes, as far as is known
class StereoMatrices
{
public:
    StereoMatrices(); // 0068C550

    sead::Matrix44f mEyes[2]; // 0
};
