#include "Actor/Player/PlayerObject.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Math/Vector.hpp"

sead::Vector3f* PlayerObject::getWallPosition()
{
    return &mWallTracer->mPosition;
}
