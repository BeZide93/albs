#pragma once

#include "Gfx/Projection.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class FrustumProjection; }
namespace sead { class Matrix44f; }

// Nintendo's sead::FrustumProjection: a view with perspective, given by the edges of its near plane.
// 0xac bytes, as far as is known
class sead::FrustumProjection : public sead::Projection
{
public:
    SEAD_RTTI_OVERRIDE(sead::FrustumProjection, sead::Projection);
    FrustumProjection(); // 00494EC0
    virtual void doUpdateMatrix(sead::Matrix44f* matrix); // 0057EFC0 v14
    void setTBLR(f32 top, f32 bottom, f32 left, f32 right); // 00494EAC
    virtual s32 getProjectionType() { return 0; } // never called: not in the game, v10

    f32 mNear; // 94
    f32 mFar; // 98
    f32 mTop; // 9C
    f32 mBottom; // A0
    f32 mLeft; // A4
    f32 mRight; // A8
};
