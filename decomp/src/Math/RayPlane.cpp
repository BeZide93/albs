#include "Math/RayPlane.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// As intersectRayPlane.
s32 intersectRayPlaneImpl(Ray* ray, Plane* plane, f32* t)
{
    f32 x = plane->mNormal.x;
    f32 y = plane->mNormal.y;
    f32 z = plane->mNormal.z;
    f32 approach = ray->mDirection.x * x + ray->mDirection.y * y + ray->mDirection.z * z;
    if (-1.1920929e-7f <= approach && approach <= 1.1920929e-7f) {
        f32 distance = x * ray->mOrigin.x + y * ray->mOrigin.y + z * ray->mOrigin.z - plane->mDistance;
        return distance >= -1.1920929e-7f && distance <= 1.1920929e-7f ? 3 : 0;
    }
    if (t) *t = -(x * ray->mOrigin.x + y * ray->mOrigin.y + z * ray->mOrigin.z - plane->mDistance) / approach;
    return 1;
}

void makeScaleTranslationMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* translation)
{
    out->m[0][0] = scale->x;
    out->m[1][0] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[0][1] = 0.0f;
    out->m[1][1] = scale->y;
    out->m[2][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[1][2] = 0.0f;
    out->m[2][2] = scale->z;
    out->m[0][3] = translation->x;
    out->m[1][3] = translation->y;
    out->m[2][3] = translation->z;
}

void constructMatrix34f(sead::Matrix34f* matrix)
{

}

sead::Matrix44f::Matrix44f()
{

}
