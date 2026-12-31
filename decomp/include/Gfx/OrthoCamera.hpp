#pragma once

#include "Gfx/LookAtCamera.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class OrthoCamera; }
namespace sead { class OrthoProjection; }

// Nintendo's sead::OrthoCamera: looks straight at the middle of an orthographic projection.
// 0x58 bytes, as far as is known
class sead::OrthoCamera : public sead::LookAtCamera
{
public:
    SEAD_RTTI_OVERRIDE(sead::OrthoCamera, sead::LookAtCamera);
    OrthoCamera(sead::OrthoProjection* projection); // 0048B130
    OrthoCamera(sead::Vector2f* position, f32 z); // 0048B204
    OrthoCamera(); // 0048B2A8
    void setByOrthoProjection(sead::OrthoProjection* projection); // 0048B0A0

};
