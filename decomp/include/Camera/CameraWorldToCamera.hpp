#pragma once

#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Camera; }

// 0x34 bytes, as far as is known
class sead::Camera
{
public:
    SEAD_RTTI_BASE(sead::Camera);
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void doUpdateMatrix(sead::Matrix34f* matrix) = 0; // v10
    void getUpVectorByMatrix(sead::Vector3f* out); // 00580160
    void getLookVectorByMatrix(sead::Vector3f* out); // 00580170
    void getRightVectorByMatrix(sead::Vector3f* out); // 00580180
    sead::Vector3f* worldPosToCameraPos(sead::Vector3f* out, sead::Vector3f* position); // 005801EC

    sead::Matrix34f mMatrix; // 4
};
