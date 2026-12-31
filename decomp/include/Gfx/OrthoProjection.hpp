#pragma once

#include "Gfx/Projection.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class RenderViewport;
namespace sead { class Matrix44f; }
namespace sead { class OrthoProjection; }
namespace sead { class Viewport; }

// Nintendo's sead::OrthoProjection: a view without perspective.
// 0xac bytes, as far as is known
class sead::OrthoProjection : public sead::Projection
{
public:
    SEAD_RTTI_OVERRIDE(sead::OrthoProjection, sead::Projection);
    OrthoProjection(RenderViewport* viewport, f32 near, f32 far); // 004927C8
    OrthoProjection(f32 near, f32 far, f32 top, f32 bottom, f32 left, f32 right); // 00492888
    OrthoProjection(); // 004928E8
    virtual void doUpdateMatrix(sead::Matrix44f* matrix); // 0057EAFC v14
    void setByViewport(sead::Viewport* viewport); // 00492780
    virtual s32 getProjectionType() { return 0; } // never called: not in the game, v10

    f32 mNear; // 94
    f32 mFar; // 98
    f32 mTop; // 9C
    f32 mBottom; // A0
    f32 mLeft; // A4
    f32 mRight; // A8
};
