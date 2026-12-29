#include "Gfx/Billboard.hpp"

#include "Gfx/BillboardUpright.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Math/NormalizeVector.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Types.hpp"

void takeWork(WorkBlock* out, WorkBuffer* buffer, s32 size, s32 alignment)
{
    s32 address;
    if (size == 0) {
        address = 0;
    } else {
        address = buffer->mPosition + alignment - 1 & ~(alignment - 1);
        buffer->mPosition = address + size;
    }
    out->mAddress = address;
    out->mSize = size;
}

void func_003FB53C()
{

}

// The bone's own up direction on the screen; the picture stays parallel to the screen.
void makeScreenBillboard(sead::Matrix34f* out, sead::Matrix34f* bone)
{
    f32 sine;
    f32 cosine;
    f32 upX = bone->m[0][1];
    f32 upY = bone->m[1][1];
    f32 lengthSquared = upX * upX + upY * upY;
    if (lengthSquared == 0.0f) {
        sine = 0.0f;
        cosine = 1.0f;
    } else {
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        sine = upX * inverseLength;
        cosine = upY * inverseLength;
    }
    out->m[0][0] = cosine;
    out->m[0][1] = sine;
    out->m[2][2] = 1.0f;
    out->m[0][2] = 0.0f;
    out->m[1][1] = cosine;
    out->m[1][2] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[1][0] = -sine;
}

// Faces the camera's position, not the screen.
void makeWorldViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world)
{
    s32 b48[14];
    f32 upX = world->m[0][1];
    f32 upY = world->m[1][1];
    f32 upZ = world->m[2][1];
    f32 viewUpY = view->m[1][0] * upX + view->m[1][1] * upY + view->m[1][2] * upZ;
    f32 viewUpZ = view->m[2][0] * upX + view->m[2][1] * upY + view->m[2][2] * upZ;
    field<f32>(b48, 0x24) = view->m[0][0] * upX + view->m[0][1] * upY + view->m[0][2] * upZ;
    field<f32>(b48, 0x28) = viewUpY;
    field<f32>(b48, 0x2C) = viewUpZ;
    f32 x3 = -out->m[1][3];
    f32 x4 = -out->m[0][3];
    field<f32>(b48, 0x18) = -out->m[2][3];
    field<f32>(b48, 0x10) = x4;
    field<f32>(b48, 0x14) = x3;
    if (!normalizeVector((sead::Vector3f*)((s32)b48 + 16), (sead::Vector3f*)((s32)b48 + 16))) {
        field<f32>(b48, 0x10) = 0.0f;
        field<f32>(b48, 0x14) = 0.0f;
        field<f32>(b48, 0x18) = 1.0f;
    }
    nn::math::VEC3Cross((sead::Vector3f*)b48, (sead::Vector3f*)((s32)b48 + 0x24), (sead::Vector3f*)((s32)b48 + 16));
    if (!normalizeVector((sead::Vector3f*)b48, (sead::Vector3f*)b48)) {
        f32 x17 = field<f32>(b48, 0x18);
        f32 x18 = field<f32>(b48, 0x10);
        field<f32>(b48, 0x0) = x17;
        field<f32>(b48, 0x4) = 0.0f;
        field<f32>(b48, 0x8) = -x18;
        f32 lengthSquared = x17 * x17 + -x18 * -x18;
        if (lengthSquared == 0.0f) {
            field<f32>(b48, 0x0) = 1.0f;
            field<f32>(b48, 0x8) = 0.0f;
            f32 x20 = field<f32>(b48, 0x14);
            field<f32>(b48, 0x24) = 0.0f;
            field<f32>(b48, 0x28) = 0.0f;
            field<f32>(b48, 0x2C) = -x20;
            goto L55;
        }
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        field<f32>(b48, 0x0) = x17 * inverseLength;
        field<f32>(b48, 0x8) = -x18 * inverseLength;
    }
    nn::math::VEC3Cross((sead::Vector3f*)((s32)b48 + 0x24), (sead::Vector3f*)((s32)b48 + 16), (sead::Vector3f*)b48);
L55:;
    f32 x26 = field<f32>(b48, 0x0);
    f32 x27 = field<f32>(b48, 0x4);
    f32 x28 = field<f32>(b48, 0x14);
    f32 x29 = field<f32>(b48, 0x8);
    f32 x30 = field<f32>(b48, 0x2C);
    f32 x31 = field<f32>(b48, 0x18);
    f32 x32 = field<f32>(b48, 0x24);
    f32 x33 = field<f32>(b48, 0x28);
    out->m[0][2] = field<f32>(b48, 0x10);
    out->m[1][0] = x27;
    out->m[0][0] = x26;
    out->m[0][1] = x32;
    out->m[1][1] = x33;
    out->m[1][2] = x28;
    out->m[2][0] = x29;
    out->m[2][1] = x30;
    out->m[2][2] = x31;
}

