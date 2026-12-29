#pragma once

#include "Gfx/Projection.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class Matrix44f; }
namespace sead { class PerspectiveProjection; }

// Nintendo's sead::PerspectiveProjection: a view with perspective, given by the angle of its height.
// 0xb8 bytes, as far as is known
class sead::PerspectiveProjection : public sead::Projection
{
public:
    SEAD_RTTI_OVERRIDE(sead::PerspectiveProjection, sead::Projection);
    PerspectiveProjection(f32 near, f32 far, f32 fovy, f32 aspect); // 00498564
    PerspectiveProjection(); // 00498624
    virtual void doUpdateMatrix(sead::Matrix44f* matrix); // 0057F6C0 v14
    void set(f32 near, f32 far, f32 fovy, f32 aspect); // 0049840C
    void setTBLR(f32 top, f32 bottom, f32 left, f32 right); // 00498470
    void setFovy(f32 fovy); // 00498514
    virtual s32 getProjectionType() { return 0; } // never called: not in the game, v10

    f32 mNear; // 94
    f32 mFar; // 98
    f32 mAngle; // 9C
    f32 mFovySin; // A0
    f32 mFovyCos; // A4
    f32 mFovyTan; // A8
    f32 mAspect; // AC
    sead::Vector2f mOffset; // B0
};
