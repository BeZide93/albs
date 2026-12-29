#include "Math/VectorMath.hpp"

#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Turns around X, then around Y.
void makeRotationXY(sead::Matrix33f* out, s32 angleX, s32 angleY)
{
    f32 sinY;
    f32 sinX;
    f32 cosY;
    s32 cosX[2];
    sinCos(&sinY, &cosY, angleY);
    sinX = 0.0f;
    field<f32>(cosX, 0x0) = 1.0f;
    out->m[0][0] = cosY;
    out->m[1][0] = 0.0f;
    out->m[2][0] = -sinY;
    if (angleX != 0) sinCos(&sinX, (f32*)cosX, angleX);
    f32 sinX2 = sinX;
    f32 sinY2 = sinY;
    out->m[0][1] = sinX2 * sinY2;
    f32 x9 = field<f32>(cosX, 0x0);
    out->m[1][1] = x9;
    f32 cosY2 = cosY;
    out->m[1][2] = -sinX2;
    out->m[0][2] = x9 * sinY2;
    out->m[2][1] = sinX2 * cosY2;
    out->m[2][2] = x9 * cosY2;
}

// Turns around X, then around Y, and moves to the position.
void makeMatrix(sead::Matrix34f* matrix, s32 angleX, s32 angleY, sead::Vector3f* position)
{
    f32 sinY;
    f32 sinX;
    f32 cosY;
    f32 cosX;
    f32 x;
    sinCos(&sinY, &cosY, angleY);
    matrix->m[0][3] = position->x;
    matrix->m[1][3] = position->y;
    matrix->m[2][3] = position->z;
    sinX = 0.0f;
    cosX = 1.0f;
    matrix->m[0][0] = cosY;
    matrix->m[1][0] = 0.0f;
    matrix->m[2][0] = -sinY;
    if (angleX != 0) sinCos(&sinX, &cosX, angleX);
    f32 sinX2 = sinX;
    f32 sinY2 = sinY;
    matrix->m[0][1] = sinX2 * sinY2;
    f32 cosX2 = cosX;
    matrix->m[1][1] = cosX2;
    f32 cosY2 = cosY;
    matrix->m[1][2] = -sinX2;
    matrix->m[0][2] = cosX2 * sinY2;
    matrix->m[2][1] = sinX2 * cosY2;
    matrix->m[2][2] = cosX2 * cosY2;
}

void rotateY(sead::Vector3f* vector, s32 angleY)
{
    f32 sin;
    f32 cos;
    f32 x;
    sinCos(&sin, &cos, angleY);
    f32 x5 = vector->x;
    f32 cos2 = cos;
    f32 z = vector->z;
    f32 sin2 = sin;
    vector->x = x5 * cos2 + z * sin2;
    vector->z = z * cos2 - x5 * sin2;
}

// Where a camera stands that looks at the point from that direction and distance.
void calcViewPosition(sead::Vector3f* outPosition, sead::Vector3f* at, s32 angleX, s32 angleY, f32 distance)
{
    f32 sinY;
    f32 cosY;
    f32 sinX;
    s32 cosX[2];
    f32 x;
    sinCos(&sinX, (f32*)cosX, angleX);
    f32 horizontal = distance * field<f32>(cosX, 0x0);
    f32 height = distance * sinX;
    sinCos(&sinY, &cosY, angleY);
    f32 sinY2 = sinY;
    f32 cosY2 = cosY;
    outPosition->x = at->x;
    f32 y = at->y;
    outPosition->y = y;
    f32 x11 = at->z + horizontal * cosY2;
    outPosition->y = y + height;
    outPosition->x = outPosition->x + horizontal * sinY2;
    outPosition->z = x11;
}

void moveByAngle(sead::Vector3f* position, s32 angle, f32 distance)
{
    f32 sin;
    f32 cos;
    f32 x;
    sinCos(&sin, &cos, angle);
    f32 z = position->z;
    position->x = position->x + sin * distance;
    position->z = z + cos * distance;
}

// Leaves the height as it is.
void makeVector(sead::Vector3f* out, s32 angle, f32 length)
{
    f32 sin;
    f32 cos;
    f32 x;
    sinCos(&sin, &cos, angle);
    f32 x5 = cos * length;
    out->x = sin * length;
    out->z = x5;
}