// Turns only around the bone's Y axis, toward the camera's position.
void makeYAxialViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world)
{
    sead::Vector3f forward;
    sead::Vector3f right;
    sead::Vector3f up;
    sead::Vector3f toCamera;
    f32 y;
    f32 z;
    f32 upX = world->m[0][1];
    f32 upY = world->m[1][1];
    f32 upZ = world->m[2][1];
    f32 viewUpX = view->m[0][0] * upX + view->m[0][1] * upY + view->m[0][2] * upZ;
    f32 viewUpY = view->m[1][0] * upX + view->m[1][1] * upY + view->m[1][2] * upZ;
    up.z = view->m[2][0] * upX + view->m[2][1] * upY + view->m[2][2] * upZ;
    up.x = viewUpX;
    up.y = viewUpY;
    f32 x3 = -out->m[1][3];
    f32 x4 = -out->m[2][3];
    toCamera.x = -out->m[0][3];
    toCamera.y = x3;
    toCamera.z = x4;
    if (!normalizeVector(&up, &up)) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    }
    nn::math::VEC3Cross(&right, &up, &toCamera);
    if (!normalizeVector(&right, &right)) {
        y = up.y;
        f32 x17 = up.x;
        right.x = y;
        right.y = -x17;
        right.z = 0.0f;
        f32 lengthSquared = y * y + -x17 * -x17;
        if (lengthSquared == 0.0f) {
            right.x = 1.0f;
            right.y = 0.0f;
            z = up.z;
            forward.x = 0.0f;
            forward.y = -z;
            forward.z = 0.0f;
            goto L56;
        }
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        right.x = y * inverseLength;
        right.y = -x17 * inverseLength;
    }
    nn::math::VEC3Cross(&forward, &right, &up);
L56:;
    f32 x24 = right.x;
    f32 y2 = right.y;
    f32 y3 = forward.y;
    f32 z2 = right.z;
    f32 z3 = up.z;
    f32 z4 = forward.z;
    f32 x25 = up.x;
    f32 y4 = up.y;
    out->m[0][2] = forward.x;
    out->m[1][0] = y2;
    out->m[0][0] = x24;
    out->m[0][1] = x25;
    out->m[1][1] = y4;
    out->m[1][2] = y3;
    out->m[2][0] = z2;
    out->m[2][1] = z3;
    out->m[2][2] = z4;
}

// Faces the camera's position; up is the bone's own up direction on the screen.
void makeScreenViewpointBillboard(sead::Matrix34f* out, sead::Matrix34f* bone)
{
    sead::Vector3f right;
    sead::Vector3f forward;
    sead::Vector3f up;
    f32 x;
    f32 z;
    f32 y;
    f32 m = bone->m[1][1];
    up.x = bone->m[0][1];
    up.y = m;
    up.z = 0.0f;
    x = -out->m[2][3];
    f32 x2 = -out->m[1][3];
    forward.x = -out->m[0][3];
    forward.y = x2;
    forward.z = x;
    if (!normalizeVector(&forward, &forward)) {
        forward.x = 0.0f;
        forward.y = 0.0f;
        forward.z = 1.0f;
    }
    nn::math::VEC3Cross(&right, &up, &forward);
    sead::Vector3f* vector3f = (sead::Vector3f*)normalizeVector(&right, &right);
    if (!vector3f) {
        f32 x15 = -forward.x;
        z = forward.z;
        right.x = z;
        right.y = 0.0f;
        right.z = x15;
        f32 lengthSquared = z * z + 0.0f * 0.0f;
        if (lengthSquared == 0.0f) {
            right.x = 1.0f;
            right.z = 0.0f;
            y = forward.y;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = -y;
            goto L44;
        }
        f32 inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        right.x = z * inverseLength;
        right.y = 0.0f * inverseLength;
        right.z = 0.0f;
    }
    vector3f = &up;
    nn::math::VEC3Cross(vector3f, &forward, &right);
L44:;
    f32 x22 = up.x;
    f32 x23 = forward.x;
    f32 y2 = right.y;
    f32 y3 = up.y;
    f32 y4 = forward.y;
    f32 z2 = right.z;
    f32 z3 = up.z;
    f32 z4 = forward.z;
    out->m[0][0] = right.x;
    out->m[0][1] = x22;
    out->m[0][2] = x23;
    out->m[1][0] = y2;
    out->m[1][1] = y3;
    out->m[1][2] = y4;
    out->m[2][0] = z2;
    out->m[2][1] = z3;
    out->m[2][2] = z4;
}
