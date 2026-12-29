#include "Math/VectorCalc.hpp"

#include "Gfx/BillboardUpright.hpp"
#include "Math/Matrix.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

// The rotation that turns one direction into the other; the identity when they are opposite.
bool makeVectorRotation(sead::Quatf* out, sead::Vector3f* from, sead::Vector3f* to)
{
    f32 x = from->x;
    f32 x2 = to->x;
    f32 y = from->y;
    f32 z = from->z;
    f32 y2 = to->y;
    f32 z2 = to->z;
    f32 onePlusCosine = 1.0f + x * x2 + y * y2 + z * z2;
    if (!(1.1920929e-7f >= onePlusCosine)) {
        f32 twoCosHalfAngle = __builtin_sqrtf(onePlusCosine * 2.0f);
        f32 scale = 1.0f / twoCosHalfAngle;
        out->x = (y * z2 - z * y2) * scale;
        out->y = (z * x2 - x * z2) * scale;
        out->z = (x * y2 - y * x2) * scale;
        out->w = twoCosHalfAngle * 0.5f;
        return true;
    }
    f32 x4 = 0.0f;
    f32 x5 = 0.0f;
    f32 x6 = 1.0f;
    out->x = 0.0f;
    out->y = x4;
    out->z = x5;
    out->w = x6;
    return false;
}

f32 normalizeVector(sead::Vector2f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 length = __builtin_sqrtf(x * x + y * y);
    if (!(length > 0.0f)) return length;
    f32 scale = 1.0f / length;
    vector->x = x * scale;
    vector->y = y * scale;
    return length;
}

void sead::Vector3f::setAdd(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = a.y + b.y;
    f32 x3 = a.z + b.z;
    x = a.x + b.x;
    y = x2;
    z = x3;
}

void sead::Vector3f::setSub(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = a.y - b.y;
    f32 x3 = a.z - b.z;
    x = a.x - b.x;
    y = x2;
    z = x3;
}

void multiplyComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->y * b->y;
    f32 x2 = a->z * b->z;
    out->x = a->x * b->x;
    out->y = x;
    out->z = x2;
}

void transformPoint(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* point)
{
    f32 x = point->x;
    f32 y = point->y;
    f32 z = point->z;
    f32 x2 = matrix->m[1][3] + matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][3] + matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][3] + matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void transformVector(sead::Vector3f* out, sead::Matrix33f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void rotateVector(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void divideComponents(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->y / b->y;
    f32 x2 = a->z / b->z;
    out->x = a->x / b->x;
    out->y = x;
    out->z = x2;
}

void sead::Vector3f::setMul(const sead::Vector3f& a, f32 scale)
{
    f32 x2 = a.y * scale;
    f32 x3 = a.z * scale;
    x = a.x * scale;
    y = x2;
    z = x3;
}

void sead::Vector3f::setDiv(const sead::Vector3f& a, f32 divisor)
{
    f32 x2 = 1.0f / divisor;
    f32 x3 = a.y * x2;
    f32 x4 = a.z * x2;
    x = a.x * x2;
    y = x3;
    z = x4;
}

void sead::Vector3f::setMulAdd(f32 scale, const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x2 = b.y + a.y * scale;
    f32 x3 = b.z + a.z * scale;
    x = b.x + a.x * scale;
    y = x2;
    z = x3;
}

f32 sead::Vector3f::normalize()
{
    f32 x2 = x;
    f32 y2 = y;
    f32 z2 = z;
    f32 x3 = __builtin_sqrtf(x2 * x2 + y2 * y2 + z2 * z2);
    if (!(x3 > 0.0f)) return x3;
    f32 x4 = 1.0f / x3;
    x = x2 * x4;
    y = y2 * x4;
    z = z2 * x4;
    return x3;
}

void crossProduct(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    f32 x2 = b->x;
    f32 y2 = b->y;
    f32 z2 = b->z;
    out->x = y * z2 - z * y2;
    out->y = z * x2 - x * z2;
    out->z = x * y2 - y * x2;
}
