#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Types.hpp"

f32 ObjFlatLightArrow::getWallSpeed()
{
    return mDirection.x > 0.0f ? 0.2f : -0.2f;
}
