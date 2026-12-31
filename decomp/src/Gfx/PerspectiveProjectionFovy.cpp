#include "Gfx/PerspectiveProjectionFovy.hpp"

#include "Gfx/PerspectiveProjection.hpp"
#include "Math/FloatFunctions.hpp"
#include "Types.hpp"

void sead::PerspectiveProjection::setFovy(f32 fovy)
{
    f32 x = fovy * 0.5f;
    mAngle = fovy;
    mFovySin = sinF(x);
    mFovyCos = cosF(x);
    mFovyTan = tanF(x);
    mIsDirty = true;
}