// The angle around Y from one point to the other; defaultAngle if both are above each other.
s32 getAngleTo(sead::Vector3f* from, sead::Vector3f* to, s32 defaultAngle)
{
    sead::Vector3f difference;
    f32 x;
    s32 angle;
    f32 z;
    difference.setSub(*to, *from);
    f32 x5 = difference.x;
    if (x5 == 0.0f && difference.z == 0.0f) {
        angle = defaultAngle;
    } else {
        z = difference.z;
        if (z == 0.0f && x5 == 0.0f) {
            angle = 0;
        } else {
            if (!(0.0f <= z)) {
                if (!(x5 >= 0.0f)) {
                    if (!(z <= x5)) return (s32)(s32)0xC0000000 - atanTable(z / x5);
                    return atanTable(x5 / z) + (s32)(s32)0x80000000;
                }
                if (!(-z >= x5)) return atanTable(-z / x5) + 0x40000000;
                return (s32)(s32)0x80000000 - atanTable(x5 / -z);
            }
            if (!(x5 >= 0.0f)) {
                if (!(z >= -x5)) return atanTable(z / -x5) + (s32)(s32)0xC0000000;
                return -atanTable(-x5 / z);
            }
            if (!(z >= x5)) return 0x40000000 - atanTable(z / x5);
            angle = atanTable(x5 / z);
        }
    }
    return angle;
}

void makeVector(sead::Vector3f* out, s32 angleX, s32 angleY, f32 length)
{
    f32 sinY;
    f32 cosY;
    f32 sinX;
    f32 cosX2;
    f32 x;
    sinCos(&sinY, &cosY, angleY);
    sinX = 0.0f;
    f32 cosX = 1.0f;
    if (angleX != 0) {
        sinCos(&sinX, &cosX2, angleX);
        cosX = cosX2;
    }
    f32 x9 = length * cosX * cosY;
    f32 x10 = -(length * sinX);
    out->x = length * cosX * sinY;
    out->y = x10;
    out->z = x9;
}

// Bounces off a surface: the speed stays the same.
void reflectVector(sead::Vector3f* out, sead::Vector3f* in, sead::Vector3f* normal)
{
    sead::Vector3f direction;
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    f32 x2 = in->x;
    direction.z = z;
    direction.x = x2;
    direction.y = y;
    f32 speed = __builtin_sqrtf(x * x + y * y + z * z);
    direction.normalize();
    f32 x8 = normal->x;
    f32 x9 = direction.x;
    f32 dot = x9 * x8 + direction.y * normal->y + direction.z * normal->z;
    f32 x11 = x9 + x8 * -(2.0f * dot);
    out->x = x11;
    f32 x12 = direction.y + normal->y * -(2.0f * dot);
    out->y = x12;
    out->z = (direction.z + normal->z * -(2.0f * dot)) * speed;
    out->x = x11 * speed;
    out->y = x12 * speed;
}

// Goes a share of the way that is left, at least min and at most max. True once it is there.
bool chaseRate(sead::Vector3f* value, const sead::Vector3f& target, f32 rate, f32 min, f32 max)
{
    sead::Vector3f direction;
    sead::Vector3f way;
    f32 y;
    f32 z;
    f32 diffX = value->x - target.x;
    f32 diffY = value->y - target.y;
    f32 diffZ = value->z - target.z;
    f32 step = __builtin_sqrtf(diffX * diffX + diffY * diffY + diffZ * diffZ) * rate;
    if (step < min) {
        step = min;
    } else if (step > max) {
        step = max;
    }
    f32 x5 = step;
    way.setSub(target, *value);
    f32 x10 = way.x;
    y = way.y;
    z = way.z;
    f32 distance = __builtin_sqrtf(x10 * x10 + y * y + z * z);
    if (distance <= x5) {
        *value = target;
        return true;
    }
    f32 x12 = 1.0f / distance;
    direction.x = x10 * x12;
    direction.y = y * x12;
    direction.z = z * x12;
    value->setMulAdd(x5, direction, *value);
    return false;
}

bool limitLength(sead::Vector3f* vector, f32 maxLength)
{
    s32 isLimited;
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 length = __builtin_sqrtf(x * x + y * y + z * z);
    if (!(length > 0.0f) || !(length > maxLength)) {
        isLimited = 0;
    } else {
        vector->setMul(*vector, maxLength / length);
        isLimited = 1;
    }
    return isLimited;
}
