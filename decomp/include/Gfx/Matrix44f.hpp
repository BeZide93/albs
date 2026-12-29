#pragma once

#include "Types.hpp"

namespace sead { class Matrix44f; }

// 0x40 bytes, as far as is known
class sead::Matrix44f
{
public:
    Matrix44f(); // 0068B18C
    void makeIdentity(); // 00115B3C
    void setInverse(sead::Matrix44f* matrix); // 00492298
    void transpose(); // 00115A90
    void setTranspose(sead::Matrix44f* matrix); // 00115AC8
    void makeZero(); // 00115B14

    f32 m[4][4]; // 0
};
