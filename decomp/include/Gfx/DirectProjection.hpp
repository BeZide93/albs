#pragma once

#include "Gfx/Matrix44f.hpp"
#include "Gfx/Projection.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class DirectProjection; }

// Nintendo's sead::DirectProjection: a view that is given as a finished matrix.
// 0xd4 bytes, as far as is known
class sead::DirectProjection : public sead::Projection
{
public:
    SEAD_RTTI_OVERRIDE(sead::DirectProjection, sead::Projection);
    DirectProjection(); // 00494058
    virtual void vf08(); // 00494100 v08
    virtual void doUpdateMatrix(sead::Matrix44f* matrix); // 0057EEA8 v14
    void setDirectProjectionMatrix(sead::Matrix44f* matrix, s32 posture); // 00493EE0
    void project(sead::Vector3f* outPosition, sead::Vector3f* position); // 0057D2C4
    virtual s32 getProjectionType() { return 0; } // never called: not in the game, v10

    sead::Matrix44f mDirectMatrix; // 94
};
