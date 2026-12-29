#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

// How a texture is laid over a model: moved, turned and scaled, or projected by a camera.
// 0x18 bytes, as far as is known
class H3dTexCoord
{
public:
    u8 mFlags; // 0
    u8 mTransformKind; // 1
    u8 mMapping; // 2
    s8 mCameraIndex; // 3
    sead::Vector2f mScale; // 4
    f32 mRotation; // C
    sead::Vector2f mTranslation; // 10
};
