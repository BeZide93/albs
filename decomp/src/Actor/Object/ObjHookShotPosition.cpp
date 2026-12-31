#include "Actor/Object/ObjHookShot.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool ObjHookShot::getPosition(sead::Vector3f* out)
{
    f32 x = mPosition.x;
    f32 y = mPosition.y;
    out->z = mPosition.z;
    out->x = x;
    out->y = y;
    return true;
}
