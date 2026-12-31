#include "Actor/Object/ObjEyeBall.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"

bool Shadow::isVisible()
{
    return mVolume->mIsVisible;
}
