#include "Library/FallbackFont.hpp"

#include "Camera/CameraWorldToCamera.hpp"
#include "Gfx/Projection.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

f32 sead::NullFont::getCharWidth()
{
    return 12.0f;
}

void sead::NullFont::end()
{

}

void sead::NullFont::begin()
{

}

void sead::NullFont::print(sead::Projection* projection, sead::Camera* camera, sead::Matrix34f* matrix, sead::Color4f* color, const char16* text, s32 length)
{

}

f32 sead::NullFont::getHeight()
{
    return 16.0f;
}
