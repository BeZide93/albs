#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class Plane;
class Ray;

s32 intersectRayPlaneImpl(Ray* ray, Plane* plane, f32* t); // 0068B074
void makeScaleTranslationMatrix(sead::Matrix34f* out, sead::Vector3f* scale, sead::Vector3f* translation); // 0068B134
void constructMatrix34f(sead::Matrix34f* matrix); // 0068B188
